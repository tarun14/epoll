#pragma once
#include <sys/epoll.h>
#include "epoll.hpp"

class LinuxEpollOps : public IEpollOps{
    public:
        //virtual ~IEpollOps() = default;

        int ep_epoll_create1(int flags) override {
            return ::epoll_create1(flags);
        }

        int ep_epoll_ctl(int epfd, int op, int fd,
                              struct epoll_event* event) override {
            return ::epoll_ctl(epfd, op, fd, event);
        }

        int ep_epoll_wait(int epfd, struct epoll_event *events,
                      int maxevents, int timeout) override {
            return ::epoll_wait(epfd, events, maxevents, timeout);
        }
};