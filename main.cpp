#include <iostream>
#include "banco.h"
#include "interfaceUsuario.h"
#include <string>
#include <cctype>

using namespace std;

int main()
{
    banco meu_banco(std::cout);

    interfaceUsuario ui(meu_banco, std::cin, std::cout);    

    ui.executar();
   // teste
    return 0;
}
