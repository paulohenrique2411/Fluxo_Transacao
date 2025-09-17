#ifndef VALIDADOR_H_
#define VALIDADOR_H_
#include <iostream>
#include <ctype.h>
#include <cstring>


class validador
{
public:
    bool verificastr(const char *valor) const;
    bool verificanum(const char *valor) const;
    bool validaCarac(const std::string &valida) const;
    bool validaVazio(const char *nome, size_t tam_nome) const;
};



















#endif