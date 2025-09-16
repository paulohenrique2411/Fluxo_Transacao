#include "validador.h"

using namespace std;

validador::validador(ostream& out): out_(out){}


bool validador::verificastr(const char *valor)
{
    for (int i = 0; valor[i] != '\0'; i++)
    {
        if (!(isalpha(valor[i])) && !(valor[i] == ' '))
        {
            return false;
        }
    }

    return true;
}

bool validador::verificanum(const char *valor)
{

    for (int i = 0; valor[i] != '\0'; i++)
    {
        if (!(isdigit(valor[i])))
        {
            return false;
        }
    }

    return true;
}

bool validador::validaCarac(const string &valida)
{
    if(valida.size() < 8 ){
        cout << "Senha deve conter pelo menos 8 caracters, incluindo um caracter especial.\n";
        return false;
    }
    for (char c : valida)
    {
        if (!isalnum(c))
        {
            return true;
        }
    }
    cout << "Senha não contém caracter especial, deve haver pelo menos um caracter especial. A#_@ \n";
    return false;
}

bool validador::validaVazio(const char* nome, size_t tam_nome){
size_t cont = 0;
size_t contcarac = 0;
if(nome[0] == ' '){
    cout << "Primeiro caracter nao pode ser vazio.\n";
    return false;
}
for (size_t i = 0; i < tam_nome; i++)
{
    if(nome[i] == ' ') cont++;
    if(!isalpha(nome[i]) && !(nome[i] == ' ')) contcarac++;
}

if(contcarac >= 1){
 return true;
}
else if (cont == tam_nome)
{
    cout << "Nome invalido, Contem somente caracter vazio.";
    return false;
}

return true;

}