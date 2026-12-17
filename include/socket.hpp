#pragma once

#include <sys/socket.h>
#include <unistd.h>
#include <sys/types.h>

class ISockOps{
    public:
        virtual ~ISockOps() = default;
        virtual int sock_socket(int domain, int type, int protocol) = 0;
        virtual int sock_bind(int fd, const struct sockaddr *addr, socklen_t len) = 0;
        virtual int sock_listen(int fd, int backlog) = 0;
        virtual int sock_connect(int fd, const struct sockaddr *addr, socklen_t addrlen) = 0;
        virtual int sock_accept(int fd, struct sockaddr * addr, socklen_t *len) = 0;
        virtual ssize_t sock_send(int fd, const void* buf, size_t len, int flags) = 0;
        virtual ssize_t sock_read(int fd, void* buf, size_t count) = 0;
        virtual int close_fd(int fd) = 0;
        
};