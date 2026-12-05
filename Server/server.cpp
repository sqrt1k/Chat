#include "server.h"

using json = nlohmann::json;

Server::Server(int port) : listenSock_(AF_INET, SOCK_STREAM, IPPROTO_TCP)
{
    SOCKADDR_IN addr;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(port);
    addr.sin_family = AF_INET;

    if(bind(listenSock_.fd(), (SOCKADDR*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        std::cout << "Ошибка bind: " << WSAGetLastError() << std::endl; //сделать исключением
    }
    if(listen(listenSock_.fd(), SOMAXCONN) == SOCKET_ERROR)
    {
        std::cout << "Ошибка listen: " << WSAGetLastError() << std::endl; //сделать исключением
    }

    std::cout << "Сервер запущен" << std::endl;
}

Server::~Server(){};

bool readJsonLine(SOCKET sock, std::string& out)
{
    out.clear();
    char c;
    while(true)
    {
        int n = recv(sock, &c, 1, 0);
        if(n <= 0)
        {
             std::osyncstream(std::cout) << "Клиент закрыл соединение\n";
            return false;
        }
        if(c == '\n')
        {
            return true;
        }
        out.push_back(c);
    }
}
bool Server::setNick(int id, const std::string& nick)
{
    std::lock_guard lock(clientsMutex_);

    if(nicks_.count(nick))
    {
        return false;
    }

    auto it = clients_.find(id);
    if(it == clients_.end())
    {
        return false;
    }

    if(!it->second->nick.empty())
    {
        nicks_.erase(it->second->nick);
    }

    it->second->nick = nick;
    nicks_[nick] = id;
    return true;

}
void Server::removeClient(int id)
{
    std::lock_guard lock(clientsMutex_);

    auto it = clients_.find(id);
    if(it==clients_.end())
    {
        return;
    }

    if(!it->second->nick.empty())
    {
        nicks_.erase(it->second->nick);
    }
    clients_.erase(it);

}

void Server::broadcast(int exceptid, const std::string& msg, const std::string& sender)
{
    std::vector<std::shared_ptr<ClientInfo>> snapshot;
    {
        std::lock_guard lock(clientsMutex_);
        for (auto& [id, info] : clients_) {
            if (id != exceptid) snapshot.push_back(info);
        }
        for(auto& info : snapshot)
        {
                json s;
                s["type"] = "msg";
                s["msg"] = msg;
                s["nick"] = sender;
                std::string payload = s.dump() + "\n";
                send(info->sock.fd(), payload.c_str(), (int)payload.size(), 0);
        }
    }
}
void Server::debugUsers()
{
    std::lock_guard lock(clientsMutex_);

    for(auto& [id, nick] : clients_)
    {
        std::osyncstream(std::cout) << id << " " << nick->nick << std::endl;
    }
}

void Server::run()
{
    // Ждём подключения клиента
    // и принимаем соединение
    while (true)
    {
        SOCKADDR_IN clientAddr;
        int clientAddrSize = sizeof(clientAddr);
        SOCKET newConnection = accept(listenSock_.fd(), (SOCKADDR*)&clientAddr, &clientAddrSize);
        if (newConnection == INVALID_SOCKET) 
        {
            std::cout << "Ошибка accept: " << WSAGetLastError() << std::endl;
            continue;
        }
        int id = nextId_++;
        std::cout << "Клиент подключился, ID: " << id << std::endl;
        std::thread([newConnection, id, this]()
        {
            Socket client(newConnection);
            //ClientInfo clientInfo{std::move(client), "",id};
            auto infoPtr = std::make_shared<ClientInfo>(std::move(client),"",id);
            {
                std::lock_guard lock(clientsMutex_);
                clients_[id] = infoPtr;
            }   

            std::string line;
            
            while(readJsonLine(infoPtr->sock.fd(), line))
            {
                try
                {
                    json j = json::parse(line);

                    std::string type = j.at("type");

                    if(type == "nick")
                    {
                        if(j.at("value")=="")
                        {
                            std::string err = R"({"type":"error","text":"Не корректный Nick"})" "\n";
                            send(infoPtr->sock.fd(), err.c_str(), (int)err.size(), 0);
                            continue;
                        }
                        std::string nick = j.at("value");
                        if(setNick(id, nick))
                        {
                            std::osyncstream(std::cout) << "Клиент " << id << " теперь " << nick << std::endl;
                        }
                        else
                        {
                            std::string err = R"({"type":"error","text":"Nick taken"})" "\n";
                            send(infoPtr->sock.fd(), err.c_str(), (int)err.size(), 0);
                        }
                    }
                    else if(type == "msg")
                    {
                        std::string text = j.at("text");
                        std::osyncstream(std::cout) << "Сообщение от  " << infoPtr->nick <<": "<< text << std::endl;
                        if(!text.contains("/nick"))
                        {
                            broadcast(infoPtr->id, text, infoPtr->nick); //Рассылаем сообщение нужным клиентам
                        }
                    }
                    else if(type == "list")
                    {
                        std::osyncstream(std::cout) << "Клиент:" << infoPtr->nick << " запросил список Online пользователей"<< std::endl;
                        json j;
                        j["type"] = "list";
                        std::lock_guard lock(clientsMutex_);
                        {
                            for (auto& [id, client] : clients_) 
                            {
                                j["users"] += client->nick;
                            }
                        } 
                        std::string payload = j.dump() + "\n";
                        std::osyncstream(std::cout) << "Отправили клиенту список: " << payload << std::endl;
                        send(infoPtr->sock.fd(), payload.c_str(), (int)payload.size(), 0);
                    }
                }catch(const json::parse_error& e)
                {
                    std::string err = R"({"type":"error","text":"Invalid JSON"})" "\n";
                    send(infoPtr->sock.fd(), err.c_str(), (int)err.size(), 0);
                } 
                catch (const json::exception& e)
                {
                    // Если в JSON нет нужного поля (например, нет "type")
                    std::string err = R"({"type":"error","text":"Missing fields"})" "\n";
                    send(infoPtr->sock.fd(), err.c_str(), (int)err.size(), 0);
                }
        }
        std::osyncstream(std::cout) << "Клиент " << id << " отключился" << std::endl;
        removeClient(id);
        }).detach();
     }
}
    
   