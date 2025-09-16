#ifndef BANCO_H_
#define BANCO_H_
#include <iostream>
#include <string>
#include <unordered_map>
#include <memory>
#include <mutex>
#include "contabancaria.h"
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <algorithm>
#include <cstring>
#include <unistd.h>
#include <limits>
#include "cliente.h"
#include "banco_db.h"
#include "argon2.h"
#include "sodium.h"
#include "validador.h"
#include "gerenciadorAcesso.h"

class banco
{
private:
    std::ostream& out_;
    std::unordered_map<std::string, std::shared_ptr<contabancaria>> contas;
    std::mutex mtx_contas;
    std::unordered_map<std::string, std::shared_ptr<cliente>> clients;
    // std::mutex mtx_clients;
    banco_db db;
    gerenciadorAcesso ga;
    validador vd;

public:
    banco(std::ostream& out);
    ~banco();
    bool login(std::string id_conta, std::string senha);
    bool abrir_conta(std::string nome, std::string cpf, std::string senha);
    void realizar_transferencia(const std::string &id_origem, const std::string &id_destino, long long valor);
    int consultar_saldo(std::string id_conta);
    void consultahistorico(std::string id_conta);
    std::vector<std::string> consulta_contas(std::string);
    void closedb();
    std::string consulta_cpf(std::string cpf);
    std::string gerar_id_robusto();
    void depositar(std::string id_conta, long long valor);
    void sacar(std::string id_conta, long long valor);
    bool excluir_conta(std::string id_conta, std::string id_conta_destino);
    void travaConta(std::string conta);
    bool verificaTrava(std::string conta);
    bool validaConta(std::string cpf);
    bool verificaNome(std::string cpf, std::string *nome);
    void alteraNome(std::string cpf, std::string nome);
    void clear();
};

#endif