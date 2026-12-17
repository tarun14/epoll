#pragma once
#include <sys/epoll.h>

class IEpollOps{
    public:
        virtual ~IEpollOps() = default;

        virtual int ep_epoll_create1(int flags) = 0;
        virtual int ep_epoll_ctl(int epfd, int op, int fd,
                              struct epoll_event* event) = 0;
        virtual int ep_epoll_wait(int epfd, struct epoll_event *events,
                      int maxevents, int timeout) = 0;
};