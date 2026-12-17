#pragma once
#include <unistd.h>
#include <string>
#include <utility>
#include <cassert>
#include "socket.hpp"

class client{
       public:
        int clientSockfd;
        client(ISockOps &LinSockOps)
            : clientSockfd(-1), 
              sockets_(LinSockOps) 
        {}
        explicit client(ISockOps &LinSockOps, int fd)
            : clientSockfd(fd),
              sockets_(LinSockOps)
        {}

        client(client &&clref) noexcept
            : clientSockfd(std::exchange(clref.clientSockfd,-1)),
              sockets_(clref.sockets_) 
        {}

        client& operator=(client &&clref) noexcept{
            if(this != &clref){
                assert(&sockets_ == &clref.sockets_);

                if(clientSockfd >= 0){
                    sockets_.close_fd(clientSockfd);
                }
                clientSockfd = std::exchange(clref.clientSockfd, -1);
            }
            return *this;
        }
        //Copy constructor is invalidated
        client(const client&) = delete;
        //Copy assignment operator is invalidated
        client& operator=(const client&) = delete;

        ~client(){
            if(clientSockfd >= 0){
                sockets_.close_fd(clientSockfd);
                clientSockfd = -1;
            }
        }
        //methods
        int clientInit(void);
        int clientSendData(const std::string&);
private:
        ISockOps& sockets_;
};
