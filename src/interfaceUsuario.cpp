#include "interfaceUsuario.h"

using namespace std;

interfaceUsuario::interfaceUsuario(banco &b) : banco_ref_(b) {}

void interfaceUsuario::executar()
{
    int opc;
    do
    {
        exibirMenu();
        
        
        if (!(cin >> opc))
        {
            Logger::getInstance().log(LogLevel::WARNING, "Usuario forneceu uma entrada invalida " + opc);
            cin.clear();
            cin.ignore(10000,'\n');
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
        cout << "Digite o seu CPF:";
        cin >> cpf;
        if (!validador_.verificanum(cpf.c_str()))
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "O CPF não pode conter letras, digite novamente:";
            continue;
        }
        if (!banco_ref_.validaConta(cpf))
        {
            if (cont > 3)
                return "";
            cout << "O CPF não foi encontrado, tente outro.";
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

        cout << "Numero da conta: " << opc << endl;
        cout << "Essa é a conta desejada? S/N \n";
        cin >> choice;
        if (tolower(choice) == 's')
        {
            aux = opc;
            break;
        }
    }
    if (aux == "")
    {
        cout << "Essa conta não existe, tente com outra conta.";
        return "";
    }
    if (!banco_ref_.verificaTrava(aux))
        return "";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Digite a senha: ";
    cin >> senha;

    while (!(banco_ref_.login(aux, senha)))
    {
        cout << "Digite a senha novamente: ";
        cin >> senha;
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
    cout << "\n Bem vindo ao Banco\n";
    cout << "1 - abrir conta \n";
    cout << "2 - Realizar transferência\n";
    cout << "3 - consultar saldo\n";
    cout << "4 - consultar histórico\n";
    cout << "5 - Depositar\n";
    cout << "6 - Sacar\n";
    cout << "7 - Excluir conta \n";
    cout << "8 - Sair\n";
    cout << "\n\n Digite a opcao:";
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
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Digite o nome do cliente a ser cadastrado: ";
    getline(cin, nome);
    cout << "Digite o cpf do cliente a ser cadastrado: ";
    cin >> cpf;

    if (banco_ref_.validaConta(cpf))
    {
        cout << "Você já tem uma conta conosco, deseja criar outra?  S/N ";
        cin >> opc;
        if (tolower(opc[0]) == 's')
        {
            if (!banco_ref_.verificaNome(cpf, &nome))
            {
                cout << "Seu CPF esta cadastrado com outro nome: " << nome << endl;
                cout << "Deseja alterar ou usar o Nome cadastrado? \n";
                cout << "1 - Alterar \n";
                cout << "2 - Utilizar nome cadastrado \n";
                cin >> opc;
                while (opc[0] != '1' && opc[0] != '2')
                {
                    cout << "opcao invalida, selecione uma opcao valida. \n";
                    cin >> opc;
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
    cout << "Digite a senha: ";
    cin >> senha;
    cout << "Digite a senha novamente: ";
    cin >> senha2;
    while (senha != senha2)
    {
        cout << "Digite a senha: ";
        cin >> senha;
        cout << "Digite a senha novamente: ";
        cin >> senha2;
        if (senha != senha2)
        {
            cout << "As senhas são diferentes digite novamente. \n";
            break;
        }
    }

    banco_ref_.abrir_conta(nome, cpf, senha);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Pressione enter para continuar...";
    cin.get();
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
    cout << "Digite o numero do cpf da conta de destino: \n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin >> cpf;
    while (!validador_.verificanum(cpf.c_str()))
    {
        cout << "O CPF não pode conter letras, digite o nome novamente: ";
    }
    contas = banco_ref_.consulta_contas(cpf);

    if (contas.empty())
    {
        cout << "Não há um conta cadastrada com esse cpf, tente realizar a transferencia com outro cpf.";
        return;
    }

    for (string opc : contas)
    {

        cout << "Numero da conta: " << opc << endl;
        cout << "Essa é a conta desejada? S/N \n";
        cin >> choice;
        if (tolower(choice) == 's')
            aux2 = opc;
    }

    if (aux2 == "")
    {
        cout << "Esse cpf não existe, tente realizar a transferencia com outro cpf.";
        return;
    }
    else if (!(aux2.rfind("Nenhuma", 0)))
    {
        cout << "E necessario selecionar uma conta \n";
        return;
    }

    cout << "Digite o valor a ser transferido: \n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin >> valor;
    val = to_string(valor);

    while (!(validador_.verificanum(val.c_str())) || !(valor > 0))
    {
        if (!validador_.verificanum(val.c_str()))
        {
            cout << "O valor de transferencia deve conter somente numero: ";
            cin >> valor;
            string val = to_string(valor);
        }
        else
        {
            cout << "O valor de transferencia não pode ser R$0, digite outro valor: ";
            cin >> valor;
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
        cout << "\n Esse é o saldo da conta: " << aux << " - R$" << banco_ref_.consultar_saldo(aux) << endl;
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

    cout << "Qual valor deseja depositar? ";
    cin >> valor;
    string val = to_string(valor);

    while (!(validador_.verificanum(val.c_str())) || !(valor > 0))
    {
        if (!validador_.verificanum(val.c_str()))
        {
            cout << "O valor de deposito deve conter somente numero: ";
            cin >> valor;
            string val = to_string(valor);
        }
        else
        {
            cout << "O valor de deposito não pode ser R$0, digite outro valor: ";
            cin >> valor;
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

    cout << "Esse e o saldo atual da sua conta: " << aux << " Saldo: R$" << banco_ref_.consultar_saldo(aux) << endl;

    cout << "Qual o valor que desejas sacar? ";
    cin >> valor;
    string val = to_string(valor);

    while (!(validador_.verificanum(val.c_str())) || !(valor > 0))
    {
        if (!validador_.verificanum(val.c_str()))
        {
            cout << "O valor de saque deve conter somente numero: ";
            cin >> valor;
            string val = to_string(valor);
        }
        else
        {
            cout << "O valor de saque não pode ser R$0, digite outro valor: ";
            cin >> valor;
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
        cout << "Essa conta contém R$" << banco_ref_.consultar_saldo(aux) << " , selecione uma conta de destino para o saldo.\n";

        while (true)
        {

            cout << "Digite o CPF para transferir o saldo:";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin >> cpf;
            contas = banco_ref_.consulta_contas(cpf);
            if (contas.empty())
                break;

            for (string opc : contas)
            {

                cout << "Numero da conta: " << opc << endl;
                cout << "Essa é a conta desejada? S/N \n";
                cin >> choice;
                if (tolower(choice) == 's')
                    aux2 = opc;
            }
            if (aux2 == "")
            {
                cout << "Esse cpf não existe, tente com outro cpf.";
                break;
            }

            if (aux2 == aux)
            {
                cout << "Não pode transferir para a mesma conta. Escolha outra conta.";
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