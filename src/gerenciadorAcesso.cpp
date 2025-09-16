#include "gerenciadorAcesso.h"
#include "Logger.h"

using namespace std;

gerenciadorAcesso::gerenciadorAcesso(ostream& out): out_(out){}

void gerenciadorAcesso::ativaTrava(string aux)
{
    Logger::getInstance().log(LogLevel::WARNING, "Chamada para travar a conta: " + aux);
    trava_conta = aux;
    trava_ativa = true;
    trava_timestamp = chrono::steady_clock::now();
    out_ << "Varias tentativas de acesso, tente novamente mais tarde.\n";
}

bool gerenciadorAcesso::verificaTrava(string aux){
    Logger::getInstance().log(LogLevel::INFO, "Chamada para verificar se a conta esta travada");
    if (trava_ativa)
    {
        auto now = chrono::steady_clock::now();
        auto elapsed_seconds = chrono::duration_cast<chrono::seconds>(now - trava_timestamp).count();
        if (elapsed_seconds >= 10)
        {
            Logger::getInstance().log(LogLevel::WARNING, "Trava da conta: " + trava_conta + " foi desativada");
            trava_ativa = false;
            trava_conta = "";
        }
    }
    lock_guard<mutex> lock(mtx_main_trava);
    if (trava_ativa && trava_conta == aux)
    {
        Logger::getInstance().log(LogLevel::WARNING, "A conta que o usuario esta tentando acessar esta temporariamente travada.");
        out_ << "Não é possivel realizar a transação agora. Conta de origem esta travada temporariamente. " << endl;
        return false;
    }
    return true;
}