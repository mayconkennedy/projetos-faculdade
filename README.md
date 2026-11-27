# Carteira Digital em C

Projeto acadêmico desenvolvido como exercício de programação em linguagem C.

## Objetivo
Simular operações básicas de um banco com quatro clientes cadastrados.

## Funcionalidades
- Cadastro inicial de quatro clientes.
- Tipos de conta: poupança, salário e corrente.
- Abertura e fechamento do banco.
- Depósitos e saques.
- Solicitação de empréstimo para contas poupança e corrente.
- Limite de empréstimo de até 20% do saldo.
- Conta salário não pode solicitar empréstimo.
- Registro de operações (depósito, saque e empréstimo).
- Consulta ao histórico somente quando o banco estiver aberto.
- Consulta de clientes e saldos.

## Tecnologias e conceitos
- Linguagem C
- `struct` e `typedef`
- Vetores
- Funções
- Condicionais (`if` e `else`)
- Laços de repetição (`do while`)
- Entrada e saída (`scanf` e `printf`)

## Como executar
Compile o arquivo `main.c` com um compilador C, por exemplo:

```bash
gcc main.c -o carteira
```

No Windows, execute:

```bash
carteira.exe
```

## Observação
Este é um projeto acadêmico simplificado. Não realiza operações bancárias reais.
