#include <iostream>
#include <string>
#include "cliente.h"

using namespace std;

vector<string> cliente::getLista()
{
    return id_contas;
}

string cliente::getNome()
{
    return nome;
}

string cliente::getId()
{
    return id;
}

void cliente::setId(string id_conta)
{
    id = id_conta;
}

void cliente::setNome(string nome_new)
{
    nome = nome_new;
}

void cliente::addConta(std::string id_conta)
{
    id_contas.push_back(id_conta);
}

bool cliente::validaConta(std::string id_conta)
{

    for (string opc : id_contas)
    {
        if (opc == id_conta)
        {
            return true;
        }
    }

    return false;
}

bool cliente::remove_conta(string id_conta)
{

    for (size_t i = 0; i < id_contas.size(); i++)
    {
        if (id_contas[i] == id_conta)
        {
            id_contas[i].erase();
            return true;
        }
    }
    return false;
}