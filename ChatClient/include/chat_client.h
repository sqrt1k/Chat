#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include "console_io.h"
#include "socket.h"
#include <iostream>
#include <string>
#include "nlohmann/json.hpp"
#include <thread>
#include <syncstream>

class Chat_Client
{
    public:
        Chat_Client(const std::string nick);
        ~Chat_Client();
    private:
        WinsockInit winsock_;
        Socket sock_;
        bool readJsonLine(SOCKET sock, std::string& out);
};