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
    sqlite3 *db;
    const char* TIPO_ENVIO = "-TRANSFERENCIA";
    const char* TIPO_RECEBIDO = "+TRANSFERENCIA_RECEBIDA";
    const char* TIPO_DEPOSITO = "+DEPOSITO";
    const char* TIPO_SAQUE = "-SAQUE";
    std::string erro;
public:

    explicit banco_db(const std::string& caminho);

    void finaliza();

    bool addDadosHis(const std::string& tipo,const std::string& data_hora,const std::string& id_origem,const std::string& id_destino, long long saldo);

    bool addDadosCont(const std::string& id_origem,const std::string& nome,const std::string& cpf, long long saldo,const std::string& hash_senha);

    bool extracaoDados(std::unordered_map<std::string,std::shared_ptr<contabancaria>>& contas, std::unordered_map<std::string, std::shared_ptr<cliente>>& clients);

    std::string getTIPO_ENVIO() const;

    std::string getTIPO_RECEBIDO() const;

    std::string getTIPO_SAQUE() const;

    std::string getTIPO_DEPOSITO() const;    

    bool transferencia(const std::string& id_origem, long long saldo_origem);

    void getHashDB(const std::string& id_conta, std::string* senha_hash);

    bool alteraNome(const std::string& cpf,const std::string& nome);

    bool dropconta(const std::string& id_conta);

    bool drophistorico(const std::string& id_conta);

    bool transferenciaAtomica(const std::string& id_origem, long long valor_origem,const std::string& id_destino, long long valor_destino, long long valor_transacao);

    bool dropContaAtomica(const std::string& id_conta);

    bool movimentacaoAtomica(const std::string& id_conta, long long novo_saldo, const std::string& tipo, long long valor);

    std::string getData() const;

};


























#endif