#ifndef GERENCIADORACESSO_H_
#define GERENCIADORACESSO_H_
#include <iostream>
#include <string>
#include <chrono>
#include <mutex>

class gerenciadorAcesso
{
private:
    std::string trava_conta;
    std::mutex mtx_main_trava;
    std::chrono::steady_clock::time_point trava_timestamp;
    bool trava_ativa = false;
public:
   gerenciadorAcesso();
   void ativaTrava(const std::string& aux);
   bool verificaTrava(std::string aux);
};


















#endif