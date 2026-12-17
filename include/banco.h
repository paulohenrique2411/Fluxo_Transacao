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
    std::unordered_map<std::string, std::shared_ptr<contabancaria>> contas;
    std::mutex mtx_contas;
    std::unordered_map<std::string, std::shared_ptr<cliente>> clients;
    banco_db db;
    gerenciadorAcesso ga;
    validador vd;

public:
    explicit banco(const std::string& caminho = "meu_banco.db");
    ~banco();
    bool login(const std::string& id_conta,const std::string& senha);
    bool abrir_conta(const std::string& nome,const std::string& cpf,const std::string& senha);
    bool realizar_transferencia(const std::string&  id_origem,const std::string&  id_destino, long long valor);
    long long consultar_saldo(const std::string& id_conta);
    bool consultahistorico(const std::string& id_conta);
    bool consulta_contas(const std::string& cpf, std::vector<std::string> &lista);
    void closedb();
    std::string gerar_id_robusto() const;
    bool depositar(const std::string& id_conta, long long valor);
    bool sacar(const std::string& id_conta, long long valor);
    bool excluir_conta(const std::string& id_conta);
    void travaConta(const std::string& conta);
    bool verificaTrava(const std::string& conta);
    bool validaConta(const std::string& cpf) const;
    bool verificaNome(const std::string&, std::string *nome);
    void alteraNome(const std::string&,const std::string& nome);
    void clear() const;
};

#endif