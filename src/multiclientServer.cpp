#include "client.hpp"
#include "linux_epoll.hpp"
#include "linux_socket.hpp"
#include "server.hpp"
#include <iostream>

int main()
{
    LinuxSockOps LinSockOps;
    LinuxEpollOps LinEpollOps;
    server srv(LinSockOps, LinEpollOps);
    srv.clientSockfd.reserve(32);

    int ret = srv.servInit();
    if (ret != 0) {
        std::cerr << "Server init failed!\n";
        return ret;
    }

    ret = srv.servPollforRequests();
    if (ret != 0) {
        std::cerr << "Server Poll for requests failed\n";
        return ret;
    }

    return 0;
}
