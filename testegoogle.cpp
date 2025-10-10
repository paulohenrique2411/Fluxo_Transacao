#include <iostream>
#include "banco.h"
#include "gtest/gtest.h"
#include <string>
#include <cctype>
#include "interfaceUsuario.h"
using namespace std;

TEST(Testeabirconta, Acertos){
    banco meu_banco;
    interfaceUsuario ui(meu_banco);

    bool res = ui.executar();

    ASSERT_EQ(res, true);
}

TEST(Testeabirconta, Erros){
    banco meu_banco;
    interfaceUsuario ui(meu_banco);

    bool res = ui.executar();

    ASSERT_EQ(res, true);
}


int main()
{
    ::testing::InitGoogleTest();

    return RUN_ALL_TESTS();
}