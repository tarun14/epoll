#include "client.hpp"
#include "mock_socket.hpp"
#include <arpa/inet.h>
#include <cstring>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <netinet/in.h>
#include <sys/socket.h>

using ::testing::_;
using ::testing::Return;

TEST(clientInitTest, ReturnsErrorWhenSocketCreationFails)
{

    MockSockOps MckSockOps;
    client cl(MckSockOps);

    // EXPECT_CALL compares each parameter with that passed during
    // actual call and will return -1 if those get matched, to mock
    // sock_socket call as a failed call
    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0)).WillOnce(Return(-1));
    // Below methods shouldn't get any call if sock_socket fails
    EXPECT_CALL(MckSockOps, sock_connect(_, _, _)).Times(0);

    EXPECT_EQ(cl.clientInit(), 1);
    EXPECT_EQ(cl.clientSockfd, -1);
}

TEST(clientInitTest, ReturnsErrorWhenSocketConnectFails)
{

    MockSockOps MckSockOps;
    client cl(MckSockOps);

    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0)).WillOnce(Return(7));

    EXPECT_CALL(MckSockOps, sock_connect(7, _, _)).WillOnce(Return(-1));

    // clientInit stores the successful socket FD before calling connect.
    // The client destructor should close that FD when clnt goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(7)).WillOnce(Return(0));

    EXPECT_EQ(cl.clientInit(), 1);
    EXPECT_EQ(cl.clientSockfd, 7);
}

TEST(clientInitTest, ReturnsSuccessWhenSocketConnectSucceeds)
{

    MockSockOps MckSockOps;
    client cl(MckSockOps);

    EXPECT_CALL(MckSockOps, sock_socket(AF_INET, SOCK_STREAM, 0)).WillOnce(Return(7));

    EXPECT_CALL(MckSockOps, sock_connect(7, ::testing::Truly([](const sockaddr* addr) {
                                             if (addr == nullptr)
                                                 return false;
                                             const auto* ipv4 =
                                                 reinterpret_cast<const sockaddr_in*>(addr);
                                             return ipv4->sin_family == AF_INET &&
                                                    ipv4->sin_port == htons(8080) &&
                                                    ipv4->sin_addr.s_addr == htonl(INADDR_LOOPBACK);
                                         }),
                                         static_cast<socklen_t>(sizeof(sockaddr_in))))
        .WillOnce(Return(0));

    // clientInit stores the successful socket FD before calling connect.
    // The client destructor should close that FD when clnt goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(7)).WillOnce(Return(0));

    EXPECT_EQ(cl.clientInit(), 0);
    EXPECT_EQ(cl.clientSockfd, 7);
}

TEST(clientSendDataTest, ReturnsErrorWhenSendFailsForNonEINTR)
{

    MockSockOps MckSockOps;
    client cl(MckSockOps);

    EXPECT_CALL(MckSockOps, sock_send(7, _, _, _))
        .WillOnce([](int sockfd, const void* buf, size_t len, int flags) {
            errno = EFAULT;
            return -1;
        });

    // clientInit stores the successful socket FD before calling connect.
    // The client destructor should close that FD when clnt goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(7)).WillOnce(Return(0));

    cl.clientSockfd = 7;
    EXPECT_EQ(cl.clientSendData("client"), 1);
    EXPECT_EQ(cl.clientSockfd, 7);
}

TEST(clientSendDataTest, RetryWhenSendFailsForEINTR)
{

    MockSockOps MckSockOps;
    client cl(MckSockOps);

    EXPECT_CALL(MckSockOps, sock_send(7, _, _, _))
        .WillOnce([](int sockfd, const void* buf, size_t len, int flags) {
            errno = EINTR;
            return -1;
        })
        .WillOnce([](int sockfd, const void* buf, size_t len, int flags) {
            errno = EFAULT;
            return -1;
        });

    // clientInit stores the successful socket FD before calling connect.
    // The client destructor should close that FD when clnt goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(7)).WillOnce(Return(0));

    cl.clientSockfd = 7;
    EXPECT_EQ(cl.clientSendData("client"), 1);
    EXPECT_EQ(cl.clientSockfd, 7);
}

TEST(clientSendDataTest, RetrySendSucceedsWhenFirstSendFailsForEINTR)
{

    MockSockOps MckSockOps;
    client cl(MckSockOps);

    EXPECT_CALL(MckSockOps, sock_send(7, _, _, _))
        .WillOnce([](int sockfd, const void* buf, size_t len, int flags) {
            errno = EINTR;
            return -1;
        })
        .WillOnce(Return(27));

    // clientInit stores the successful socket FD before calling connect.
    // The client destructor should close that FD when clnt goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(7)).WillOnce(Return(0));

    cl.clientSockfd = 7;
    EXPECT_EQ(cl.clientSendData("client"), 0);
    EXPECT_EQ(cl.clientSockfd, 7);
}

TEST(clientSendDataTest, ReturnsErrorWhenSendReturnsZero)
{

    MockSockOps MckSockOps;
    client cl(MckSockOps);

    EXPECT_CALL(MckSockOps, sock_send(7, _, _, _)).WillOnce(Return(0));

    // clientInit stores the successful socket FD before calling connect.
    // The client destructor should close that FD when clnt goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(7)).WillOnce(Return(0));

    cl.clientSockfd = 7;
    EXPECT_EQ(cl.clientSendData("client"), 1);
    EXPECT_EQ(cl.clientSockfd, 7);
}

TEST(clientSendDataTest, ReturnsSuccessWhenSendReturnsPositive)
{

    MockSockOps MckSockOps;
    client cl(MckSockOps);

    const std::string message = "hello! Server, from client\n";
    auto hasMessageBytes = ::testing::Truly([message](const void* buf) {
        return buf != nullptr && std::memcmp(buf, message.data(), message.size()) == 0;
    });

    EXPECT_CALL(MckSockOps, sock_send(7, hasMessageBytes, message.size(), 0))
        .WillOnce([](int, const void*, size_t, int) -> ssize_t {
            errno = EINTR;
            return -1;
        })
        .WillOnce(Return(static_cast<ssize_t>(message.size())));

    // clientInit stores the successful socket FD before calling connect.
    // The client destructor should close that FD when clnt goes out of scope.
    EXPECT_CALL(MckSockOps, close_fd(7)).WillOnce(Return(0));

    cl.clientSockfd = 7;
    EXPECT_EQ(cl.clientSendData("client"), 0);
    EXPECT_EQ(cl.clientSockfd, 7);
}