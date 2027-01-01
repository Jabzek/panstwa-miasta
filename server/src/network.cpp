#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/epoll.h>
#include <csignal>
#include "network.hpp"
#include "utils.hpp"
#include "game.hpp"


int init_server_socket(const int port) {
    int fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
    if (fd == -1){
        log_errno("socket()");
        return -1;
    }

    int one = 1;
    int res = setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    if (res == -1){
        log_errno("setsockopt()");
        close(fd);
        return -1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    res = bind(fd, (sockaddr*) &serverAddr, sizeof(serverAddr));
    if (res == -1){
        log_errno("bind()");
        close(fd);
        return -1;
    }

    res = listen(fd, 128);
    if (res == -1){
        log_errno("listen()");
        close(fd);
        return -1;
    }
    
    return fd;
}


int init_epoll(const int fd){
    int epfd = epoll_create1(0);
    if (epfd == -1){
        log_errno("epoll_create1()");
        close(fd);
        return -1;
    }

    epoll_event event{};
    event.events = EPOLLIN;
    event.data.fd = fd;

    int res = epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &event);
    if (res == -1){
        log_errno("epoll_ctl() - server");
        close(fd);
        close(epfd);
        return -1;
    }

    return epfd;
}


void accept_client(const int fd, const int epfd, GameWorld& game_world){
    int cfd = accept4(fd, nullptr, nullptr, SOCK_NONBLOCK);
    if (cfd == -1) return;
    
    epoll_event event{};
    event.data.fd = cfd;
    event.events = EPOLLIN | EPOLLRDHUP;
    
    int res = epoll_ctl(epfd, EPOLL_CTL_ADD, cfd, &event);
    if (res == -1){
        log_errno("epoll_ctl() - client");
        close(cfd);
        return;
    }

    Player player;
    player.fd = cfd;
    game_world.players[cfd] = player;
}


void disconnect_client(const int epfd, const int cfd, GameWorld& game_world){
    int room_id = game_world.players[cfd].room_id;
    if (room_id == LOBBY_ID){
        remove_player_from_room(game_world, cfd, LOBBY_ID, false);
    }
    else if (room_id != NO_ROOM){
        remove_player_from_room(game_world, cfd, room_id, false);
        Room& room = game_world.rooms[room_id];

        int active_players = 0;
        for (int fd : room.players_fd){
            if (!game_world.players[fd].is_waiting){
                active_players++;
            }
        }

        if (active_players == 0 || (active_players == 1 && room.state != RoomState::WAITING)){
            remove_room(game_world, room_id);
        }
        else {
            // Sending a notification to players in room that one player left
            // Sending a notification to lobby about number of players in room
        }
    }
    game_world.players.erase(cfd);
    
    int res = epoll_ctl(epfd, EPOLL_CTL_DEL, cfd, nullptr);
    if (res == -1) log_errno("epoll_ctl() - client");
    close(cfd);
}   


bool read_data(const int epfd, const int cfd, GameWorld& game_world){
    std::string& recv_buffer = game_world.players[cfd].recv_buffer;
    char buf[4096];
    
    while (true){
        ssize_t bytes_read = recv(cfd, buf, 4096, 0);

        if (bytes_read > 0){
            recv_buffer.append(buf, bytes_read);
        }
        else if (bytes_read == 0){
            disconnect_client(epfd, cfd, game_world);
            return false;
        }
        else {
            if (errno == EINTR) continue;
            else if (errno == EWOULDBLOCK || errno == EAGAIN) break;
            
            log_errno("recv()");
            disconnect_client(epfd, cfd, game_world);
            return false;
        }
    }

    return true;
}


void send_data(const int epfd, const int cfd, GameWorld& game_world){
    std::string& send_buffer = game_world.players[cfd].send_buffer;

    while (true){
        ssize_t bytes_send = send(cfd, send_buffer.data(), send_buffer.size(), 0);

        if (bytes_send > 0){
            send_buffer.erase(0, bytes_send);
        }
        else if (bytes_send == 0){
            epoll_event event{};
            event.events = EPOLLIN | EPOLLRDHUP;
            event.data.fd = cfd;

            int res = epoll_ctl(epfd, EPOLL_CTL_MOD, cfd, &event);
            if (res == -1){
                log_errno("epoll_ctl - client");
                disconnect_client(epfd, cfd, game_world);
            }
            return;
        }
        else {
            if (errno == EINTR) continue;
            else if (errno == EWOULDBLOCK || errno == EAGAIN) return;

            log_errno("send()");
            disconnect_client(epfd, cfd, game_world);
            return;
        }
    }
}


int event_loop(const int epfd, const int fd, volatile std::sig_atomic_t& game_running, GameWorld& game_world){
    epoll_event events[64];
    bool stop = false;
    
    while (game_running){
        int num_events = epoll_wait(epfd, events, 64, 200);
        if (num_events == -1){
            if (errno == EINTR) continue;
            log_errno("epoll_wait()");
            break;
        }
        
        for (int i = 0; i < num_events; i++){
            if (events[i].data.fd == fd){
                if (events[i].events & (EPOLLERR | EPOLLHUP)){
                    stop = true;
                    break;
                }
                else if (events[i].events & EPOLLIN){
                    accept_client(fd, epfd, game_world);
                }        
                continue;
            } 
            if (events[i].events & (EPOLLERR | EPOLLHUP | EPOLLRDHUP)){
                disconnect_client(epfd, events[i].data.fd, game_world);
                continue;
            }
            if (events[i].events & EPOLLIN){
                if (!read_data(epfd, events[i].data.fd, game_world)){
                    continue;
                }
            }
            if (events[i].events & EPOLLOUT){
                send_data(epfd, events[i].data.fd, game_world);
            }
        }

        if (stop) break;



    }
    
}