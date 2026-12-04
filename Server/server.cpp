#include "server.h"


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
        std::cout << "Клиент подключился" << std::endl;
        std::thread([newConnection]()
        {
            Socket client(newConnection);
                
                char buf[512];
                int bytes = 0;
            while(true)
            {
                    bytes = recv(client.fd(), buf, sizeof(buf) - 1, 0);
                    if (bytes > 0) {
                        buf[bytes] = '\0';
                        std::osyncstream(std::cout) << "Сообщение от клиента: " << buf;
                    }
                    else if(bytes == 0)
                    {
                        std::osyncstream(std::cout) << "Клиент отключился" << std::endl;
                        break;
                    }
                    else{
                        std::osyncstream(std::cout) << "Ошибка получения данных: " << WSAGetLastError() << std::endl;
                        break;
                    }
            }
                    closesocket(newConnection);
        }).detach();
     }
}
    
   