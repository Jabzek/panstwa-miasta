#pragma once

#include <csignal>

int init_server_socket(const int port);

int init_epoll(const int fd);

int event_loop(const int epfd, const int fd, volatile std::sig_atomic_t& game_running);