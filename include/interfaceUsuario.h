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
    void exibirMenu();
    std::string fluxoDeLogin();
    void processarAberturaConta();
    void processarTransferencia();
    void processarConsultaSaldo();
    void processarConsultaHistorico();
    void processarDeposiar();
    void processarSacar();
    void processarExcluirConta();
    banco& banco_ref_;
    validador validador_;

public:
    interfaceUsuario(banco& b);
    void executar();
};

















#endif