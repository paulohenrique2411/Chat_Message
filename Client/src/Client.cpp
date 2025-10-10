#include "Client.h"

using namespace std;

Client::Client(bool adm): admin(adm){}

bool Client::conectaServidor()
{

    sock_cli = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_cli <= 0)
    {
        cout << "Não foi possivel criar o socket";
        return false;
    }

    sockaddr_in endereco_serv;
    endereco_serv.sin_family = AF_INET;
    endereco_serv.sin_port = htons(10001);

    int r = inet_pton(AF_INET, "172.20.235.5", &endereco_serv.sin_addr);
    if (r < 0)
    {
        cout << "Não foi possivel estabelecer conexão com o servidor/ Servidor não existe\n";
        return false;
    }

    r = connect(sock_cli, (struct sockaddr *)&endereco_serv, sizeof(endereco_serv));
    if (r < 0)
    {
        cout << "Não foi possivel conectar com o servidor\n";
        return false;
    }

    return true;
}

// Trabalhar tratamento da mensagem
string Client::recebeMsg(int sock_cli) const 
{
    uint32_t tamanho_msg_net;
    ssize_t bytes_recebidos = recv(sock_cli, &tamanho_msg_net, sizeof(tamanho_msg_net), MSG_WAITALL);

    if (bytes_recebidos != sizeof(tamanho_msg_net))
    {
        cerr << "Erro ao receber o tamanho da mensagem.\n";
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
        cerr << "Erro ao receber os dados da mensagem.\n";
        return "";
    }
    
    return string(buffer_msg.begin(), buffer_msg.end());
}

bool Client::enviaMsg(int sock_cli, const string &mensagem) const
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
    if(bytes_enviados < 0){
        cerr << "Erro ao enviar os dados da mensagem." << endl;
        return false;
    }
    
    return true;
}

void Client::loopMsg()
{
    fd_set      fd; // cria o fd aqui para controlar em todas as funcoes
    FD_ZERO(&fd);
    FD_SET(sock_cli, &fd);
    FD_SET(STDIN_FILENO, &fd);
    int         fd_max = sock_cli;
    bool        continua = true;
    bool        aguarde = true;
    string      nome;
    system("clear");
    cout << "Digite seu nome:";
    while (nome.empty())
    {
        getline(cin, nome);
        if (nome.empty())
            cout << "\033[A \033[2K \rNome não pode ser vázio, digite novamente: ";
    }

    printaMenu();

    while (continua)
    {
        string      mensagem;
        fd_set fd_temp = fd;
        int atividade = select(fd_max + 1, &fd_temp, NULL, NULL, NULL);

        if (atividade < 0)
        {
            cout << "Erro no select" << endl;
            break;
        }

        if (FD_ISSET(sock_cli, &fd_temp))
        {
            if(!trataRecebimentoMsg(mensagem))
                break;

            (mensagem.find("aguarde") != string::npos)? aguarde = false : aguarde = true;            
        }

        if (FD_ISSET(STDIN_FILENO, &fd_temp) && aguarde)
        {
            if(!trataMsgUsuario(mensagem, nome))
                break;
        }else if(FD_ISSET(STDIN_FILENO, &fd_temp) && !aguarde){
            cin.clear();
            cin.ignore(10000,'\n');
            cout << "\r<<" << flush;
        }
    }
}

bool Client::trataMsgUsuario(string mensagem,const string& nome) const 
{

    while (mensagem.empty())
            {
                getline(cin, mensagem);
                if (mensagem.empty())
                {
                    cout << "\033[A \033[2K";
                    cout << "\r<<" << flush;
                }
            }
            if (mensagem == "!c")
            {
                printaMenu();
            }
            else if (mensagem == "!s")
            {
                close(sock_cli);
                return false;
            }
            else if (mensagem == "Sys_close" && admin)
            {
                    enviaMsg(sock_cli, mensagem);
                    close(sock_cli);
                    return false;
            }else
            {
                cout << "\r<< " << flush;
                enviaMsg(sock_cli, nome + ";" + mensagem);
            }

    return true;
}

bool Client::trataRecebimentoMsg(string& mensagem) const
{

    pair<string, string>    nome_msg;

    mensagem = recebeMsg(sock_cli);
            if (mensagem.empty())
            {
                cout << "Conexão com o servidor perdida\n";
                close(sock_cli);
                return false;
            }
            nome_msg = trata_msg(mensagem);
            if(nome_msg.first.find("!c") != string::npos){
                printaMenu();
                cout << "\r" << nome_msg.first.substr() << " > " << nome_msg.second << endl;
            cout << "<< " << flush;
            }else{
                cout << "\r" << nome_msg.first << " > " << nome_msg.second << endl;
                cout << "<< " << flush;
            }
            
    return true;
}

pair<string, string> Client::trata_msg(const string& mensagem) const 
{
    unsigned long pos = mensagem.find(';');
    string nome = mensagem.substr(0, pos);
    string msg = mensagem.substr(pos + 1, mensagem.length());
    return {nome, msg};
}

void Client::printaMenu() const
{
    system("clear");
    cout << "________________________________________\n";
    cout << "|_____________CHAT_MESSAGE_____________|\n";
    cout << "| Comandos                             |\n";
    cout << "| Clear = !c                           |\n";
    cout << "| Sair = !s                            |\n";
    cout << "| Fechar Server e sair = Sys_close     |\n";
    cout << "|______________________________________|\n";
    cout << "\n<< " << flush;
}