#include "chat_client.h"

using json = nlohmann::json;
using namespace protocol;

//Посмотреть весь код, что можно вынести в отдельную функцию, отправки сообщений например и т д. 
//В отдельный файл вынести readJsonLine()
//Функции сериализации, на будущее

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
    j["type"] = TYPE_NICK;
    j["value"] = nick;
    send_data(j);

    std::string msg;
    std::thread([this]()
        {
                std::string line;

            while(readJsonLine(sock_.fd(),line))
            { 
                try{
                    json s = json::parse(line);

                    std::string type = s.at("type");

                    if(type == "msg")
                    {
                        std::string text = s[TYPE_MSG];
                        std::string nick = s[TYPE_NICK];
                        std::osyncstream(std::cout) << nick << ": " << text << std::endl;
                    }
                    else if(type == "list")
                    {
                        std::vector<std::string> users = s["users"].get<std::vector<std::string>>();
                        for(const auto& userList : users)
                        {
                            std::osyncstream(std::cout) << userList << " || ";
                        }
                        std::osyncstream(std::cout) << std::endl;
                    }
                }
                catch(const json::parse_error& e)
                {
                    std::osyncstream(std::cout) << "Ошибка Json Parse" << std::endl;
                } 
                catch (const json::exception& e)
                {
                    std::osyncstream(std::cout) << "Ошибка Json Parse пропущены поля" << e.what() << std::endl;
                }
            }
        }).detach();
    while(true)
    {   
        if (!readLineUtf8(msg)) {
            break;
        }
        if(msg == "/q" || msg == "/quit")
        {
            break;
        }
        else if(msg == "/list")
        {
            j.clear();
            j["type"] = TYPE_LIST;
            if(send_data(j)==0)
            {
                break;
            }
                continue;
        }
        else if(msg == "/nick")
        {
            std::cout << "Введите новый ник: " << std::endl;
            std::string name;
            readLineUtf8(name);
            j.clear();
            j["type"] = TYPE_NICK;
            j["value"] = name;
            send_data(j);
        }
        j.clear();
        j["type"] = TYPE_MSG;
        j["text"] = msg;
        if(send_data(j)==0)
        {
            break;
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
int Chat_Client::send_data(json j)
{
     std::string payload = j.dump() + "\n";

        int bytes = send(sock_.fd(), payload.c_str(), (int)payload.size() , 0);
        if(bytes == SOCKET_ERROR)
        {
            std::cout << "Ошибка отправки данных: " << WSAGetLastError() << std::endl;
            return 0;
        }
        if (bytes > 0) {
            return 1;
        }
    return 0;
}
