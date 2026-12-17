# Fluxo de Transação

Simulador de banco no terminal, feito em C++17. Permite abrir contas, depositar, sacar e transferir valores, com os dados gravados em SQLite e as senhas protegidas por hash.

O foco do projeto é a **consistência do saldo**: cada movimentação é gravada por inteiro ou não é gravada.

## Funcionalidades

- Abertura de conta, com mais de uma conta por CPF
- Depósito, saque e transferência entre contas
- Consulta de saldo e de histórico
- Exclusão de conta, permitida apenas com saldo zerado
- Login por CPF e senha, com bloqueio temporário de 10 segundos após 3 senhas erradas

## Tecnologias

| Tecnologia | Uso |
|---|---|
| C++17 | Linguagem |
| SQLite | Gravação das contas e do histórico |
| libsodium | Hash das senhas (Argon2id) e geração do número da conta |
| GoogleTest | Testes automatizados |
| Make | Compilação |

## Como executar

Requisitos: Linux (ou WSL), `g++` com suporte a C++17 e `make`.

1. Instale as dependências (Ubuntu/Debian):

   ```bash
   sudo apt install g++ make libsqlite3-dev libsodium-dev libgtest-dev libgmock-dev
   ```

2. Clone o repositório:

   ```bash
   git clone https://github.com/paulohenrique2411/Fluxo_Transacao.git
   cd Fluxo_Transacao
   ```

3. Compile e execute:

   ```bash
   make run
   ```

O menu aparece no terminal:

```text
 Bem vindo ao Banco
1 - abrir conta
2 - Realizar transferência
3 - consultar saldo
4 - consultar histórico
5 - Depositar
6 - Sacar
7 - Excluir conta
8 - Sair
```

Na primeira execução são criados, na pasta atual, o banco `meu_banco.db` e o log `banco_app.log`. Os dois ficam fora do Git.

## Testes

```bash
make test
```

Os testes usam um banco SQLite em memória (`:memory:`), então cada um começa do zero e nenhum altera os dados da aplicação. Eles cobrem:

- conta nova com saldo zero
- depósito
- saque acima do saldo
- transferência entre contas e para a própria conta
- login com senha certa e errada
- recusa de senha fraca

## Comandos do Makefile

| Comando | O que faz |
|---|---|
| `make run` | Compila e abre o programa |
| `make test` | Compila e roda os testes |
| `make coverage` | Roda os testes e gera o relatório de cobertura (requer `gcovr`) |
| `make clean` | Apaga os arquivos gerados na compilação |

## Estrutura

```text
├── include/             # Cabeçalhos (.h)
├── src/
│   ├── interfaceUsuario.cpp   # Menus e leitura do teclado
│   ├── banco.cpp              # Regras das operações
│   ├── banco_db.cpp           # Acesso ao SQLite
│   ├── contabancaria.cpp      # Saldo e histórico da conta
│   ├── cliente.cpp            # Cliente e suas contas
│   ├── gerenciadorAcesso.cpp  # Bloqueio por senha errada
│   ├── validador.cpp          # Validação dos dados digitados
│   └── Logger.cpp             # Registro em arquivo
├── main-arq/main.cpp    # Início do programa
├── testegoogle.cpp      # Testes
└── Makefile
```

## Decisões do projeto

- **Transações no banco:** a mudança de saldo e o registro no histórico são gravados juntos, entre `BEGIN` e `COMMIT`. Se algo falha, o `ROLLBACK` desfaz tudo.
- **Memória e banco iguais:** se a gravação falha, o saldo em memória também volta ao valor anterior.
- **Senhas:** somente o hash é gravado, nunca a senha.
- **Caminho do banco configurável:** a classe `banco` recebe o caminho do arquivo no construtor, e por isso os testes conseguem usar um banco em memória.

## Limitações

- Os valores são números inteiros, em reais, sem centavos.
- O CPF é validado apenas quanto a conter só números; os dígitos verificadores não são conferidos.
- O programa é local e atende um usuário por vez.

## Autor

Paulo Henrique - [github.com/paulohenrique2411](https://github.com/paulohenrique2411)
