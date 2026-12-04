#include "chat_client.h"
#include <iostream>
#include <string>
#include "console_io.h"

// #pragma comment(lib, "Ws2_32.lib") понимает только MSVC.
// В MinGW библиотеку подключаем флагом -lws2_32 (он прописан в .vscode/tasks.json).

using namespace std;

int main()
{
    SetConsoleOutputCP(CP_UTF8); 
    std::string nick;
    std::cout << "Введите ваш ник: " << std::endl;
    readLineUtf8(nick);
    try
    {
        Chat_Client client((std::string)nick);
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
    }
    return 0;
}
