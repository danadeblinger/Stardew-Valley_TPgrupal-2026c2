#ifndef SERVER_H
#define SERVER_H

#include <string>

class Server {

private:
//Aca el acceptor, el monitor de clientes?

public:
    explicit Server(const std::string& puerto);

    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    void run();
    void stop();
};

#endif