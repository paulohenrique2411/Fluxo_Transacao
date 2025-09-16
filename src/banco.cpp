#include "banco.h"
#include "Logger.h"
using namespace std;

banco::banco()
{
    db.extracaoDados(contas, clients);
}

std::string banco::gerar_id_robusto()
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para criar id_conta aleatorio ");
    // 1. Uma fonte de aleatoriedade real do sistema (se disponível)
    std::random_device rd;
    // 2. Um gerador de números de alta qualidade, semeado pelo random_device
    std::mt19937 gerador(rd());
    // 3. Uma distribuição que garante números uniformes em um grande intervalo
    std::uniform_int_distribution<unsigned long long> distribuicao;

    // Gera um número aleatório de 64 bits
    return std::to_string(distribuicao(gerador));
}

bool banco::login(string id_conta, string senha)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para validar se a senha está correta");
    if (contas.count(id_conta) != 1)
    {
        cout << "Essa conta não existe ! \n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario informou uma conta invalida para validar a senha, conta informada: " + id_conta);
        return false;
    }

    string hash_banco;

    db.getHashDB(id_conta, &hash_banco);

    if (hash_banco.empty())
        return false;

    if (crypto_pwhash_str_verify(hash_banco.c_str(), senha.c_str(), senha.length()) != 0)
    {
        Logger::getInstance().log(LogLevel::WARNING, "Usuario informou a senha incorreta");
        cout << "Senha incorreta. \n";
        return false;
    }
    Logger::getInstance().log(LogLevel::INFO, "Senha informada pelo usuario estava correta ");
    return true;
}


bool banco::abrir_conta(string nome, string cpf, string senha)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para criar uma conta");
    char aux[256];
    string id_conta = gerar_id_robusto();

    if (!(vd.validaCarac(senha)))
    {
        Logger::getInstance().log(LogLevel::INFO, "Usuario nao forneceu uma senha com caracter especial ");
        return false;
    }

    if (sizeof(nome) > sizeof(aux))
    {
        cout << "Nome e maior do que permitido";
        cout << "Digite o nome do cliente a ser cadastrado: ";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu um valor maior do que o buffer alocado");
        return false;
    }else if(!vd.validaVazio(nome.c_str(),nome.length())){
        Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu um nome vazio para fazer o cadastro.");
        return false;
    }

    char hash_senha[crypto_pwhash_STRBYTES];

    if (sodium_init() < 0)
    {
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao iniciar a biblioteca de criptografia.");
        return false;
    }

    if (crypto_pwhash_str(hash_senha, senha.c_str(), senha.length(), crypto_pwhash_OPSLIMIT_INTERACTIVE, crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0)
    {
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao criar o hash da senha!");
        return false;
    }

    while (!vd.verificastr(nome.c_str()))
    {
        cout << "Nome não pode conter Numeros, digite o nome novamente. \n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu o Nome com numeros");
        return false;
    }
    while (!vd.verificanum(cpf.c_str()))
    {
        cout << "CPF não pode conter caracteres, digite o CPF novamente: \n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu o CPF com caracteres");
        return false;
    }

    contas.emplace(id_conta, make_shared<contabancaria>());
    contas[id_conta]->nova_conta(id_conta, cpf);
    clients.emplace(cpf, make_shared<cliente>());
    clients[cpf]->addConta(id_conta);
    clients[cpf]->setNome(nome);

    cout << "Conta Bancaria criada! \n";
    cout << "Nome cadastrado: " << nome << endl;
    cout << "CPF cadastrado: " << cpf << endl;
    cout << "ID conta: " << id_conta << endl;
    Logger::getInstance().log(LogLevel::INFO, "Criacao de conta realizada com sucesso conta: " + id_conta + " Nome: " + nome + " CPF: " + cpf);
    db.addDadosCont(id_conta, nome, cpf, contas[id_conta]->get_saldo(), hash_senha);
    return true;
}

void banco::realizar_transferencia(const string &id_origem, const string &id_destino, long long valor)
{
    if (id_origem == id_destino)
    {
        cout << "Não é possivel realizar a transferência para a mesma conta. \n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou realizar a transferencia para a mesma conta");
        return;
    }

    lock_guard<mutex> lock(mtx_contas);

    if (!(contas.count(id_origem)))
    {
        cout << "Essa conta não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou realizar a transferencia com uma conta invalida");
        return;
    }
    if (!(contas.count(id_destino)))
    {
        cout << "Conta destino não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou realizar a transferencia para uma conta invalida");
        return;
    }

    if (contas[id_origem]->debitar(valor))
    {
        contas[id_destino]->creditar(valor);

        cout << "Transação realizada!!! \n";
        Logger::getInstance().log(LogLevel::INFO, "usuario realizou uma transacao da conta: " + id_origem + " para a conta: " + id_destino + " no valor de: R$" + to_string(valor));
    }
    else
    {
        cout << "Saldo insuficiente!!";
        Logger::getInstance().log(LogLevel::INFO, "Usuario da conta" + id_origem +
                                                      " não tinha saldo o suficiente para realizar a transferencia de R$" + to_string(valor));
        return;
    }

    contas[id_origem]->add_historico(valor, db.getTIPO_ENVIO(), db.getData(), id_origem, id_destino);
    contas[id_destino]->add_historico(valor, db.getTIPO_RECEBIDO(), db.getData(), id_origem, id_destino);

    db.transferenciaAtomica(id_origem, contas[id_origem]->get_saldo(), id_destino, contas[id_destino]->get_saldo(), valor);
    Logger::getInstance().log(LogLevel::INFO, "Transferencia da conta: " + id_origem + " para a conta: " + id_destino + " com o valor: R$" + to_string(valor) + " realizado com sucesso.");
}

int banco::consultar_saldo(string id_conta)
{
    if (contas.count(id_conta))
    {
        return contas[id_conta]->get_saldo();
    }
    else
    {
        cout << "Essa conta não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou consultar o saldo de uma conta invalida conta: " + id_conta);
    }
    return -1;
}

void banco::consultahistorico(string id_conta)
{
    if (contas.count(id_conta))
    {
        contas[id_conta]->getHistorico();
    }
    else
    {
        cout << "Essa conta não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou consultar o historico de uma conta invalida conta: " + id_conta);
    }
}

void banco::closedb()
{
    db.finaliza();
}

vector<string> banco::consulta_contas(string cpf)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para consultar contas disponiveis com CPF: " + cpf);
    if (clients.count(cpf) > 0)
    {   
        Logger::getInstance().log(LogLevel::INFO, "CPF consultado contem conta bancaria cadastrada");
       return clients[cpf]->getLista();
    }else{
        Logger::getInstance().log(LogLevel::WARNING, "CPF consultado nao contem conta bancaria cadastrada");
        vector<string> vazio;
        return vazio;
    }
}

void banco::depositar(string id_conta, long long valor)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para Depositar valor. ");
    if (contas.count(id_conta) == 0){
        cout << "Essa conta não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou consultar o historico de uma conta invalida conta: " + id_conta);
        return;
    }
    contas[id_conta]->creditar(valor);
    contas[id_conta]->add_historico(valor, db.getTIPO_DEPOSITO(), db.getData(), id_conta, "");
    db.transferencia(id_conta, contas[id_conta]->get_saldo());
    db.addDadosHis(db.getTIPO_DEPOSITO(), db.getData(), id_conta, "", valor);

    cout << "Valor depositado com sucesso!";
    Logger::getInstance().log(LogLevel::INFO, "Usuario realizou o deposito na conta: " + id_conta + " no valor de R$" + to_string(valor));
}

void banco::sacar(string id_conta, long long valor)
{

    if (valor > contas[id_conta]->get_saldo())
    {
        cout << "Não é possivel sacar esse valor tente novamente com um valor disponivel.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario da conta" + id_conta + " tentou sacar R$" + to_string(valor) + ", porem seu saldo nao era o suficiente");
        return;
    }

    contas[id_conta]->debitar(valor);
    contas[id_conta]->add_historico(valor, db.getTIPO_SAQUE(), db.getData(), id_conta, "");
    db.transferencia(id_conta, contas[id_conta]->get_saldo());
    db.addDadosHis(db.getTIPO_SAQUE(), db.getData(), id_conta, "", valor);
    cout << "Saque realizado com sucesso!!\n";
    cout << "Obrigado por usar nosso banco <3";
    Logger::getInstance().log(LogLevel::INFO, "Usuario da conta: " + id_conta + " realizou o saque no valor de R$" + to_string(valor));
}

bool banco::excluir_conta(std::string id_conta, std::string id_conta_destino)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para apagar conta do usuario ");
    if (db.dropContaAtomica(id_conta, id_conta_destino, (contas[id_conta]->get_saldo() + contas[id_conta_destino]->get_saldo())))
    {
        if(!id_conta_destino.empty()){
            realizar_transferencia(id_conta,id_conta_destino, contas[id_conta]->get_saldo());
        }
        
        vector<string> valida = clients[contas[id_conta]->getIdconta()]->getLista();
        if(valida.size() == 1){
        clients.erase(contas[id_conta]->getIdconta());
        }else{
            if(clients[contas[id_conta]->getIdconta()]->remove_conta(id_conta));
        }
        Logger::getInstance().log(LogLevel::INFO, "Conta bancaria excluida do map de clientes");

        contas.erase(id_conta);
        Logger::getInstance().log(LogLevel::INFO, "Conta bancaria excluida do map de contas");
        Logger::getInstance().log(LogLevel::INFO, "Usuario da conta: " + id_conta + " foi excluido com sucesso");
    }
    else
    {
        Logger::getInstance().log(LogLevel::WARNING, "Não foi possivel deletar a conta: " + id_conta + " do usuario:" + clients[contas[id_conta]->getIdconta()]->getNome());
    }

    cout << "Exclusao da conta: " << id_conta << " realizado com sucesso!\n";
    return true;
}

void banco::travaConta(string conta)
{
    ga.ativaTrava(conta);
}

bool banco::verificaTrava(string conta)
{
    return ga.verificaTrava(conta);
}

bool banco::validaConta(string cpf)
{
    if (clients.count(cpf) == 1)
    {
        return true;
    }
    return false;
}

bool banco::verificaNome(string cpf, string *nome)
{
    if (clients[cpf]->getNome() == *nome)
    {
        return true;
    }
    *nome = clients[cpf]->getNome();
    return false;
}

void banco::alteraNome(std::string cpf, std::string nome)
{
    clients[cpf]->setNome(nome);
    db.alteraNome(cpf, nome);
}

void banco::clear()
{
    system("clear");
}