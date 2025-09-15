#include <iostream>
#include "banco.h"
#include "gtest/gtest.h"
#include <string>
#include <cctype>

using namespace std;

TEST(Testeabirconta, abreConta1){
    banco meu_banco;
    string nome = "ABA";
    string cpf = "11";
    string senha = "senh@com8caracter";

    bool res = meu_banco.abrir_conta(nome, cpf,senha);

    ASSERT_EQ(res, true);
    meu_banco.closedb();
}

TEST(Testeabirconta, abreConta2){
    banco meu_banco;
    string nome = "ABAtwo";
    string cpf = "12";
    string senha = "senh@com8caracter";

    bool res = meu_banco.abrir_conta(nome, cpf,senha);

    ASSERT_EQ(res, true);
    meu_banco.closedb();
}

TEST(Testeabirconta, abreConta3){
    banco meu_banco;
    string nome = "ABAthree";
    string cpf = "13";
    string senha = "senh@com8caracter";

    bool res = meu_banco.abrir_conta(nome, cpf,senha);

    ASSERT_EQ(res, true);
    meu_banco.closedb();
}




int main()
{
    ::testing::InitGoogleTest();

    return RUN_ALL_TESTS();
}