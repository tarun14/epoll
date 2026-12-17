#pragma once
#include <sys/epoll.h>
#include "../include/epoll.hpp"

class MockEpollOps : public IEpollOps{
    public:

        MOCK_METHOD(int, ep_epoll_create1, (int flags), (override) );

        MOCK_METHOD(int, ep_epoll_ctl, (int epfd, int op, int fd,
                              struct epoll_event* event), (override) );

        MOCK_METHOD(int, ep_epoll_wait, (int epfd, struct epoll_event *events,
                      int maxevents, int timeout), (override) );
};