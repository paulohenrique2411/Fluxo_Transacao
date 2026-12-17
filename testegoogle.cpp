#include <iostream>
#include "banco.h"
#include "gtest/gtest.h"
#include <string>
#include <cctype>
using namespace std;

class BancoTest : public ::testing::Test {
    protected:
        banco b{":memory:"};

        string criarConta(const string& nome, const string&cpf){
            b.abrir_conta(nome, cpf, "Senha@123");
            vector<string> lista;
            b.consulta_contas(cpf, lista);
            return lista.empty() ? "" : lista.back();
        }
};

TEST_F(BancoTest, DepositoAumentaSaldo){
    string id = criarConta("Ana", "52998224725");

    EXPECT_TRUE(b.depositar(id, 100));
    EXPECT_EQ(b.consultar_saldo(id), 100);
}


TEST_F(BancoTest, ContaAbertaZerada){
    string id = criarConta("Paulo", "56684655646");

    EXPECT_EQ(b.consultar_saldo(id),0);
}

TEST_F(BancoTest, SaqueSuperior){
    string id = criarConta("Yasmin", "40028922");

    EXPECT_TRUE(b.depositar(id,100));
    EXPECT_FALSE(b.sacar(id,101));
    EXPECT_EQ(b.consultar_saldo(id),100);
}

TEST_F(BancoTest, TransferenciaEntreContas){
    string id = criarConta("Danilo", "400289222");
    string id2 = criarConta("Pedro", "400289220");
    
    EXPECT_TRUE(b.depositar(id,100));

    EXPECT_TRUE(b.realizar_transferencia(id, id2, 50));

    EXPECT_EQ(b.consultar_saldo(id),50);
    EXPECT_EQ(b.consultar_saldo(id2),50);
}

TEST_F(BancoTest, TransferenciaMesmaConta){
    string id = criarConta("Leandro", "789456123");

    EXPECT_TRUE(b.depositar(id,100));

    EXPECT_FALSE(b.realizar_transferencia(id, id, 50));
}

TEST_F(BancoTest, LoginSenhaFalsaEVerdadeira){
    string id = criarConta("Fernando", "12345678");
    
    EXPECT_TRUE(b.login(id,"Senha@123"));

    EXPECT_FALSE(b.login(id,"qualquer"));
}

TEST_F(BancoTest, SenhaFraca){
    EXPECT_FALSE(b.abrir_conta("nome", "741852963", "Senha"));
}


int main()
{
    ::testing::InitGoogleTest();

    return RUN_ALL_TESTS();
}