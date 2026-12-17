#pragma once
#include <sys/socket.h>
#include "socket.hpp"

class LinuxSockOps : public ISockOps{
public:
    int sock_socket(int domain, int type, int protocol) override {
        return ::socket(domain, type, protocol);
    }

    int sock_bind(int fd, const struct sockaddr *addr, socklen_t len) override {
        return ::bind(fd, addr, len);
    }

    int sock_listen(int fd, int backlog) override {
        return ::listen(fd, backlog);
    }

    int sock_connect(int fd, const struct sockaddr *addr, socklen_t addrlen) override {
        return ::connect(fd, addr, addrlen);
    }

    int sock_accept(int fd, struct sockaddr * addr, socklen_t *len) override {
        return ::accept(fd, addr, len);
    }

    ssize_t sock_send(int fd, const void* buf, size_t len, int flags) override {
        return ::send(fd, buf, len, flags);
    }

    ssize_t sock_read(int fd, void* buf, size_t count) override {
        return ::read(fd, buf, count);
    }

    int close_fd(int fd) override {
        return ::close(fd);
    }
};