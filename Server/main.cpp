#include <iostream>

#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>
#include "socket.h"
#include <thread>
#include <memory>
#include <syncstream>

#include "server.h"

// #pragma comment(lib, "Ws2_32.lib") была добавлена в ручную


using namespace std;

int main()
{
    WinsockInit winsock;
    Server server(1111);
    server.run();
    return 0;
}
