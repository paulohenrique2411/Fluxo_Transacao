#include <iostream>
#include <string>
#include "cliente.h"

using namespace std;

vector<string> cliente::getLista() const
{
    return id_contas;
}

string cliente::getNome() const
{
    return nome;
}

// string cliente::getId() const
// {
//     return id;
// }

// void cliente::setId(string_view id_conta)
// {
//     id = id_conta;
// }

void cliente::setNome(string_view nome_new)
{
    nome = nome_new;
}

void cliente::addConta(const string& id_conta)
{
    id_contas.push_back(id_conta);
}

// bool cliente::validaConta(std::string_view id_conta) const
// {
//     if(auto it = std::find(id_contas.begin(), id_contas.end(), id_conta); it != id_contas.end()){
//         return true;
//     }
   
//     return false;
// }

bool cliente::remove_conta(string_view id_conta)
{
    if(auto it = std::find(id_contas.begin(), id_contas.end(), id_conta); it != id_contas.end()){
        it->clear();
        return true;
    }
   
    return false;
}