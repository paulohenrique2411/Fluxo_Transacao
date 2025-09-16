#ifndef VALIDADOR_H_
#define VALIDADOR_H_
#include <iostream>
#include <ctype.h>
#include <cstring>


class validador
{
private:
    std::ostream& out_;
public:
    validador(std::ostream& out);
    bool verificastr(const char *valor);
    bool verificanum(const char *valor);
    bool validaCarac(const std::string &valida);
    bool validaVazio(const char *nome, size_t tam_nome);
};



















#endif