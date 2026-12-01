#include "socket.h"

WinsockInit::WinsockInit()
{
    WSAData wsaData;
    WORD DLLversion = MAKEWORD(2,2);
    if(WSAStartup(DLLversion, &wsaData) != 0)
    {
        throw std::runtime_error("WSAStartup failed: " + std::to_string(WSAGetLastError()));
    }
}
WinsockInit::~WinsockInit()
{
    WSACleanup();
}
Socket::Socket(int af, int type, int protocol)
{
    fd_ = ::socket(af, type, protocol);
    if(fd_ == INVALID_SOCKET)
    {
        throw std::runtime_error("Ошибка создания сокета: " + std::to_string(WSAGetLastError()));
    }
}
Socket::Socket(SOCKET fd) : fd_(fd)
{
    if (fd_ == INVALID_SOCKET) {
        throw std::runtime_error("invalid socket");
    }
}
Socket::~Socket()
{
    if(fd_ != INVALID_SOCKET)
    {
        closesocket(fd_);
    }
}