#include <iostream>
#include "Client.h"

using namespace std;


int main(int arg,char* argv[]){
    bool adm = false;
    if (argv[1] != nullptr){
        if (strcmp(argv[1],"1234") == 0)
    {
        cout << "voce é admin.\n";
        adm = true;
    }
    else{
        cout << "Senha de admin incorreta.\n";
    }
    }
    
    
    
    Client cli(adm);
    if(!cli.conectaServidor()) return 0;
    cli.loopMsg();
    cout << "Conexão com o servidor encerrada";
    
    return 0;
}