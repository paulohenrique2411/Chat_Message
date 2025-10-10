#ifndef SERVIDOR_H_
#define SERVIDOR_H_
#include <iostream>
#include <string>
#include <ctype.h>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <vector>
#include <mutex>
#include <map>
#include <fcntl.h>
#include <cerrno>
#include "Forca.h"

using namespace std;

struct Jogadores
{
    int jogador1;
    int jogador2;
};


class Server
{
private:
    int socket_escuta; // caso tenha algum dado para receber
    vector<int> clientes{};
    Forca forc;
public:
    ~Server();

    bool criaConexao();
    void LoopInfinito();
    int novasConexoes();

    string recebeMsg(int sock_cli) const;
    bool enviaMsg(int sock_cli,const string& mensagem) const;
    void Sysclose(bool* continua) const;
    void Sysclose() const;

    void CliFechado(int cliente_socket, fd_set& fd, int indice);
    void MsgComum(int cliente_socket, const string& mensagem);

    void tratarJogoForca(Partida& part, const string& mensagem);
    string splitMsg(const string& mensagem) const;

};





































#endif