#include "client.hpp"
#include "linux_socket.hpp"
#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    LinuxSockOps LinSockOps;
    client cl(LinSockOps);

    int ret = cl.clientInit();
    if (ret != 0) {
        std::cerr << "Client1 init failed!\n";
        return ret;
    }

    for (int i = 0; i < 9; ++i) {

        ret = cl.clientSendData("client1");
        if (ret != 0) {
            std::cerr << "Client1 send data failed\n";
            return ret;
        }
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }

    return 0;
}
