#pragma once

#include <string>
#include "socket.h"
#include <iostream>

#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>
#include <thread>
#include <memory>
#include <syncstream>
#include <map>

#include "clientInfo.h"
#include "nlohmann/json.hpp"

class Server{
    public:
        Server(int port);
        ~Server();
        void run();
        void broadcast();
        void removeClient(int id);
        bool setNick(int id, const std::string& nick);
        void broadcast(int exceptid, const std::string& msg, const std::string& sender);
        void debugUsers();
        
    private:
        Socket listenSock_;
        std::map<int, std::shared_ptr<ClientInfo>> clients_;
        std::map<std::string, int> nicks_;
        std::mutex clientsMutex_;
        std::atomic<int> nextId_{1};
};