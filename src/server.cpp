#include "server.hpp"
#include <array>
#include <errno.h>
#include <fstream>
#include <iostream>
#include <netinet/in.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

#define MAX_EVENTS 10

int server::servInit(void)
{
    int servSockfd = -1;
    // 1. Create server socket
    servSockfd = sockets_.sock_socket(AF_INET, SOCK_STREAM, 0);
    if (servSockfd < 0) {
        std::cerr << "socket creation failed!\n";
        return 1;
    }
    // Only valid fd is copied
    this->servSockfd = servSockfd;
    std::cout << "Socket call succesfull\n";
    // 2. Configure server address
    sockaddr_in servaddress{};
    servaddress.sin_family = AF_INET;
    servaddress.sin_port = htons(8080);
    servaddress.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind server address with server socket
    if (sockets_.sock_bind(this->servSockfd, (struct sockaddr*)&servaddress, sizeof(servaddress)) <
        0) {
        std::cerr << "bind call failed\n";
        return 1;
    }

    // 4. listen for connection request, socket is marked passive i.e.
    //  willingness to accept connections is indicated.
    if (sockets_.sock_listen(this->servSockfd, 5) < 0) {
        std::cerr << "listen call failed\n";
        return 1;
    }

    // 5. Create new epoll instance (fd)
    int epfd = -1;
    epfd = epoll_.ep_epoll_create1(0);
    if (epfd == -1) {
        std::cerr << "epoll_create1 failed\n";
        return 1;
    }
    this->epfd = epfd;

    epoll_event ev{}; // events[MAX_EVENTS];
    ev.events = EPOLLIN;
    ev.data.fd = this->servSockfd;

    // 6. Add entry for servSockfd to interest list of epoll instance(epfd).
    //  we ask kernel to look for any connection request for srv.servSockfd
    if (epoll_.ep_epoll_ctl(this->epfd, EPOLL_CTL_ADD, this->servSockfd, &ev) < 0) {
        std::cerr << "epoll_ctl failed for adding servSockfd\n";
        return 1;
    }

    return 0;
}

int server::servPollforRequests(void)
{
    int ret = 0;
    epoll_event events[MAX_EVENTS];
    for (;;) {
        // 7. Keep waiting indefinitely for any event for file descriptors
        //  present in epoll instance (epfd) interest list. Return such events
        //  in buffer 'events'. In present case, only srv.servSockfd file descriptor
        //  is present in epfd interest list. Hence waiting will be done for
        //  any events for that fd. Returns number of fds ready (present in ready list)
        //  for requested I/O operation.
        int nfds = epoll_.ep_epoll_wait(this->epfd, events, MAX_EVENTS, -1);
        if (nfds < 0) {
            if (nfds == -1 && errno == EINTR) {
                std::cerr << "User terminated, Exiting!!!\n";
                return 1;
            }
            std::cerr << "epoll_wait failed\n";
            return 1;
        }

        for (int i = 0; i < nfds; i++) {
            // Event(connection request) came for servSockfd
            if (events[i].data.fd == this->servSockfd) {
                std::cout << "connection request for server\n";

                // Accept connection from client
                // Extracts the first connection request on the queue of
                // pending connections for the listening socket.
                int clientSockfd = sockets_.sock_accept(this->servSockfd, nullptr, nullptr);
                if (clientSockfd < 0) {
                    if (clientSockfd == -1 && errno == EINTR) {
                        std::cerr << "User terminated, Exiting!!!\n";
                        return 1;
                    }
                    std::cerr << "accept failed!\n";
                    return 1;
                };
                client accepted(sockets_, clientSockfd);
                // will create a new client and pass clientSockfd to its constructor
                this->clientSockfd.emplace_back(std::move(accepted));

                // Create event for client socket
                epoll_event client_ev{};
                client_ev.events = EPOLLIN;
                client_ev.data.fd = clientSockfd; // Update this to use srv based client

                if (epoll_.ep_epoll_ctl(this->epfd, EPOLL_CTL_ADD, clientSockfd, &client_ev) < 0) {
                    std::cerr << "epoll_ctl failed for adding clientSockfd\n";
                    this->clientSockfd.pop_back();
                    return 1;
                }
                // Else: event(communication bytes) came for client
            } else {
                char buf[512] = {0};
                std::cout << "Connection request for client\n";
                int n = sockets_.sock_read(events[i].data.fd, buf, sizeof(buf));
                if (n < 0) {
                    if (n == -1 && errno == EINTR) {
                        std::cerr << "User terminated, Exiting!!!\n";
                        return 1;
                    }
                    std::cerr << "read failed\n";
                    return 1;
                } else if (n == 0) { // when client closed the socket, we must close connection
                    std::cout << "Client disconnected.Closing fd:" << events[i].data.fd
                              << std::endl;
                    epoll_.ep_epoll_ctl(this->epfd, EPOLL_CTL_DEL, events[i].data.fd, nullptr);
                    // Delete this specific client from vector
                    for (auto it = this->clientSockfd.begin(); it != this->clientSockfd.end();) {
                        if (it->clientSockfd == events[i].data.fd) {
                            it = this->clientSockfd.erase(it);
                            break;
                        }
                        ++it;
                    }
                } else {
                    std::cout << "Data read from client:";
                    std::cout.write(buf, n);
                    std::cout << "\n";
                }
            }
        } // For inner loop
    } // For outer loop
    return ret;
}
