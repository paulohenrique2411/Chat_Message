#include "Server.h"

using namespace std;

Server::~Server(){
    Sysclose();
}

bool Server::criaConexao()
{

    socket_escuta = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_escuta < 0)
    {
        cout << "Não foi possível criar o socket" << endl;
        return false;
    }

    sockaddr_in endereco_servidor;
    endereco_servidor.sin_family = AF_INET;
    endereco_servidor.sin_port = htons(10001);
    endereco_servidor.sin_addr.s_addr = INADDR_ANY;
    int r = bind(socket_escuta, (struct sockaddr *)&endereco_servidor, sizeof(endereco_servidor));
    if (r < 0)
    {
        cout << "Não foi possivel vincular com o BIND" << endl;
        return false;
    }
    r = listen(socket_escuta, 2);
    if (r < 0)
    {
        cout << "Não foi possivel colocar em modo de escuta" << endl;
        return false;
    }
    cout << "Servidor está aguardando atividade!" << endl;

    return true;
}

void Server::LoopInfinito()
{
    std::map<int, int> lista_jogadores;
    std::mutex list_play_mutex;
    fd_set fd; // cria o fd aqui para controlar em todas as funcoes
    FD_ZERO(&fd);
    FD_SET(socket_escuta, &fd);
    int fd_max = socket_escuta;
    bool continua = true;
    Partida part;
    part.sock_um = 0;
    part.sock_dois = 0;
    part.continua = false;

    while (continua)
    {
        string mensagem;

        fd_set fd_temp = fd;
        int atividade = select(fd_max + 1, &fd_temp, NULL, NULL, NULL);

        if (atividade < 0)
        {
            cout << "Erro no select" << endl;
            break;
        }

        if (int new_sock = novasConexoes(); new_sock > 0 && FD_ISSET(socket_escuta, &fd_temp))
        {
            FD_SET(new_sock, &fd);
            (part.sock_um == 0) ? part.sock_um = new_sock : part.sock_dois = new_sock;
            cout << "novo socket adicionado: " << new_sock << endl;
            if (new_sock > fd_max)
            {
                fd_max = new_sock;
            }
        }

        for (int i = clientes.size() - 1; i >= 0; i--)
        {
            cout << "Verificando atividade no socket: " << clientes[i] << endl;
            int cliente_socket = clientes[i];
            if (FD_ISSET(cliente_socket, &fd_temp))
            {
                cout << "Verificando mensagem recebida\n";
                mensagem = recebeMsg(cliente_socket);
                if (mensagem.empty())
                {
                    CliFechado(cliente_socket, fd, i);
                    part.continua = false;
                    (part.sock_um == cliente_socket) ? part.sock_um = 0 : part.sock_dois = 0;
                }
                else if (mensagem.find("Sys_close") != string::npos)
                {
                    Sysclose(&continua);
                }
                else if (mensagem.find("Jogo_Forca") != string::npos || part.continua)
                {
                    tratarJogoForca(part, mensagem);
                }
                else
                {
                    MsgComum(cliente_socket, mensagem);
                }
            }
        }
        cout << "Verificação de atividade realizada, reiniciando loop\n" << endl;
    }
}

int Server::novasConexoes()
{

    sockaddr_in client_adress;
    socklen_t client_size = sizeof(client_adress);
    int client_socket = accept(socket_escuta, (struct sockaddr *)&client_adress, &client_size);

    if (client_socket > 0)
    {
        clientes.push_back(client_socket);
        cout << "Novo cliente conectado com sucesso.\n";
        return client_socket;
    }
    cout << "Não foi possivel realizar a conexão com o cliente.\n";
    return 0;
}

// Trabalhar tratamento da mensagem
string Server::recebeMsg(int sock_cli) const
{
    uint32_t tamanho_msg_net;
    ssize_t bytes_recebidos = recv(sock_cli, &tamanho_msg_net, sizeof(tamanho_msg_net), MSG_WAITALL);

    if (bytes_recebidos != sizeof(tamanho_msg_net))
    {
        cerr << "Cliente desconectou ou erro ao receber o tamanho da mensagem.";
        return "";
    }
    uint32_t tamanho_msg = htonl(tamanho_msg_net);

    if (tamanho_msg == 0)
    {
        return "";
    }

    vector<char> buffer_msg(tamanho_msg);
    bytes_recebidos = recv(sock_cli, buffer_msg.data(), tamanho_msg, MSG_WAITALL);

    if (bytes_recebidos != tamanho_msg)
    {
        cerr << "Cliente desconectou ou erro ao receber os dados da mensagem.";
        return "";
    }
    return string(buffer_msg.begin(), buffer_msg.end());
}

bool Server::enviaMsg(int sock_cli, const string &mensagem) const
{
    uint32_t tamanho_msg = mensagem.length();

    uint32_t tamanho_msg_net = htonl(tamanho_msg);

    ssize_t bytes_enviados = send(sock_cli, &tamanho_msg_net, sizeof(tamanho_msg_net), 0);

    if (bytes_enviados < 0)
    {
        cerr << "Erro ao enviar o tamanho da mensagem. " << endl;
        return false;
    }
    bytes_enviados = send(sock_cli, mensagem.c_str(), tamanho_msg, 0);
    if (bytes_enviados < 0)
    {
        cerr << "Erro ao enviar os dados da mensagem." << endl;
        return false;
    }

    return true;
}

void Server::Sysclose(bool *continua) const
{
    for (auto sock : clientes)
    {
        close(sock);
    }
    cout << "Conexoes com os clientes finalizadas.\n";
    close(socket_escuta);
    cout << "Servidor finalizado.";
    *continua = false;
}

void Server::Sysclose() const
{
    for (auto sock : clientes)
    {
        close(sock);
    }
    cout << "Conexoes com os clientes finalizadas.\n";
    close(socket_escuta);
    cout << "Servidor finalizado.";
}


void Server::CliFechado(int cliente_socket, fd_set &fd, int indice)
{
    cout << "Cliente: " << cliente_socket << " desconectado" << endl;
    close(cliente_socket);
    FD_CLR(cliente_socket, &fd);
    clientes.erase(clientes.begin() + indice);
}

void Server::MsgComum(int cliente_socket, const string& mensagem)
{
    cout << "Mensagem recebida do cliente: " << cliente_socket << " Mensagem: " << mensagem << endl;


    for_each(clientes.begin(),clientes.end(), [&](int socket){
        if(cliente_socket != socket){
            enviaMsg(socket, mensagem);
        }
    });

}

void Server::tratarJogoForca(Partida& part, const string& mensagem){
    map<int,string>      resposta;

    part.mensagem = splitMsg(mensagem);

    if ((part.sock_um && part.sock_dois) != 0)
    {
        resposta = forc.gereciamento_forca(part);
    }
    if (!resposta[part.sock_um].empty() && part.continua)
    {
        enviaMsg(part.sock_um,"Jogo Forca;" + resposta[part.sock_um]);
        enviaMsg(part.sock_dois,"Jogo Forca;" + resposta[part.sock_dois]);
    }else if(!part.continua){
        enviaMsg(part.sock_um,"Jogo Forca;Partida Finalizada.");
        enviaMsg(part.sock_dois,"Jogo Forca;Partida Finalizada.");
        part.sock_um = 0;
        part.sock_dois = 0;
    }
}

string Server::splitMsg(const string& mensagem) const
{
    int pos = mensagem.find(';');
    return mensagem.substr(pos + 1 ,mensagem.length());
}