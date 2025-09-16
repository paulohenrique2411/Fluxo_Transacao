#include "banco_db.h"
#include "Logger.h"
using namespace std;

banco_db::banco_db(ostream& out): out_(out)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamda iniciador do banco de dados ");
    int rc = sqlite3_open("meu_banco.db", &db);
    //char** errochar;
    if (rc)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Não foi possivel abrir o banco de dados, tente novamente ERRO SQL" + erro );
    }
    else
    {
        Logger::getInstance().log(LogLevel::INFO, "Banco de dados criado com sucesso ");
    }

    const char *command = "CREATE TABLE IF NOT EXISTS contas("
                          "id_conta TEXT NOT NULL PRIMARY KEY,"
                          "nome TEXT NOT NULL,"
                          "cpf TEXT NOT NULL,"
                          "saldo INTEGER NOT NULL, senha_hash TEXT NOT NULL);";

    rc = sqlite3_exec(db, command, nullptr, nullptr, NULL);

    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "ERRO SQL" + erro );
    }
    else
    {
        Logger::getInstance().log(LogLevel::INFO, "Banco de dados iniciado com sucesso ");
    }

    const char *command_2 = "CREATE TABLE IF NOT EXISTS historico("
                            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                            "tipo TEXT NOT NULL,"
                            "data_hora TEXT NOT NULL,"
                            "id_origem TEXT NOT NULL,"
                            "id_destino TEXT,"
                            "saldo INTEGER NOT NULL);";

    rc = sqlite3_exec(db, command_2, nullptr, nullptr, NULL );

    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "ERRO SQL" + erro );
    }
    Logger::getInstance().log(LogLevel::INFO, "Banco de dados e Tabelas foram criados com sucesso ");
}

bool banco_db::addDadosHis(string tipo, string data_hora, string id_origem, string id_destino, long long saldo)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para adicionar dados na tabela historico do banco de dados ");
    sqlite3_stmt *stmt;
    int rc;
    const char *command = "INSERT INTO historico (tipo,data_hora,id_origem,id_destino,saldo)"
                          "VALUES(?,?,?,?,?);";

    rc = sqlite3_prepare_v2(db, command, -1, &stmt, NULL);

    //                 tipo + "," + data_hora + "," + id_origem + "," + id_destino + "," + to_string(saldo) +
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao preparar o statement  ERRO SQL" + erro );
        return false;
    }

    sqlite3_bind_text(stmt, 1, tipo.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, data_hora.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, id_origem.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, id_destino.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int64(stmt, 5, saldo);

    // executa com os parametros
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao executar o statement de historico  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }
    Logger::getInstance().log(LogLevel::INFO, "Dados adicionados a Tabela Historico no banco de dados realizada com sucesso ");
    return true;
}

bool banco_db::addDadosCont(string id_origem, string nome, string cpf, long long saldo, string hash_senha)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para adicionar conta no banco de dados. ");
    sqlite3_stmt *stmt;
    int rc;
    const char *command = "INSERT INTO contas (id_conta,nome,cpf,saldo,senha_hash)"
                          "VALUES(?,?,?,?,?);";

    // + id_origem + "," + nome + "," + cpf + "," + to_string(saldo) +

    rc = sqlite3_prepare_v2(db, command, -1, &stmt, NULL);

    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao preparar statement  ERRO SQL" + erro );
        return false;
    }

    sqlite3_bind_text(stmt, 1, id_origem.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, nome.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, cpf.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int64(stmt, 4, saldo);
    sqlite3_bind_text(stmt, 5, hash_senha.c_str(), -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao executar o statement de contas ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }
    Logger::getInstance().log(LogLevel::INFO, "Conta: " + id_origem +  " adicionada com sucesso na Tabela contas no banco de dados");
    sqlite3_finalize(stmt);
    return true;
}

void banco_db::finaliza()
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para finalizar o banco de dados. ");
    sqlite3_close(db);
}

bool banco_db::extracaoDados(std::unordered_map<std::string, std::shared_ptr<contabancaria>> &contas, std::unordered_map<std::string, std::shared_ptr<cliente>> &clients)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada Extracao do Banco de dados ");
    sqlite3_stmt *stmt;
    int rc;
    const char *command = "SELECT * FROM contas";
    rc = sqlite3_prepare_v2(db, command, -1, &stmt, NULL);

    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao consultar a TABELA contas no banco de dados  ERRO SQL" + erro );
        return false;
    }

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        const char *nome = (const char *)sqlite3_column_text(stmt, 1);
        const char *cpf = (const char *)sqlite3_column_text(stmt, 2);
        const char *id_conta = (const char *)sqlite3_column_text(stmt, 0);
        long long valor = sqlite3_column_int64(stmt, 3);

        out_ << "NOME:" << nome << endl;
        out_ << "CPF:" << cpf << endl;
        out_ << "ID_CONTA:" << id_conta << endl;

        contas.emplace(id_conta, make_shared<contabancaria>());
        contas[id_conta]->addConta(id_conta, cpf, valor);

        clients.emplace(cpf, make_shared<cliente>());
        clients[cpf]->addConta(id_conta);
        clients[cpf]->setNome(nome);
    }
    Logger::getInstance().log(LogLevel::INFO, "Inclusao de dados local realizada ");
    sqlite3_finalize(stmt);

    if (rc != SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao consultar a TABELA contas no banco de dados  ERRO SQL" + erro );
        return false;
    }

    const char *command_2 = "SELECT * FROM historico";
    rc = sqlite3_prepare_v2(db, command_2, -1, &stmt, NULL);

    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao realizar a consulta na TABELA historico  ERRO SQL" + erro );
        return false;
    }

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        const char *tipo = (const char *)sqlite3_column_text(stmt, 1);
        const char *data_hora = (const char *)sqlite3_column_text(stmt, 2);
        const char *id_origem = (const char *)sqlite3_column_text(stmt, 3);
        const char *id_destino = (const char *)sqlite3_column_text(stmt, 4);
        long long valor = sqlite3_column_int64(stmt, 5);

        if (strcmp(tipo, TIPO_ENVIO) == 0)
        {
            if (contas.count(id_origem) == 1)
            {
                contas[id_origem]->add_historico(valor, tipo, data_hora, id_origem, id_destino);
            }
        }
        else if (strcmp(tipo, TIPO_RECEBIDO) == 0)
        {
            if (contas.count(id_destino) == 1)
            {
                contas[id_destino]->add_historico(valor, tipo, data_hora, id_origem, id_destino);
            }
        }
        else if (strcmp(tipo, TIPO_DEPOSITO) == 0)
        {
            if (contas.count(id_origem) == 1)
            {
                contas[id_origem]->add_historico(valor, tipo, data_hora, id_origem, id_destino);
            }
        }
        else
        {
            if (contas.count(id_origem) == 1)
            {
                contas[id_origem]->add_historico(valor, tipo, data_hora, id_origem, id_destino);
            }
        }
    }
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao realizar a consulta na TABELA historico ERRO SQL" + erro );
        return false;
    }
    Logger::getInstance().log(LogLevel::INFO, "Extracao de dados do banco de dados realizada com sucesso! ");
    return true;
}

std::string banco_db::getTIPO_ENVIO()
{
    return TIPO_ENVIO;
}

std::string banco_db::getTIPO_RECEBIDO()
{
    return TIPO_RECEBIDO;
}

string banco_db::getTIPO_SAQUE()
{
    return TIPO_SAQUE;
}

string banco_db::getTIPO_DEPOSITO()
{
    return TIPO_DEPOSITO;
}

bool banco_db::transferencia(std::string id_origem, long long saldo_origem)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada de transferencia no banco de dados. ");
    sqlite3_stmt *stmt = nullptr;
    int rc;

    const char *command = "UPDATE contas SET saldo = ? WHERE id_conta = ?;";

    rc = sqlite3_prepare_v2(db, command, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao preparar statement UPDATE  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_bind_int64(stmt, 1, saldo_origem);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro de saldo  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }

    rc = sqlite3_bind_text(stmt, 2, id_origem.c_str(), -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro de id_conta  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao executar o UPDATE  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);

    return true;
}

bool banco_db::alteraNome(string cpf, string nome)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para alterar nome no banco de dados.");
    sqlite3_stmt *stmt = nullptr;
    int rc;

    const char *command = "UPDATE contas SET nome = ? WHERE cpf = ?;";

    rc = sqlite3_prepare_v2(db, command, -1, &stmt, NULL);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao preparar statement UPDATE  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_bind_text(stmt, 1, nome.c_str(), -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro de nome  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }

    rc = sqlite3_bind_text(stmt, 2, cpf.c_str(), -1, SQLITE_TRANSIENT);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro de cpf  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao executar o UPDATE  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    Logger::getInstance().log(LogLevel::INFO, "Nome do usuario do CPF "+ cpf + " foi alterado com sucesso no banco de dados");

    return true;
}

void banco_db::getHashDB(string id_conta, string *senha_hash)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada consulta de hash no banco de dados ");
    sqlite3_stmt *stmt;
    int rc;
    const char *command = "SELECT senha_hash FROM contas WHERE id_conta = ?;";

    rc = sqlite3_prepare_v2(db, command, -1, &stmt, NULL);

    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao preparar statement  ERRO SQL" + erro );
        return;
    }

    rc = sqlite3_bind_text(stmt, 1, id_conta.c_str(), -1, SQLITE_STATIC);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro id_conta  ERRO SQL" + erro );
        return;
    }

    if ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        const char *aux = (const char *)sqlite3_column_text(stmt, 0);
        *senha_hash = aux;
    }
    else if (rc == SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu um numero de conta que nao existe conta:" + id_conta );
        sqlite3_finalize(stmt);
        return;
    }
    else
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao executar o statement de senha  ERRO SQL" + erro );
    }

    sqlite3_finalize(stmt);
}

bool banco_db::dropconta(string id_conta)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para excluir conta do banco de dados. ");
    sqlite3_stmt *stmt;
    int rc;
    const char *command = "DELETE FROM contas WHERE id_conta = ?;";

    rc = sqlite3_prepare_v2(db, command, -1, &stmt, NULL);

    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao preparar statement  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_bind_text(stmt, 1, id_conta.c_str(), -1, SQLITE_STATIC);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro id_conta  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao executar o statement de senha  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    return true;
}

bool banco_db::drophistorico(std::string id_conta)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para excluir historico do banco de dados");
    sqlite3_stmt *stmt;
    int rc;
    const char *command = "DELETE FROM historico WHERE (id_origem = ? AND tipo = ?) OR (id_destino = ? AND tipo = ?);";

    rc = sqlite3_prepare_v2(db, command, -1, &stmt, NULL);

    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao preparar statement  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_bind_text(stmt, 1, id_conta.c_str(), -1, SQLITE_STATIC);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro id_conta  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_bind_text(stmt, 2, TIPO_ENVIO, -1, SQLITE_STATIC);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro tipo  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_bind_text(stmt, 3, id_conta.c_str(), -1, SQLITE_STATIC);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro id_conta2  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_bind_text(stmt, 4, TIPO_RECEBIDO, -1, SQLITE_STATIC);
    if (rc != SQLITE_OK)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Falha ao ligar o parametro tipo2  ERRO SQL" + erro );
        return false;
    }

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE)
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao executar o statement de senha  ERRO SQL" + erro );
        sqlite3_finalize(stmt);
        return false;
    }

    sqlite3_finalize(stmt);
    Logger::getInstance().log(LogLevel::INFO, "Historico da conta" + id_conta + " excluido do banco de dados com sucesso ");
    return true;
}

bool banco_db::transferenciaAtomica(std::string id_origem, long long valor_origem, std::string id_destino, long long valor_destino, long long valor_transacao)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada transferencia Atomica no banco de dados ");
    sqlite3_exec(db, "BEGIN TRANSACTION;", NULL, 0, NULL);

    bool sucesso1 = transferencia(id_origem, valor_origem);
    bool sucesso2 = transferencia(id_destino, valor_destino);
    bool sucesso3 = addDadosHis(getTIPO_ENVIO(), getData(), id_origem, id_destino, valor_transacao);
    bool sucesso4 = addDadosHis(getTIPO_RECEBIDO(), getData(), id_origem, id_destino, valor_transacao);

    if (sucesso1 && sucesso2 && sucesso3 && sucesso4)
    {
        Logger::getInstance().log(LogLevel::INFO, "Transferencia atomica da conta " + id_origem + " para a conta " + id_destino + "realizada com sucesso. ");
        sqlite3_exec(db, "COMMIT;", NULL, 0, NULL);
        return true;
    }
    else
    {
        erro = sqlite3_errmsg(db);
        Logger::getInstance().log(LogLevel::INFO, "Nao foi possivel realizar a transferencia atomica da conta " + id_origem + " a conta " + id_destino + "no banco de dados ERRO SQL:" + erro );
        sqlite3_exec(db, "ROLLBACK;", NULL, 0, NULL);
        return false;
    }
}

bool banco_db::dropContaAtomica(std::string id_conta, std::string id_destino, long long valor_total)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para excluir conta do banco de dados ");

    sqlite3_exec(db, "BEGIN TRANSACTION;", NULL, 0, NULL);

    bool sucesso2 = dropconta(id_conta);
    bool sucesso3 = drophistorico(id_conta);

    if (valor_total > 0)
    {
        Logger::getInstance().log(LogLevel::INFO, "Usuario da conta " + id_conta + " tem saldo disponivel e sera transferido antes da exclusao da conta ");
        bool sucesso1 = transferencia(id_destino, valor_total);

        if (sucesso1 && sucesso2 && sucesso3)
        {
            Logger::getInstance().log(LogLevel::INFO, "Conta " + id_conta + " excluida do banco de dados e valor transferido com sucesso. ");
            sqlite3_exec(db, "COMMIT;", NULL, 0, NULL);
            return true;
        }
        else
        {
            erro = sqlite3_errmsg(db);
            Logger::getInstance().log(LogLevel::WARNING, "Não foi possivel realizar a exclusao da conta " + id_conta + " no banco de dados ERRO SQL:" + erro );
            sqlite3_exec(db, "ROLLBACK;", NULL, 0, NULL);
            return false;
        }
    }else{
        Logger::getInstance().log(LogLevel::INFO, "Usuario nao possuia saldo na conta " + id_conta + " a conta sera exluida");
        if (sucesso2 && sucesso3)
        {
            Logger::getInstance().log(LogLevel::INFO, "Conta " + id_conta + " excluida do banco de dados com sucesso.");
            sqlite3_exec(db, "COMMIT;", NULL, 0, NULL);
            return true;
        }
        else
        {
            erro = sqlite3_errmsg(db);
            Logger::getInstance().log(LogLevel::WARNING, "Nao foi possivel realizar a exclusao da conta " + id_conta + " no banco de dados ERRO SQL" + erro  );
            sqlite3_exec(db, "ROLLBACK;", NULL, 0, NULL);
            return false;
        }
    }
}

string banco_db::getData()
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para obter a data e hora atual (true)");
    time_t timestamp = time(NULL);
    struct tm datetime = *localtime(&timestamp);

    char data_hora[50];
    strftime(data_hora, 50, "%d/%m/%y - %H:%M:%S", &datetime);
    return data_hora;
}