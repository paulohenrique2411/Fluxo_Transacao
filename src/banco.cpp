#include "banco.h"
#include "Logger.h"
using namespace std;

banco::banco(const std::string& caminho): db(caminho)
{
    db.extracaoDados(contas, clients);
}

banco::~banco(){
    closedb();
}

std::string banco::gerar_id_robusto() const
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para criar id_conta aleatorio ");
    
    uint64_t gerador;

    randombytes_buf(&gerador, sizeof(gerador));

    // Gera um número aleatório de 64 bits
    return std::to_string(gerador);
}

bool banco::login(const string& id_conta,const string& senha)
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


bool banco::abrir_conta(const string& nome,const string& cpf,const string& senha)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para criar uma conta");
    string aux;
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

    if (sodium_init() < 0)
    {
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao iniciar a biblioteca de criptografia.");
        return false;
    }
    char hash_senha[crypto_pwhash_STRBYTES];
    if (crypto_pwhash_str(hash_senha, senha.c_str(), senha.length(), crypto_pwhash_OPSLIMIT_INTERACTIVE, crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0)
    {
        Logger::getInstance().log(LogLevel::ERROR, "Erro ao criar o hash da senha!");
        return false;
    }

    if(!vd.verificastr(nome.c_str()))
    {
        cout << "Nome não pode conter Numeros, digite o nome novamente. \n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu o Nome com numeros");
        return false;
    }
    if(!vd.verificanum(cpf.c_str()))
    {
        cout << "CPF não pode conter caracteres, digite o CPF novamente: \n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu o CPF com caracteres");
        return false;
    }

    contas.try_emplace(id_conta, make_shared<contabancaria>());
    contas[id_conta]->nova_conta(id_conta, cpf);
    clients.try_emplace(cpf, make_shared<cliente>());
    clients[cpf]->addConta(id_conta);
    clients[cpf]->setNome(nome);

    cout << "Conta Bancaria criada! \n";
    cout << "Nome cadastrado: " << nome << endl;
    cout << "CPF cadastrado: " << cpf << endl;
    cout << "ID conta: " << id_conta << endl;
    Logger::getInstance().log(LogLevel::INFO, "Criacao de conta realizada com sucesso conta: " + id_conta);
    db.addDadosCont(id_conta, nome, cpf, contas[id_conta]->get_saldo(), hash_senha);
    return true;
}

bool banco::realizar_transferencia(const string& id_origem,const string&  id_destino, long long valor)
{
    if (id_origem == id_destino)
    {
        cout << "Não é possivel realizar a transferência para a mesma conta. \n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou realizar a transferencia para a mesma conta");
        return false;
    }
    scoped_lock<mutex> lock(mtx_contas);

    if (!(contas.count(id_origem)))
    {
        cout << "A conta: " + id_origem +" não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou realizar a transferencia com uma conta invalida");
        return false;
    }
    if (!(contas.count(id_destino)))
    {
        cout << "A conta " +  id_destino +" destino não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou realizar a transferencia para uma conta invalida");
        return false;
    }

    if (contas[id_origem]->debitar(valor))
    {
        contas[id_destino]->creditar(valor);
    }
    else
    {
        cout << "Saldo insuficiente!!\n";
        Logger::getInstance().log(LogLevel::INFO, "Usuario da conta" + id_origem +
                                                      " não tinha saldo o suficiente para realizar a transferencia de R$" + to_string(valor));
        return false;
    }

    if(!db.transferenciaAtomica(id_origem, contas[id_origem]->get_saldo(), id_destino, contas[id_destino]->get_saldo(), valor)){
        contas[id_origem]->creditar(valor);
        contas[id_destino]->debitar(valor);
        Logger::getInstance().log(LogLevel::ERROR, "Não foi possivel realizar a transação do usuário.");
        cout << "Não foi possivel realizar a transação, tente novamente mais tarde.\n";
        return false;
    }

    contas[id_origem]->add_historico(valor, db.getTIPO_ENVIO(), db.getData(), id_origem, id_destino);
    contas[id_destino]->add_historico(valor, db.getTIPO_RECEBIDO(), db.getData(), id_origem, id_destino);

    cout << "Transação realizada!!! \n";
    Logger::getInstance().log(LogLevel::INFO, "usuario realizou uma transacao da conta: " + id_origem + " para a conta: " + id_destino + " no valor de: R$" + to_string(valor));

    return true;
}

long long banco::consultar_saldo(const string& id_conta)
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

bool banco::consultahistorico(const string& id_conta)
{
    if (contas.count(id_conta))
    {
        contas[id_conta]->getHistorico(cout);
        return true;
    }
    else
    {
        cout << "Essa conta não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou consultar o historico de uma conta invalida conta: " + id_conta);
        return false;
    }
}

void banco::closedb()
{
    db.finaliza();
}

bool banco::consulta_contas(const string& cpf, vector<string> &lista)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para consultar contas disponiveis com CPF");
    if (clients.count(cpf) > 0)
    {   
        Logger::getInstance().log(LogLevel::INFO, "CPF consultado contem conta bancaria cadastrada");
       lista = clients[cpf]->getLista();
       return true;
    }else{
        Logger::getInstance().log(LogLevel::WARNING, "CPF consultado nao contem conta bancaria cadastrada");
        return false;
    }
}

bool banco::depositar(const string& id_conta, long long valor)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para Depositar valor. ");
    if (contas.count(id_conta) == 0){
        cout << "Essa conta não existe, tente novamente com uma conta valida.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario tentou consultar o historico de uma conta invalida conta: " + id_conta);
        return false;
    }
    if(!contas[id_conta]->creditar(valor)){
        cout << "Não foi possivel realizar o deposito na conta " + id_conta + ".\n";
        Logger::getInstance().log(LogLevel::WARNING, "Não foi possivel creditar o valor na conta do usuário: " + id_conta);
        return false;
    }
    
    if(!db.movimentacaoAtomica(id_conta,contas[id_conta]->get_saldo(), db.getTIPO_DEPOSITO(), valor)){
        contas[id_conta]->debitar(valor);
        cout << "Não foi possivel realizar o deposito na conta " + id_conta + ".\n";
        Logger::getInstance().log(LogLevel::ERROR, "Movimentacao atomica falhou e nao foi possivel depositar.");
        return false;
    }
    contas[id_conta]->add_historico(valor, db.getTIPO_DEPOSITO(), db.getData(), id_conta, "");
    cout << "Valor depositado com sucesso!";
    Logger::getInstance().log(LogLevel::INFO, "Usuario realizou o deposito na conta: " + id_conta + " no valor de R$" + to_string(valor));
    return true;
}

bool banco::sacar(const string& id_conta, long long valor)
{

    if (valor > contas[id_conta]->get_saldo())
    {
        cout << "Não é possivel sacar esse valor tente novamente com um valor disponivel.\n";
        Logger::getInstance().log(LogLevel::WARNING, "Usuario da conta" + id_conta + " tentou sacar R$" + to_string(valor) + ", porem seu saldo nao era o suficiente");
        return false;
    }

    if(!contas[id_conta]->debitar(valor)){
        cout << "Não foi possivel realizar o saque na conta " + id_conta + ".\n";
        Logger::getInstance().log(LogLevel::WARNING, "Não foi possivel realizar o saque do valor na conta do usuário: " + id_conta);
        return false;
    }
    

    if(!db.movimentacaoAtomica(id_conta,contas[id_conta]->get_saldo() , db.getTIPO_SAQUE(), valor)){
        contas[id_conta]->creditar(valor);
        cout << "Não foi possivel realizar o saque na conta " + id_conta + ".\n";
        Logger::getInstance().log(LogLevel::ERROR, "Movimentacao atomica falhou e nao foi possivel saque.");
        return false;
    }
    contas[id_conta]->add_historico(valor, db.getTIPO_SAQUE(), db.getData(), id_conta, "");
    cout << "Saque realizado com sucesso!!\n";
    cout << "Obrigado por usar nosso banco <3";
    Logger::getInstance().log(LogLevel::INFO, "Usuario da conta: " + id_conta + " realizou o saque no valor de R$" + to_string(valor));
    return true;
}

bool banco::excluir_conta(const std::string& id_conta)
{
    Logger::getInstance().log(LogLevel::INFO, "Chamada para apagar conta do usuario ");
    if (db.dropContaAtomica(id_conta))
    {
        if(vector<string> valida = clients[contas[id_conta]->getIdconta()]->getLista(); valida.size() == 1){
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
        return false;
    }

    cout << "Exclusao da conta: " << id_conta << " realizado com sucesso!\n";
    return true;
}

void banco::travaConta(const string& conta)
{
    ga.ativaTrava(conta);
}

bool banco::verificaTrava(const string& conta)
{
    return ga.verificaTrava(conta);
}

bool banco::validaConta(const string& cpf) const 
{
    if (clients.count(cpf) == 1)
    {
        return true;
    }
    return false;
}

bool banco::verificaNome(const string& cpf, string *nome)
{
    if (clients[cpf]->getNome() == *nome)
    {
        return true;
    }
    *nome = clients[cpf]->getNome();
    return false;
}

void banco::alteraNome(const std::string& cpf,const std::string& nome)
{
    clients[cpf]->setNome(nome);
    db.alteraNome(cpf, nome);
}

void banco::clear() const
{
    system("clear");
}