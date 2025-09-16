#include <iostream>
#include "banco.h"
#include "interfaceUsuario.h"
#include <string>
#include <cctype>

using namespace std;

int main()
{
    banco meu_banco;

    interfaceUsuario ui(meu_banco);    

    ui.executar();
    //teste

    meu_banco.closedb();
    return 0;
}
