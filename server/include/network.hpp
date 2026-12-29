#pragma once

#include <csignal>
#include "game.hpp"

int init_server_socket(const int port);

int init_epoll(const int fd);

int event_loop(const int epfd, const int fd, volatile std::sig_atomic_t& game_running, 
               GameWorld& game_world);

void accept_client(const int fd, const int epfd, GameWorld& game_world);

void disconnect_client(const int epfd, const int cfd, GameWorld& game_world);

bool read_data(const int epfd, const int cfd, GameWorld& game_world);

void send_data(const int epfd, const int cfd, GameWorld& game_world);