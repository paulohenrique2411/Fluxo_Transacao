#include "contabancaria.h"
#include "Logger.h"

using namespace std;

long long contabancaria::get_saldo() const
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

void contabancaria::add_historico(long long valor,string_view tipo,string_view data_hora,string_view id_origem,string_view id_destino)
{
    scoped_lock<mutex> lock(mtx_historico);

    transacao t;
    t.valor = valor;
    t.tipo = tipo;
    t.data_hora = data_hora;
    t.id_origem = id_origem;
    t.id_destino = id_destino;
    
    historico.push_back(t);
}

void contabancaria::nova_conta(std::string_view id_cont,std::string_view cpf)
{
    id_conta = cpf;
    numero_conta = id_cont;
    saldo_em_centavos.fetch_add(10);
}

void contabancaria::addConta(std::string_view id_cont, std::string_view cpf, long long saldo)
{
    id_conta = cpf;
    numero_conta = id_cont;
    saldo_em_centavos.fetch_add(saldo);
}

void contabancaria::getHistorico(std::ostream& out_)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada de consulta historico da conta apontada.");
    scoped_lock<mutex> lock(mtx_historico);
    out_ << "--------------------------\n";
    out_ << " HISTORICO DE TRANSACOES  \n";
    for (const auto &his : historico)
    {
        out_ << "--------------------------\n";
        out_ << "Origem: " << his.id_origem << endl;
        out_ << "Data e hora: " << his.data_hora << endl;
        out_ << "tipo: " << his.tipo << endl;
        out_ << "valor: " << his.valor << endl;
        out_ << "--------------------------\n";
    }
}

void contabancaria::setIdconta(std::string_view id){
    id_conta = id;
}

void contabancaria::setNumconta(std::string_view num_conta){
    numero_conta = num_conta;
}

string contabancaria::getIdconta() const
{
    return id_conta;
}

string contabancaria::getNumconta() const
{
    return numero_conta;
}