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
    int get_saldo() const;
    void add_historico(long long valor, std::string tipo, std::string data_hora,std::string id_origem,std::string id_destino);
    void nova_conta(const std::string& id_cont,const std::string& cpf);                
    void getHistorico(std::ostream& out_);
    void setIdconta(std::string id);
    void setNumconta(std::string num_conta);
    std::string getIdconta();
    std::string getNumconta();
    void addConta(std::string id_conta, std::string cpf, long long saldo);
};


























#endif