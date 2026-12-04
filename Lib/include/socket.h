#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdexcept>
#include <string>

class WinsockInit{
    public:
        WinsockInit();
        ~WinsockInit();

        WinsockInit(const WinsockInit&) = delete;
        WinsockInit& operator=(const WinsockInit&) = delete;
        WinsockInit(WinsockInit&&) = delete;
        WinsockInit& operator=(WinsockInit&&) = delete;
};

class Socket{
    public: Socket(int af, int type, int protocol);

        explicit Socket(SOCKET fd);

        ~Socket();

        Socket(Socket&& other) noexcept : fd_(other.fd_) { other.fd_ = INVALID_SOCKET; }

        Socket& operator=(Socket&& other) noexcept
        {
            if (this != &other)
            {
                if (fd_ != INVALID_SOCKET) closesocket(fd_);
                fd_ = other.fd_;
                other.fd_ = INVALID_SOCKET;
            }
            return *this;
        }

        Socket(const Socket&) = delete;
        Socket& operator=(const Socket&) = delete;

        SOCKET fd() const { return fd_; }
        bool valid() const { return fd_ != INVALID_SOCKET; }
    private:
        SOCKET fd_ = INVALID_SOCKET;
};