#include "contabancaria.h"
#include "Logger.h"

using namespace std;

int contabancaria::get_saldo() const
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para consultar saldo da conta apontada ");
    return saldo_em_centavos.load();
}

bool contabancaria::creditar(long long valor)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para creditar o valor da conta (true) ");
    saldo_em_centavos.fetch_add(valor);

    return true;
}

bool contabancaria::debitar(long long valor)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para debitar o valor da conta apontada ");
    long long saldo_atual = saldo_em_centavos.load();

    while (saldo_atual >= valor)
    {
        if (saldo_em_centavos.compare_exchange_weak(saldo_atual, saldo_atual - valor))
        {
            return true;
            Logger::getInstance().log(LogLevel::INFO, "Valor debitado com sucesso da conta do usuario. ");
        }
    }
    Logger::getInstance().log(LogLevel::WARNING, "O valor não foi debitado do usuario ");
    return false;
}

void contabancaria::add_historico(long long valor, string tipo, string data_hora, string id_origem, string id_destino)
{
    lock_guard<mutex> lock(mtx_historico);

    transacao t;
    t.valor = valor;
    t.tipo = tipo;
    t.data_hora = data_hora;
    t.id_origem = id_origem;
    t.id_destino = id_destino;
    
    historico.push_back(t);
}

void contabancaria::nova_conta(const string& id_cont,const string& cpf)
{
    id_conta = cpf;
    numero_conta = id_cont;
    saldo_em_centavos.fetch_add(10);
}

void contabancaria::addConta(string id_cont, string cpf, long long saldo)
{
    id_conta = cpf;
    numero_conta = id_cont;
    saldo_em_centavos.fetch_add(saldo);
}

void contabancaria::getHistorico(std::ostream& out_)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada de consulta historico da conta apontada.");
    lock_guard<mutex> lock(mtx_historico);
    out_ << "--------------------------\n";
    out_ << " HISTORICO DE TRANSACOES  \n";
    for (auto &his : historico)
    {
        out_ << "--------------------------\n";
        out_ << "Origem: " << his.id_origem << endl;
        out_ << "Data e hora: " << his.data_hora << endl;
        out_ << "tipo: " << his.tipo << endl;
        out_ << "valor: " << his.valor << endl;
        out_ << "--------------------------\n";
    }
}

void contabancaria::setIdconta(string id){
    id_conta = id;
}

void contabancaria::setNumconta(string num_conta){
    numero_conta = num_conta;
}

string contabancaria::getIdconta(){
    return id_conta;
}

string contabancaria::getNumconta(){
    return numero_conta;
}