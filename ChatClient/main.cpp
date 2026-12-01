#include <iostream>
#include <string>

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include "console_io.h"
#include "socket.h"

// #pragma comment(lib, "Ws2_32.lib") понимает только MSVC.
// В MinGW библиотеку подключаем флагом -lws2_32 (он прописан в .vscode/tasks.json).

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8); 

    WinsockInit winsock;
    
    SOCKADDR_IN addr;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(1111);
    addr.sin_family = AF_INET;

    Socket sock(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    cout << "Подключаюсь к серверу..." << endl;
    
    int newConnection = connect(sock.fd(), (SOCKADDR*)&addr, sizeof(addr));

    if(newConnection != 0)
    {
        cout << "Ошибка подключения: " << WSAGetLastError() << endl;
        return 0;
    }
    else{
        cout << "Соединение установлено" << endl;
    }
    string msg;
    while(true)
    {
        if (!readLineUtf8(msg)) {
            break;
        }
        if(msg == "стоп")
        {
            break;
        }
        msg += "\n";
        int bytes = send(sock.fd(), msg.c_str(), static_cast<int>(msg.size()) , 0);
        if(bytes == SOCKET_ERROR)
        {
            cout << "Ошибка отправки данных: " << WSAGetLastError() << endl;
            break;
        }
        if (bytes > 0) {
            cout << "Отправлено: " << msg;
        }
    }
    return 0;
}
