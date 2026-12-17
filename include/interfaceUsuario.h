#ifndef INTERFACE_USUARIO_H_
#define INTERFACE_USUARIO_H_
#include "banco.h"
#include "validador.h"
#include "Logger.h"
#include <iostream>
#include <vector>

class interfaceUsuario
{
private:
    void exibirMenu() const;
    bool fluxoDeLogin(std::string& aux);
    void processarAberturaConta();
    void processarTransferencia();
    void processarConsultaSaldo();
    void processarConsultaHistorico();
    void processarDeposiar();
    void processarSacar();
    void processarExcluirConta();
    long long lerValor();
    banco& banco_ref_;
    validador validador_;

public:
    explicit interfaceUsuario(banco& b);
    bool executar();
};

















#endif