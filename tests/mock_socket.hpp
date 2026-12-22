#pragma once
#include "socket.hpp"
#include <gmock/gmock.h>
#include <sys/socket.h>

class MockSockOps : public ISockOps
{
public:
    MOCK_METHOD(int, sock_socket, (int domain, int type, int protocol), (override));

    MOCK_METHOD(int, sock_bind, (int fd, const struct sockaddr* addr, socklen_t len), (override));

    MOCK_METHOD(int, sock_listen, (int fd, int backlog), (override));

    MOCK_METHOD(int, sock_connect, (int fd, const struct sockaddr* addr, socklen_t addrlen),
                (override));

    MOCK_METHOD(int, sock_accept, (int fd, struct sockaddr* addr, socklen_t* len), (override));

    MOCK_METHOD(ssize_t, sock_send, (int fd, const void* buf, size_t len, int flags), (override));

    MOCK_METHOD(ssize_t, sock_read, (int fd, void* buf, size_t count), (override));

    MOCK_METHOD(int, close_fd, (int fd), (override));
};