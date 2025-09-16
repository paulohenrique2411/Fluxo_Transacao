#ifndef BANCO_DB_H_
#define BANCO_DB_H_
#include <sqlite3.h>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <memory>
#include <mutex>
#include "contabancaria.h"
#include "cliente.h"
#include <cstring>
#include <string>

class banco_db
{
private:
    std::ostream& out_;
    sqlite3 *db;
    const char* TIPO_ENVIO = "-TRANSFERENCIA";
    const char* TIPO_RECEBIDO = "+TRANSFERENCIA_RECEBIDA";
    const char* TIPO_DEPOSITO = "+DEPOSITO";
    const char* TIPO_SAQUE = "-SAQUE";
    std::string erro;
public:

    banco_db(std::ostream& out);

    void finaliza();

    bool addDadosHis(std::string tipo , std::string data_hora, std::string id_origem, std::string id_destino, long long saldo);

    bool addDadosCont(std::string id_origem,std::string nome,std::string cpf, long long saldo, std::string hash_senha);

    bool extracaoDados(std::unordered_map<std::string,std::shared_ptr<contabancaria>>& contas, std::unordered_map<std::string, std::shared_ptr<cliente>>& clients);

    std::string getTIPO_ENVIO();

    std::string getTIPO_RECEBIDO();

    std::string getTIPO_SAQUE();

    std::string getTIPO_DEPOSITO();    

    bool transferencia(std::string id_origem, long long saldo_origem);

    void getHashDB(std::string id_conta, std::string* senha_hash);

    bool alteraNome(std::string cpf, std::string nome);

    bool dropconta(std::string id_conta);

    bool drophistorico(std::string id_conta);

    bool transferenciaAtomica(std::string id_origem, long long valor_origem, std::string id_destino, long long valor_destino, long long valor_transacao);

    bool dropContaAtomica(std::string id_conta, std::string id_destino, long long valor_total);

    std::string getData();

};


























#endif