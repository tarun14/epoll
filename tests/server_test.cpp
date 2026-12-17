#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <cstring>
#include "client.hpp"
#include "server.hpp"
#include "mock_socket.hpp"
#include "mock_epoll.hpp"

using ::testing::_;
using ::testing::Return;

TEST(servInitTest, ReturnsErrorWhenSocketCreationFails) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    //EXPECT_CALL compares each parameter with that passed during
    //actual call and will return -1 if those get matched, to mock
    //sock_socket call as a failed call
    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0))
        .WillOnce(Return(-1));
    //Below methods shouldn't get any call if sock_socket fails
    EXPECT_CALL(MckSockOps, sock_bind(_,_,_)).Times(0);
    EXPECT_CALL(MckSockOps, sock_listen(_,_)).Times(0);
    EXPECT_CALL(MckEpollOps, ep_epoll_create1(_)).Times(0);
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);

    EXPECT_EQ(srv.servInit(), 1);
    EXPECT_EQ(srv.servSockfd, -1);
    EXPECT_EQ(srv.epfd, -1);

}

TEST(servInitTest, ReturnsErrorWhenBindFails) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0))
        .WillOnce(Return(5));
    EXPECT_CALL(MckSockOps, sock_bind(5,_,_))
        .WillOnce(Return(-1));
    EXPECT_CALL(MckSockOps, sock_listen(_,_)).Times(0);
    EXPECT_CALL(MckEpollOps, ep_epoll_create1(_)).Times(0);
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);

    // servInit stores the successful socket FD before calling bind.
    // The server destructor should close that FD when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    
    EXPECT_EQ(srv.servInit(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, -1);

}

TEST(servInitTest, ReturnsErrorWhenListenFails) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0))
        .WillOnce(Return(5));
    EXPECT_CALL(MckSockOps, sock_bind(5,_,_))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, sock_listen(5,5))
        .WillOnce(Return(-1));
    EXPECT_CALL(MckEpollOps, ep_epoll_create1(_)).Times(0);
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);

    // servInit stores the successful socket FD before calling bind.
    // The server destructor should close that FD when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    
    EXPECT_EQ(srv.servInit(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, -1);

}

TEST(servInitTest, ReturnsErrorWhenEpollCreateFails) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0))
        .WillOnce(Return(5));
    EXPECT_CALL(MckSockOps, sock_bind(5,_,_))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, sock_listen(5,5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckEpollOps, ep_epoll_create1(0))
        .WillOnce(Return(-1));
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);

    // servInit stores the successful socket FD before calling bind.
    // The server destructor should close that FD when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    
    EXPECT_EQ(srv.servInit(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, -1);

}

TEST(servInitTest, ReturnsErrorWhenEpollCtlFails) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0))
        .WillOnce(Return(5));
    EXPECT_CALL(MckSockOps, sock_bind(5,_,_))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, sock_listen(5,5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckEpollOps, ep_epoll_create1(0))
        .WillOnce(Return(3));
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(3, EPOLL_CTL_ADD, 5,_))
        .WillOnce(Return(-1));
    
    // servInit stores the successful socket FD before calling bind.
    // & epoll FD before calling epoll_ctl
    // The server destructor should close those FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    
    EXPECT_EQ(srv.servInit(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);

}

TEST(servInitTest, ReturnsSuccessWhenAllApisPass) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0))
        .WillOnce(Return(5));
    EXPECT_CALL(MckSockOps, sock_bind(5,_,_))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, sock_listen(5,5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckEpollOps, ep_epoll_create1(0))
        .WillOnce(Return(3));
    // EXPECT_CALL(MckEpollOps, ep_epoll_ctl(3, EPOLL_CTL_ADD, 5,_))
    //     .WillOnce(Return(0));

    //The Truly matcher:
    // 1. When this expectation is set up, Truly(lambda) creates a matcher object
    //    from the lambda. It does not evaluate the lambda yet.
    // 2. servInit() calls ep_epoll_ctl() with its actual arguments, including 
    //    the actual event pointer as argument four.
    // 3. GMock compares arguments one through three with 3, EPOLL_CTL_ADD, and 5.
    // 4. For argument four, GMock gives the actual event pointer to the matcher.
    //    The matcher calls the lambda with that pointer.
    // 5. The lambda returns true or false. true means the fourth argument matches;
    //    it is not returned by ep_epoll_ctl().
    // 6. If the full expectation matches, .WillOnce(Return(0)) tells the mock 
    //    method to return 0 to servInit().
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(3, EPOLL_CTL_ADD, 5,
        ::testing::Truly([](epoll_event* event) {
            return event != nullptr &&
                   event->events == EPOLLIN &&
                   event->data.fd == 5;
        })))
        .WillOnce(Return(0));

    // servInit stores the successful socket FD before calling bind.
    // & epoll FD before calling epoll_ctl
    // The server destructor should close those FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    
    EXPECT_EQ(srv.servInit(), 0);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);

}

TEST(servPollforRequestsTest, ReturnsErrorWhenEpollWaitFailsWithEINTR) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(-1,_,_,-1))
        .WillOnce([](int, struct epoll_event*, int, int){
            errno = EINTR;
            return -1;
        });
    //Below methods shouldn't get any call if epoll_wait fails
    EXPECT_CALL(MckSockOps, sock_accept(_,_,_)).Times(0);
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);
    EXPECT_CALL(MckSockOps, sock_read(_,_,_)).Times(0);
    
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.servSockfd, -1);
    EXPECT_EQ(srv.epfd, -1);
}

TEST(servPollforRequestsTest, ReturnsErrorWhenEpollWaitFailsWithNonEINTR) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(-1,_,_,-1))
        .WillOnce([](int, struct epoll_event*, int, int){
            errno = EFAULT;
            return -1;
        });
    //Below methods shouldn't get any call if epoll_wait fails
    EXPECT_CALL(MckSockOps, sock_accept(_,_,_)).Times(0);
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);
    EXPECT_CALL(MckSockOps, sock_read(_,_,_)).Times(0);
    
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.servSockfd, -1);
    EXPECT_EQ(srv.epfd, -1);
}

TEST(servPollforRequestsTest, ContinuesWaitingWhenEpollWaitReturnsZero) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(-1,_,_,-1))
        .WillOnce(Return(0))
        .WillOnce([](int, epoll_event*, int, int){
            errno = EINTR;
            return -1;
        });

    //Below methods shouldn't get any call if epoll_wait fails
    EXPECT_CALL(MckSockOps, sock_accept(_,_,_)).Times(0);
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);
    EXPECT_CALL(MckSockOps, sock_read(_,_,_)).Times(0);
    
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.servSockfd, -1);
    EXPECT_EQ(srv.epfd, -1);
}

TEST(servPollforRequestsTest, ReturnsErrorWhenAcceptFailsWithEINTR) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 5; //server socket FD
            return 1;              //one event
        });
    
    EXPECT_CALL(MckSockOps, sock_accept(5,nullptr,nullptr))
        .WillOnce([](int, struct sockaddr*, socklen_t*){
            errno = EINTR;
            return -1;
        });
    
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);

    
     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
}

TEST(servPollforRequestsTest, ReturnsErrorWhenAcceptFailsWithNON_EINTR) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 5; //server socket FD
            return 1;              //one event
        });
    
    EXPECT_CALL(MckSockOps, sock_accept(5,nullptr,nullptr))
        .WillOnce([](int, struct sockaddr*, socklen_t*){
            errno = ENOMEM;
            return -1;
        });
    
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);

    
     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
}

TEST(servPollforRequestsTest, ReturnsErrorWhenEpollCTLFailsToAddClient) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 5; //server socket FD
            return 1;              //one event
        });
    
    EXPECT_CALL(MckSockOps, sock_accept(5,nullptr,nullptr))
        .WillOnce(Return(7));

    
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(3, EPOLL_CTL_ADD, 7,_))
        .WillOnce([](int, int, int, struct epoll_event*){
            errno = EINTR;
            return -1;
        });

    
     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(7))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_TRUE(srv.clientSockfd.empty());
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
}

TEST(servPollforRequestsTest, AcceptsServerConnectionThenStopsOnEINTR) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 5; //server socket FD
            return 1;              //one event
        })
        .WillOnce([](int, epoll_event*, int, int){
            errno = EINTR;
            return -1;
        });
    
    EXPECT_CALL(MckSockOps, sock_accept(5,nullptr,nullptr))
        .WillOnce(Return(7));
    
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(3, EPOLL_CTL_ADD, 7,_))
        .WillOnce(Return(0));

    
     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(7))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
}

TEST(servPollforRequestsTest, MultipleEventsInEpollGetHandled) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 5; //server socket FD
            events[1].data.fd = 7; //client socket FD
            return 2;              //two events
        })
        .WillOnce([](int, epoll_event*, int, int){
            errno = EINTR;
            return -1;
        });
    
    //ServerSocket call flow
    EXPECT_CALL(MckSockOps, sock_accept(5,nullptr,nullptr))
        .WillOnce(Return(8));
    
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(3, EPOLL_CTL_ADD, 8,_))
        .WillOnce(Return(0));

    //read writes and returns data
    EXPECT_CALL(MckSockOps, sock_read(7,_,_))
         .WillOnce([](int,void* buf, size_t) -> ssize_t {
            constexpr char message[] = "Hello world";
            std::memcpy(buf, message, sizeof(message) - 1);
            return sizeof(message) - 1;
         });
    
     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(7))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(8))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;

    // Existing client: already connected before this call.
    srv.clientSockfd.emplace_back(MckSockOps, 7);

    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.clientSockfd.size(), 2U);
    EXPECT_EQ(srv.clientSockfd[0].clientSockfd, 7);
    EXPECT_EQ(srv.clientSockfd[1].clientSockfd, 8);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
}

TEST(servPollforRequestsTest, AcceptsClientConnectionThenReadFailsWithEINTR) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 7; //client socket FD
            return 1;              //one event
        });
    
    //sock_accept shouldn't be called
    EXPECT_CALL(MckSockOps, sock_accept(_,_,_)).Times(0);
    
    //ep_epoll_ctl shouldn't be called
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);
    
    EXPECT_CALL(MckSockOps, sock_read(7,_,_))
         .WillOnce([](int, void*, size_t ){
            errno = EINTR;
            return -1;
         });

     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
}

TEST(servPollforRequestsTest, AcceptsClientConnectionThenReadFailsWithNonEINTR) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 7; //client socket FD
            return 1;              //one event
        });
    
    //sock_accept shouldn't be called
    EXPECT_CALL(MckSockOps, sock_accept(_,_,_)).Times(0);
    
    //ep_epoll_ctl shouldn't be called
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);
    
    EXPECT_CALL(MckSockOps, sock_read(7,_,_))
        .WillOnce([](int, void*, size_t ){
            errno = EFAULT;
            return -1;
        });

     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
}

TEST(servPollforRequestsTest, RemovesClientWhenReadReturnsEOF) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 7; //client socket FD
            return 1;              //one event
        })
        .WillOnce([](int, epoll_event*, int, int){
            errno = EINTR;
            return -1;
        });
    
    //sock_accept shouldn't be called
    EXPECT_CALL(MckSockOps, sock_accept(_,_,_)).Times(0);
    
    //read returns EOF
    EXPECT_CALL(MckSockOps, sock_read(7,_,_))
         .WillOnce(Return(0));
    
    //ep_epoll_ctl called to delete client fd entry
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(3, EPOLL_CTL_DEL, 7, nullptr))
        .WillOnce(Return(0));

     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(7))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;
    srv.clientSockfd.emplace_back(MckSockOps, 7);
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_TRUE(srv.clientSockfd.empty());
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
    
}

TEST(servPollforRequestsTest, ReadsDataSentByClient) {

    MockSockOps MckSockOps;
    MockEpollOps MckEpollOps;
    server srv(MckSockOps, MckEpollOps);

    EXPECT_CALL(MckEpollOps, ep_epoll_wait(3,_,_,-1))
        .WillOnce([](int, epoll_event* events, int, int){
            events[0].data.fd = 7; //client socket FD
            return 1;              //one event
        })
        .WillOnce([](int, epoll_event*, int, int){
            errno = EINTR;
            return -1;
        });
    
    //sock_accept shouldn't be called
    EXPECT_CALL(MckSockOps, sock_accept(_,_,_)).Times(0);
    
    //ep_epoll_ctl shouldn't be called
    EXPECT_CALL(MckEpollOps, ep_epoll_ctl(_,_,_,_)).Times(0);

    //read writes and returns data
    EXPECT_CALL(MckSockOps, sock_read(7,_,_))
         .WillOnce([](int,void* buf, size_t) -> ssize_t {
            constexpr char message[] = "Hello world";
            std::memcpy(buf, message, sizeof(message) - 1);
            return sizeof(message) - 1;
         });
    

     // The server destructor should close socket and epoll FDs when srv goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(5))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(3))
        .WillOnce(Return(0));
    EXPECT_CALL(MckSockOps, close_fd(7))
        .WillOnce(Return(0));
    
    srv.servSockfd = 5;
    srv.epfd = 3;
    srv.clientSockfd.emplace_back(MckSockOps, 7);
    EXPECT_EQ(srv.servPollforRequests(), 1);
    EXPECT_EQ(srv.clientSockfd.size(), 1U);
    EXPECT_EQ(srv.servSockfd, 5);
    EXPECT_EQ(srv.epfd, 3);
    
}