#include "chat_client.h"

using json = nlohmann::json;

Chat_Client::Chat_Client(const std::string nick) : sock_(AF_INET, SOCK_STREAM, IPPROTO_TCP)
{
    
    SOCKADDR_IN addr;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(1111);
    addr.sin_family = AF_INET;

    std::cout << "Подключаюсь к серверу..." << std::endl;
    
    int newConnection = connect(sock_.fd(), (SOCKADDR*)&addr, sizeof(addr));

    if(newConnection != 0)
    {
        std::cout << "Ошибка подключения: " << WSAGetLastError() << std::endl;
    }
    else{
        std::cout << "Соединение установлено" << std::endl;
    }

    json j;
    j["type"] = "nick";
    j["value"] = nick;
    std::string payload = j.dump() + "\n";
    int sent = send(sock_.fd(), payload.c_str(), (int)payload.size(), 0);
    if(sent == SOCKET_ERROR)
    {
        int err = WSAGetLastError();
        if(err == WSAECONNRESET)
        {
            std::cout << "Сервер закрыл соединение" << WSAGetLastError() << std::endl;
        }
        else
        {
            std::cout << "Ошибка отправки" << WSAGetLastError() << std::endl;
        }
    }

    std::string msg;
    std::thread([this]()
        {
            while(true)
            {
                std::string line;

            while(readJsonLine(sock_.fd(),line))
            { 
                try{
                    json s = json::parse(line);

                    std::string type = s.at("type");

                    if(type == "msg")
                    {
                        std::string text = s["msg"];
                        std::string nick = s["nick"];
                        std::osyncstream(std::cout) << nick << ": " << text << std::endl;
                    }
                }
                catch(const json::parse_error& e)
                {
                    std::osyncstream(std::cout) << "Ошибка Json Parse" << std::endl;
                } 
                catch (const json::exception& e)
                {
                    std::osyncstream(std::cout) << "Ошибка Json Parse пропущены поля" << std::endl;
                }
            }
        }
        }).detach();
    while(true)
    {   
        if (!readLineUtf8(msg)) {
            break;
        }
        if(msg == "стоп")
        {
            break;
        }
        j.clear();
        j["type"] = "msg";
        j["text"] = msg;
        std::string payload = j.dump() + "\n";

        int bytes = send(sock_.fd(), payload.c_str(), (int)payload.size() , 0);
        if(bytes == SOCKET_ERROR)
        {
            std::cout << "Ошибка отправки данных: " << WSAGetLastError() << std::endl;
            break;
        }
        if (bytes > 0) {
            std::cout << "Отправлено: " << msg << std::endl;
        }
        
    }

}

Chat_Client::~Chat_Client(){};

bool Chat_Client::readJsonLine(SOCKET sock, std::string& out)
{
    out.clear();
    char c;
    while(true)
    {
        int n = recv(sock, &c, 1, 0);
        if(n <= 0)
        {
             std::osyncstream(std::cout) << "Сервер закрыл соединение\n";
            return false;
        }
        if(c == '\n')
        {
            return true;
        }
        out.push_back(c);
    }
}
