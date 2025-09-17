#ifndef CONTABANCARIA_H_
#define CONTABANCARIA_H_
#include <iostream>
#include <atomic>
#include <vector>
#include <mutex>
#include <string>
#include "transacao.h"
#include <unordered_map>
#include <memory>
#include <random>
#include <sstream>


class contabancaria
{
private:
    std::string id_conta;
    std::string numero_conta;
    std::atomic<long long> saldo_em_centavos;
    std::vector<transacao> historico;
    mutable std::mutex mtx_historico;

public:
    bool debitar(long long valor);
    bool creditar(long long valor);
    long long get_saldo() const;
    void add_historico(long long valor,std::string_view tipo,std::string_view data_hora,std::string_view id_origem,std::string_view id_destino);
    void nova_conta(std::string_view id_cont,std::string_view cpf);                
    void getHistorico(std::ostream& out_);
    void setIdconta(std::string_view id);
    void setNumconta(std::string_view num_conta);
    std::string getIdconta() const;
    std::string getNumconta() const;
    void addConta(std::string_view id_conta,std::string_view cpf, long long saldo);
};


























#endif