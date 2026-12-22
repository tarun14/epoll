#pragma once
#include "client.hpp"
#include "epoll.hpp"
#include "socket.hpp"
#include <unistd.h>
#include <vector>

class server
{
public:
    int servSockfd; // Server socket fd
    int epfd;       // epoll fd
    std::vector<client> clientSockfd;
    server(ISockOps& sockets, IEpollOps& epoll)
        : servSockfd(-1), epfd(-1), sockets_(sockets), epoll_(epoll)
    {
    }
    ~server()
    {
        if (servSockfd >= 0) {
            sockets_.close_fd(servSockfd);
            servSockfd = -1;
        }
        if (epfd >= 0) {
            sockets_.close_fd(epfd);
            epfd = -1;
        }
    }
    // methods
    int servInit(void);
    int servPollforRequests(void);

private:
    ISockOps& sockets_;
    IEpollOps& epoll_;
};
