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

    return;
}


void disconnect_client(const int epfd, const int cfd, GameWorld& game_world){

}


int event_loop(const int epfd, const int fd, volatile std::sig_atomic_t& game_running, GameWorld& game_world){
    epoll_event events[64];
    
    while (game_running){
        int num_events = epoll_wait(epfd, events, 64, 200);
        if (num_events == -1){
            if (errno == EINTR) continue;
            log_errno("epoll_wait()");
            break;
        }
        
        for (int i = 0; i < num_events; i++){
            if (events[i].data.fd == fd && (events[i].events & EPOLLIN)){
                accept_client(fd, epfd, game_world);
            }            
            else if (events[i].events & (EPOLLERR | EPOLLHUP | EPOLLRDHUP)){
                disconnect_client(epfd, events[i].data.fd, game_world);
            }
            else if (events[i].events & EPOLLIN){
                
            }
            else if (events[i].events & EPOLLOUT){

            }
        }





    }
    
}