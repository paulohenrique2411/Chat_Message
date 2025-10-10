#include "Forca.h"

Forca::Forca(): sock_definidor(0) , sock_oponente(0), comando(0) {}

map<int,string> Forca::gereciamento_forca(Partida& part){
    if (sock_definidor == 0) sock_definidor = part.sock_um;
    if (sock_oponente == 0) sock_oponente = part.sock_dois;
    map<int,string> resposta;
    part.continua = true;

    switch (comando)
    {
    case INICIO:
        tratarInicio(resposta, part);
        return resposta;
        break;
    case PALAVRA:
        trataPalavra(resposta, part);
        return resposta;
        break;
    case CHUTE:
        tratarChute(resposta, part);
        return resposta;
    case FIM:
        tratarFim(resposta, part);
        return resposta;
        break;
    default:
        break;
    }
        
    return resposta;
}

void Forca::setMascara(){
    string mascara(palavra_chave.length(),'_');
    this->mascara = mascara;
}

void Forca::setPalavra_chave(const string& palavra_chave){
    this->palavra_chave = palavra_chave;
}

string Forca::get_letras_digitadas() const
{
    string retorno;
    for (auto letra : letras_digitadas)
    {
        retorno += letra;
        retorno += "-";
    }
    return retorno.substr(0, retorno.length()-1);
}

void Forca::fazer_Jogada(string chute){
    char letra = tolower(chute[0]);
    repetido = false;

    if(chute.length() > 1){

        if (chute == palavra_chave)
        {
            mascara = chute;
            return;
        }else{
            chances -= 1;
        }    
    }else{

        if (!letraJaDigitada(letra))
        {
            if(palavra_chave.find(letra) != string::npos){
                atualizaMascara(letra);
            }else{
                chances -= 1;
            }
            letras_digitadas.insert(toupper(letra));
        }else{
            repetido = true;
        }
    }
}

pair<string, string> Forca::verificaVitoria() const
{
    pair<string, string> resposta;
    resposta.first = "[CONTINUA]";
    if (mascara == palavra_chave)
    {
        resposta.first  = "O oponente descobriu a palavra chave\ndeseja continuar? s/n:";
        resposta.second = "Você conseguiu descobriu a palavra chave\ndeseja continuar? s/n:";
    }else if(chances == 0){
        resposta.first  = "O oponente não descobriu a palavra chave\ndeseja continuar? s/n:";
        resposta.second = "Você não conseguiu descobriu a palavra chave\ndeseja continuar? s/n:";
    }

    return resposta;
}


void Forca::atualizaMascara(char letra){
    for (size_t i = 0; i < mascara.length(); i++)
    {
        if(palavra_chave[i] == letra) mascara[i] = letra;
    }
}


bool Forca::letraJaDigitada(char letra) const
{
    return letras_digitadas.find(toupper(letra)) != letras_digitadas.end();
}

void Forca::resetLetras(){
    letras_digitadas.clear();
}
void Forca::resetChances(){
        chances = MAX_CHANCES;
}

void Forca::tratarInicio(map<int,string>& resposta,const Partida& part){
        resposta[sock_definidor] = "Bem vindo ao Forca! \nDefina a palavra chave:";
        resposta[sock_oponente] = "Bem vindo ao Forca! \naguarde o definidor escolher a palavra.";
        comando = PALAVRA;
        chances = MAX_CHANCES;
}

void Forca::trataPalavra(map<int,string>& resposta,const Partida& part){
    palavra_chave = strtolower(part.mensagem);
    setMascara();
    resposta[sock_definidor] = "Chances:" + to_string(chances) + "\nLetras digitadas:" + get_letras_digitadas() + "\nPalavra chave:" + mascara + "\naguarde o oponente..";
    resposta[sock_oponente] = "Chances:" + to_string(chances) + "\nLetras digitadas:" + get_letras_digitadas() + "\nPalavra chave:" + mascara + "\nDigite uma letra ou chute a palavra:";
    comando = CHUTE;
}

void Forca::tratarChute(map<int,string>& resposta, const Partida& part){
    fazer_Jogada(part.mensagem);
        if(verificaVitoria().first.find("CONTINUA") == string::npos){
            comando = FIM;
            resposta[sock_definidor] = verificaVitoria().first;
            resposta[sock_oponente] = verificaVitoria().second;
            escolha_um = NAO_DEFINIDO;
            escolha_dois = NAO_DEFINIDO;
            return;
        }
        if (!repetido)
        {
        resposta[sock_definidor] = "Chances:" + to_string(chances) + "\nLetras digitadas:" + get_letras_digitadas() + "\nPalavra chave:" + mascara + "\naguarde o oponente..";
        resposta[sock_oponente] = "Chances:" + to_string(chances) + "\nLetras digitadas:" + get_letras_digitadas() + "\nPalavra chave:" + mascara + "\nDigite uma letra ou chute a palavra:";
        }else{
        resposta[sock_definidor] = "Chances:" + to_string(chances) + "\nLetras digitadas:" + get_letras_digitadas() + "\nPalavra chave:" + mascara + "\naguarde o oponente..";
        resposta[sock_oponente] = "Chances:" + to_string(chances) + "\nLetras digitadas:" + get_letras_digitadas() + "\nPalavra chave:" + mascara + "\nA letra:\"" + part.mensagem + "\" já foi digitada." "\nDigite uma letra ou chute a palavra:";
        }
        
        comando = CHUTE;
}

void Forca::tratarFim(map<int,string>& resposta, Partida& part){
    if(escolha_um == NAO_DEFINIDO){
        (part.mensagem[0] == POSITIVO) ? escolha_um = CONTINUA : escolha_um = FINALIZA;
        resposta[part.sock_um] = "";
        return;
    }else{
        (part.mensagem[0] == POSITIVO) ? escolha_dois = CONTINUA : escolha_dois = FINALIZA;
    }

    if (escolha_um == CONTINUA && escolha_dois == CONTINUA)
    {
        sock_definidor = part.sock_dois;
        sock_oponente = part.sock_um;
        resetChances();
        resetLetras();
        resposta[sock_definidor] = "Agora você é o Definidor \nDefina a palavra chave:";
        resposta[sock_oponente] = "Agora você deve descobrir a palavra \naguarde o definidor escolher a palavra.";
        comando = PALAVRA;
    }else{
        part.continua = false;
        resposta[part.sock_um] = "";
    }
}

string Forca::strtolower(string palavra) const
{
    transform(palavra.begin(),palavra.end(), palavra.begin(), [](unsigned char s){
        return tolower(s);
    });
    return palavra;
}