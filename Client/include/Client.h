#define CLIENT_H_
#ifdef CLIENT_H_
#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <vector>
#include <mutex>

class Client
{
private:
    int sock_cli;
    bool admin;
public:
    explicit Client(bool adm);

    bool conectaServidor();
    std::string recebeMsg(int sock_cli) const;
    bool enviaMsg(int sock_cli,const std::string& mensagem) const;

    bool trataMsgUsuario(std::string mensagem, const std::string& nome) const;
    bool trataRecebimentoMsg(std::string& mensagem) const;
    void loopMsg();
    std::pair<std::string,std::string> trata_msg(const std::string& mensagem) const;

    void printaMenu() const;
};


#endif




















