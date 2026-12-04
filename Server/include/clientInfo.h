struct ClientInfo {
    Socket sock;          // сокет — чтобы отправлять/получать
    std::string nick;     // ник — чтобы знать, КТО это
    int id;               // ID — уникальный номер (для отладки)
    
        ClientInfo(Socket s, std::string n, int i) : sock(std::move(s)), nick(std::move(n)), id(i) {}
};