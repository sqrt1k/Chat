#include <iostream>

#include <winsock2.h>
#include <windows.h>
#include <ws2tcpip.h>
#include "socket.h"

// #pragma comment(lib, "Ws2_32.lib") была добавлена в ручную


using namespace std;

int main()
{
    WinsockInit winsock;

    SOCKADDR_IN addr;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(1111);
    addr.sin_family = AF_INET;

    Socket sListen(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if(bind(sListen.fd(), (SOCKADDR*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Ошибка bind: " << WSAGetLastError() << endl;
        return 1;
    }
    if(listen(sListen.fd(), SOMAXCONN) == SOCKET_ERROR)
    {
        cout << "Ошибка listen: " << WSAGetLastError() << endl;
        return 1;
    }

    cout << "Сервер запущен" << endl;

    // Ждём подключения клиента
    // и принимаем соединение

    SOCKADDR_IN clientAddr;
    int clientAddrSize = sizeof(clientAddr);
    SOCKET newConnection = accept(sListen.fd(), (SOCKADDR*)&clientAddr, &clientAddrSize);
    if (newConnection == INVALID_SOCKET) 
    {
        cout << "Ошибка accept: " << WSAGetLastError() << endl;
        return 1;
    }
    Socket client(newConnection);
        cout << "Клиент подключился" << endl;
        char buf[512];
        int bytes = 0;
        while (true)
        {
            bytes = recv(client.fd(), buf, sizeof(buf) - 1, 0);
            if (bytes > 0) {
                buf[bytes] = '\0';
                cout << "Сообщение от клиента: " << buf;
            }
            else if(bytes == 0)
            {
                cout << "Клиент отключился" << endl;
                break;
            }
            else{
                cout << "Ошибка получения данных: " << WSAGetLastError() << endl;
                break;
            }
    }
    return 0;
}
