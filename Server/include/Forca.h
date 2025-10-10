#include <iostream>
#include <string>
#include <set>
#include <map>
#include <algorithm>
using namespace std;





struct Partida
{
    int sock_um;
    int sock_dois;
    string mensagem;
    bool continua;
};


class Forca
{
private:
    string palavra_chave;
    string mascara;
    int chances;
    set<char> letras_digitadas;
    bool repetido;
    int sock_definidor;
    int sock_oponente;
    int comando;
    int escolha_um;
    int escolha_dois;
public:
    Forca();
    map<int,string> gereciamento_forca(Partida& part);
    void setMascara();
    void setPalavra_chave(const string& palavra_chave);

    string get_letras_digitadas() const;

    void fazer_Jogada(string chute);
    pair<string, string> verificaVitoria() const;

    void atualizaMascara(char letra);
    
    bool letraJaDigitada(char letra) const;

    void resetLetras();
    void resetChances();

    void tratarInicio(map<int,string>& resposta,const Partida& part);
    void trataPalavra(map<int,string>& resposta,const Partida& part);
    void tratarChute(map<int,string>& resposta,const Partida& part);
    void tratarFim(map<int,string>& resposta, Partida& part);

    string strtolower(string palavra) const;

    static constexpr int INICIO       = 0;
    static constexpr int PALAVRA      = 1;
    static constexpr int CHUTE        = 2;
    static constexpr int FIM          = 3;
    static constexpr int NAO_DEFINIDO = 0;
    static constexpr int CONTINUA     = 1;
    static constexpr int FINALIZA     = 2;

    static constexpr char POSITIVO        ='s';

    static constexpr int MAX_CHANCES  = 6;

};
