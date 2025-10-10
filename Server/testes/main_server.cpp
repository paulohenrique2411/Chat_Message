#include <iostream>
#include "Server.h"

using namespace std;

int main(){

    Server sv;

    if(sv.criaConexao())
    sv.LoopInfinito();
 return 0;
}