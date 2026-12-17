#include <iostream>
#include <cstring>
#include <string>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <thread>
#include <chrono>
#include "client.hpp"

int client::clientInit(void)
{
    //1. Create Socket
    this->clientSockfd = sockets_.sock_socket(AF_INET, SOCK_STREAM, 0);
    if(this->clientSockfd < 0){
        std::cerr<<"Client: Socket creation failed\n";
        return 1;
    }

    sockaddr_in serverAddr;

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    if(inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr) <= 0){
        std::cerr<<"Client: inet_pton failed\n";
        return 1;
    }

    //2. Initiates a connection request on a socket. It connects the socket fd to the mentioned sockaddr
    // address
    if (sockets_.sock_connect(this->clientSockfd, reinterpret_cast<sockaddr*>(&serverAddr), 
               sizeof(serverAddr))<0){
        std::cerr<<"Client: connect failed\n";
	    return 1;
    }

    return 0;
}

int client::clientSendData(const std::string &str)
{

    std::string message = "hello! Server, from ";
    message += str;
    message += "\n";

        std::size_t offset = 0;

        while (offset < message.size()) {
            ssize_t n = sockets_.sock_send(
                clientSockfd,
                message.data() + offset,
                message.size() - offset,
                0);

            if (n < 0) {
                if (errno == EINTR) {
                    continue; // Retry if interrupted before sending data
                }
                perror("Send call failed");
                return 1;
            }

            if (n == 0) {
                std::cerr << "Send made no progress\n";
                return 1;
            }

            offset += static_cast<std::size_t>(n);
        }
    	
        std::cout<<"Message sent,bytes sent:"<<offset<<"\n";
	   
    return 0;
}