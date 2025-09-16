#include "interfaceUsuario.h"

using namespace std;

interfaceUsuario::interfaceUsuario(banco &b,istream& in, ostream& out) : banco_ref_(b), in_(in), out_(out), validador_(out) {}

void interfaceUsuario::executar()
{
    int opc;
    do
    {
        exibirMenu();
        
        
        if (!(in_ >> opc))
        {
            Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu uma entrada invalida " + opc);
            in_.clear();
            in_.ignore(10000,'\n');
            opc = 0;
            continue;
        }else{
            Logger::getInstance().log(LogLevel::INFO, "Usuario forneceu uma entrada: " + opc);
        }

        switch (opc)
        {
        case 1:
            processarAberturaConta();
            break;
        case 2:
            processarTransferencia();
            break;
        case 3:
            processarConsultaSaldo();
            break;
        case 4:
            processarConsultaHistorico();
            break;
        case 5:
            processarDeposiar();
            break;
        case 6:
            processarSacar();
            break;
        case 7:
            processarExcluirConta();
            break;
        default:
            break;
        }

    } while (opc != 8);
}

string interfaceUsuario::fluxoDeLogin()
{
    string cpf;
    vector<string> contas;
    string senha;
    char choice;
    string aux;
    int cont = 0;

    while (true)
    {
        out_ << "Digite o seu CPF:";
        in_ >> cpf;
        if (!validador_.verificanum(cpf.c_str()))
        {
            in_.ignore(numeric_limits<streamsize>::max(), '\n');
            out_ << "O CPF não pode conter letras, digite novamente:";
            continue;
        }
        if (!banco_ref_.validaConta(cpf))
        {
            if (cont > 3)
                return "";
            out_ << "O CPF não foi encontrado, tente outro.";
            cont++;
            continue;
        }
        break;
    }
    cont = 0;
    contas = banco_ref_.consulta_contas(cpf);
    if (contas.size() == 0)
        return "";

    for (string opc : contas)
    {

        out_ << "Numero da conta: " << opc << endl;
        out_ << "Essa é a conta desejada? S/N \n";
        in_ >> choice;
        if (tolower(choice) == 's')
        {
            aux = opc;
            break;
        }
    }
    if (aux == "")
    {
        out_ << "Essa conta não existe, tente com outra conta.";
        return "";
    }
    if (!banco_ref_.verificaTrava(aux))
        return "";
    in_.ignore(numeric_limits<streamsize>::max(), '\n');
    out_ << "Digite a senha: ";
    in_ >> senha;

    while (!(banco_ref_.login(aux, senha)))
    {
        out_ << "Digite a senha novamente: ";
        in_ >> senha;
        cont++;
        if (cont == 3)
        {
            banco_ref_.travaConta(aux);
            aux = "";
            break;
        }
    }
    return aux;
}

void interfaceUsuario::exibirMenu()
{
    Logger::getInstance().log(LogLevel::INFO, "Solicitado ao usuario uma entrada");
    out_ << "\n Bem vindo ao Banco\n";
    out_ << "1 - abrir conta \n";
    out_ << "2 - Realizar transferência\n";
    out_ << "3 - consultar saldo\n";
    out_ << "4 - consultar histórico\n";
    out_ << "5 - Depositar\n";
    out_ << "6 - Sacar\n";
    out_ << "7 - Excluir conta \n";
    out_ << "8 - Sair\n";
    out_ << "\n\n Digite a opcao:";
}

void interfaceUsuario::processarAberturaConta()
{
    string nome;
    string cpf;
    string senha;
    string senha2;
    char opc[1];

    banco_ref_.clear();
    Logger::getInstance().log(LogLevel::INFO, "Usuario selecionou a opcao [1 - abrir conta] ");
    in_.ignore(numeric_limits<streamsize>::max(), '\n');
    out_ << "Digite o nome do cliente a ser cadastrado: ";
    getline(in_, nome);
    out_ << "Digite o cpf do cliente a ser cadastrado: ";
    in_ >> cpf;

    if (banco_ref_.validaConta(cpf))
    {
        out_ << "Você já tem uma conta conosco, deseja criar outra?  S/N ";
        in_ >> opc;
        if (tolower(opc[0]) == 's')
        {
            if (!banco_ref_.verificaNome(cpf, &nome))
            {
                out_ << "Seu CPF esta cadastrado com outro nome: " << nome << endl;
                out_ << "Deseja alterar ou usar o Nome cadastrado? \n";
                out_ << "1 - Alterar \n";
                out_ << "2 - Utilizar nome cadastrado \n";
                in_ >> opc;
                while (opc[0] != '1' && opc[0] != '2')
                {
                    out_ << "opcao invalida, selecione uma opcao valida. \n";
                    in_ >> opc;
                }
                if (opc[0] == '1')
                {
                    banco_ref_.alteraNome(cpf, nome);
                }
            }
        }
        else
        {
            return;
        }
    }
    out_ << "Digite a senha: ";
    in_ >> senha;
    out_ << "Digite a senha novamente: ";
    in_ >> senha2;
    while (senha != senha2)
    {
        out_ << "Digite a senha: ";
        in_ >> senha;
        out_ << "Digite a senha novamente: ";
        in_ >> senha2;
        if (senha != senha2)
        {
            out_ << "As senhas são diferentes digite novamente. \n";
            break;
        }
    }

    banco_ref_.abrir_conta(nome, cpf, senha);

    in_.ignore(numeric_limits<streamsize>::max(), '\n');
    out_ << "Pressione enter para continuar...";
    in_.get();
}

void interfaceUsuario::processarTransferencia()
{
    string aux2;
    long long valor;
    string val;
    vector<string> contas;
    string cpf;
    char choice;

    banco_ref_.clear();
    Logger::getInstance().log(LogLevel::INFO, "Usuario selecionou a opcao [2 - Realizar transferência] ");
    string aux = fluxoDeLogin();
    if (aux == "")
        return;
    out_ << "Digite o numero do cpf da conta de destino: \n";
    in_.ignore(numeric_limits<streamsize>::max(), '\n');
    in_ >> cpf;
    while (!validador_.verificanum(cpf.c_str()))
    {
        out_ << "O CPF não pode conter letras, digite o nome novamente: ";
    }
    contas = banco_ref_.consulta_contas(cpf);

    if (contas.empty())
    {
        out_ << "Não há um conta cadastrada com esse cpf, tente realizar a transferencia com outro cpf.";
        return;
    }

    for (string opc : contas)
    {

        out_ << "Numero da conta: " << opc << endl;
        out_ << "Essa é a conta desejada? S/N \n";
        in_ >> choice;
        if (tolower(choice) == 's')
            aux2 = opc;
    }

    if (aux2 == "")
    {
        out_ << "Esse cpf não existe, tente realizar a transferencia com outro cpf.";
        return;
    }
    else if (!(aux2.rfind("Nenhuma", 0)))
    {
        out_ << "E necessario selecionar uma conta \n";
        return;
    }

    out_ << "Digite o valor a ser transferido: \n";
    in_.ignore(numeric_limits<streamsize>::max(), '\n');
    in_ >> valor;
    val = to_string(valor);

    while (!(validador_.verificanum(val.c_str())) || !(valor > 0))
    {
        if (!validador_.verificanum(val.c_str()))
        {
            out_ << "O valor de transferencia deve conter somente numero: ";
            in_ >> valor;
            string val = to_string(valor);
        }
        else
        {
            out_ << "O valor de transferencia não pode ser R$0, digite outro valor: ";
            in_ >> valor;
            string val = to_string(valor);
        }
    }

    banco_ref_.realizar_transferencia(aux, aux2, valor);
}

void interfaceUsuario::processarConsultaSaldo()
{

    banco_ref_.clear();
    Logger::getInstance().log(LogLevel::INFO, "Usuario selecionou a opcao [3 - consultar saldo] ");

    string aux = fluxoDeLogin();
    if (aux == "")
        return;
    if (!(banco_ref_.consultar_saldo(aux) == -1))
    {
        out_ << "\n Esse é o saldo da conta: " << aux << " - R$" << banco_ref_.consultar_saldo(aux) << endl;
    }
}

void interfaceUsuario::processarConsultaHistorico()
{

    banco_ref_.clear();
    Logger::getInstance().log(LogLevel::INFO, "Usuario selecionou a opcao [4 - consultar histórico] ");

    string aux = fluxoDeLogin();
    if (aux == "")
        return;
    banco_ref_.consultahistorico(aux);
}

void interfaceUsuario::processarDeposiar()
{
    string cpf;
    vector<string> contas;
    string senha;
    long long valor;

    banco_ref_.clear();
    Logger::getInstance().log(LogLevel::INFO, "Usuario selecionou a opcao [5 - Depositar] ");
    string aux = fluxoDeLogin();
    if (aux == "")
        return;

    out_ << "Qual valor deseja depositar? ";
    in_ >> valor;
    string val = to_string(valor);

    while (!(validador_.verificanum(val.c_str())) || !(valor > 0))
    {
        if (!validador_.verificanum(val.c_str()))
        {
            out_ << "O valor de deposito deve conter somente numero: ";
            in_ >> valor;
            string val = to_string(valor);
        }
        else
        {
            out_ << "O valor de deposito não pode ser R$0, digite outro valor: ";
            in_ >> valor;
            string val = to_string(valor);
        }
    }
    banco_ref_.depositar(aux, valor);
}

void interfaceUsuario::processarSacar()
{
    long long valor;

    banco_ref_.clear();
    Logger::getInstance().log(LogLevel::INFO, "Usuario selecionou a opcao [6 - Sacar] ");
    string aux = fluxoDeLogin();
    if (aux == "")
        return;

    out_ << "Esse e o saldo atual da sua conta: " << aux << " Saldo: R$" << banco_ref_.consultar_saldo(aux) << endl;

    out_ << "Qual o valor que desejas sacar? ";
    in_ >> valor;
    string val = to_string(valor);

    while (!(validador_.verificanum(val.c_str())) || !(valor > 0))
    {
        if (!validador_.verificanum(val.c_str()))
        {
            out_ << "O valor de saque deve conter somente numero: ";
            in_ >> valor;
            string val = to_string(valor);
        }
        else
        {
            out_ << "O valor de saque não pode ser R$0, digite outro valor: ";
            in_ >> valor;
            string val = to_string(valor);
        }
    }
    banco_ref_.sacar(aux, valor);
}

void interfaceUsuario::processarExcluirConta()
{
    string cpf;
    vector<string> contas;
    string aux2;
    char choice;

    banco_ref_.clear();
    Logger::getInstance().log(LogLevel::INFO, "Usuario selecionou a opcao [7 - Excluir conta] ");
    string aux = fluxoDeLogin();
    if (aux == "")
        return;
    if (banco_ref_.consultar_saldo(aux) > 0)
    {
        out_ << "Essa conta contém R$" << banco_ref_.consultar_saldo(aux) << " , selecione uma conta de destino para o saldo.\n";

        while (true)
        {

            out_ << "Digite o CPF para transferir o saldo:";
            in_.ignore(numeric_limits<streamsize>::max(), '\n');
            in_ >> cpf;
            contas = banco_ref_.consulta_contas(cpf);
            if (contas.empty())
                break;

            for (string opc : contas)
            {

                out_ << "Numero da conta: " << opc << endl;
                out_ << "Essa é a conta desejada? S/N \n";
                in_ >> choice;
                if (tolower(choice) == 's')
                    aux2 = opc;
            }
            if (aux2 == "")
            {
                out_ << "Esse cpf não existe, tente com outro cpf.";
                break;
            }

            if (aux2 == aux)
            {
                out_ << "Não pode transferir para a mesma conta. Escolha outra conta.";
                continue;
            }
            else
            {
                break;
            }
        }
    }
    banco_ref_.excluir_conta(aux, aux2);
}