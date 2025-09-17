#ifndef CLIENTE_H_
#define CLIENTE_H_
#include <iostream>
#include <vector>
#include <algorithm>




class cliente
{
private:
    std::vector<std::string> id_contas;
    std::string id;
    std::string nome;
public:
    std::vector<std::string> getLista() const;
    void addConta(const std::string& id_conta);
    bool validaConta(std::string_view id_conta) const;
    std::string getNome() const;
    std::string getId() const;
    void setId(std::string_view id_conta);
    void setNome(std::string_view nome_new);
    bool remove_conta(std::string_view id_conta);
};






































#endif