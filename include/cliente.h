#ifndef CLIENTE_H_
#define CLIENTE_H_
#include <iostream>
#include <vector>




class cliente
{
private:
    std::vector<std::string> id_contas;
    std::string id;
    std::string nome;
public:
    std::vector<std::string> getLista();
    void addConta(std::string id_conta);
    bool validaConta(std::string id_conta);
    std::string getNome();
    std::string getId();
    void setId(std::string id_conta);
    void setNome(std::string nome_new);
    bool remove_conta(std::string id_conta);
};






































#endif