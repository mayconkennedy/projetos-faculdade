#include <stdio.h>
#include <string.h>

#define TOTAL_CLIENTES 4
#define MAX_HISTORICO 100

typedef struct {
    char nome[50];
    int tipoConta; /* 1 = poupanca, 2 = salario, 3 = corrente */
    float saldo;
} Cliente;

typedef struct {
    int cliente;
    char operacao; /* d = deposito, s = saque, e = emprestimo */
    float valor;
} Registro;

Cliente clientes[TOTAL_CLIENTES];
Registro historico[MAX_HISTORICO];
int quantidadeRegistros = 0;
int bancoAberto = 0;

void cadastrarClientes(void) {
    int i;

    printf("=== CADASTRO DOS 4 CLIENTES ===\n");

    for (i = 0; i < TOTAL_CLIENTES; i++) {
        printf("\nCliente %d\n", i + 1);

        printf("Nome: ");
        scanf(" %49[^\n]", clientes[i].nome);

        printf("Tipo de conta (1 - Poupanca, 2 - Salario, 3 - Corrente): ");
        scanf("%d", &clientes[i].tipoConta);

        while (clientes[i].tipoConta < 1 || clientes[i].tipoConta > 3) {
            printf("Tipo invalido. Digite 1, 2 ou 3: ");
            scanf("%d", &clientes[i].tipoConta);
        }

        printf("Saldo inicial: R$ ");
        scanf("%f", &clientes[i].saldo);

        while (clientes[i].saldo < 0) {
            printf("Saldo nao pode ser negativo. Digite novamente: R$ ");
            scanf("%f", &clientes[i].saldo);
        }
    }
}

void mostrarClientes(void) {
    int i;

    printf("\n=== CLIENTES ===\n");
    for (i = 0; i < TOTAL_CLIENTES; i++) {
        printf("%d - %s | Conta: ", i + 1, clientes[i].nome);

        if (clientes[i].tipoConta == 1)
            printf("Poupanca");
        else if (clientes[i].tipoConta == 2)
            printf("Salario");
        else
            printf("Corrente");

        printf(" | Saldo: R$ %.2f\n", clientes[i].saldo);
    }
}

void registrarOperacao(int indice, char operacao, float valor) {
    if (quantidadeRegistros < MAX_HISTORICO) {
        historico[quantidadeRegistros].cliente = indice;
        historico[quantidadeRegistros].operacao = operacao;
        historico[quantidadeRegistros].valor = valor;
        quantidadeRegistros++;
    } else {
        printf("Historico cheio. Operacao nao foi registrada.\n");
    }
}

void depositar(void) {
    int numero;
    float valor;

    mostrarClientes();
    printf("\nNumero do cliente para deposito (1 a 4): ");
    scanf("%d", &numero);

    if (numero < 1 || numero > TOTAL_CLIENTES) {
        printf("Cliente invalido.\n");
        return;
    }

    printf("Valor do deposito: R$ ");
    scanf("%f", &valor);

    if (valor <= 0) {
        printf("Valor invalido.\n");
        return;
    }

    clientes[numero - 1].saldo += valor;
    registrarOperacao(numero - 1, 'd', valor);
    printf("Deposito realizado! Novo saldo: R$ %.2f\n", clientes[numero - 1].saldo);
}

void sacar(void) {
    int numero;
    float valor;

    mostrarClientes();
    printf("\nNumero do cliente para saque (1 a 4): ");
    scanf("%d", &numero);

    if (numero < 1 || numero > TOTAL_CLIENTES) {
        printf("Cliente invalido.\n");
        return;
    }

    printf("Valor do saque: R$ ");
    scanf("%f", &valor);

    if (valor <= 0) {
        printf("Valor invalido.\n");
        return;
    }

    if (valor > clientes[numero - 1].saldo) {
        printf("Saldo insuficiente.\n");
        return;
    }

    clientes[numero - 1].saldo -= valor;
    registrarOperacao(numero - 1, 's', valor);
    printf("Saque realizado! Novo saldo: R$ %.2f\n", clientes[numero - 1].saldo);
}

void solicitarEmprestimo(void) {
    int numero;
    float valor, limite;

    mostrarClientes();
    printf("\nNumero do cliente para emprestimo (1 a 4): ");
    scanf("%d", &numero);

    if (numero < 1 || numero > TOTAL_CLIENTES) {
        printf("Cliente invalido.\n");
        return;
    }

    if (clientes[numero - 1].tipoConta == 2) {
        printf("Conta salario nao tem direito a emprestimo neste sistema.\n");
        return;
    }

    limite = clientes[numero - 1].saldo * 0.20f;
    printf("Limite de emprestimo: R$ %.2f\n", limite);
    printf("Valor solicitado: R$ ");
    scanf("%f", &valor);

    if (valor <= 0 || valor > limite) {
        printf("Valor invalido. O emprestimo deve ser de ate 20%% do saldo.\n");
        return;
    }

    clientes[numero - 1].saldo += valor;
    registrarOperacao(numero - 1, 'e', valor);
    printf("Emprestimo aprovado! Novo saldo: R$ %.2f\n", clientes[numero - 1].saldo);
}

void consultarHistorico(void) {
    int i;

    if (!bancoAberto) {
        printf("O banco precisa estar aberto para consultar o historico.\n");
        return;
    }

    printf("\n=== HISTORICO DO BANCO ===\n");

    if (quantidadeRegistros == 0) {
        printf("Nenhuma operacao registrada ainda.\n");
        return;
    }

    for (i = 0; i < quantidadeRegistros; i++) {
        printf("%d. Cliente: %s | Operacao: ", i + 1,
               clientes[historico[i].cliente].nome);

        if (historico[i].operacao == 'd')
            printf("Deposito");
        else if (historico[i].operacao == 's')
            printf("Saque");
        else
            printf("Emprestimo");

        printf(" | Valor: R$ %.2f\n", historico[i].valor);
    }
}

void menuBanco(void) {
    int opcao;

    do {
        printf("\n=== BANCO ABERTO ===\n");
        printf("1 - Deposito\n");
        printf("2 - Saque\n");
        printf("3 - Emprestimo\n");
        printf("4 - Consultar clientes e saldos\n");
        printf("5 - Consultar historico\n");
        printf("6 - Fechar banco\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1)
            depositar();
        else if (opcao == 2)
            sacar();
        else if (opcao == 3)
            solicitarEmprestimo();
        else if (opcao == 4)
            mostrarClientes();
        else if (opcao == 5)
            consultarHistorico();
        else if (opcao == 6) {
            bancoAberto = 0;
            printf("Banco fechado.\n");
        } else
            printf("Opcao invalida.\n");

    } while (bancoAberto && opcao != 6);
}

int main(void) {
    int opcao;

    cadastrarClientes();

    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1 - Abrir banco\n");
        printf("2 - Historico do banco\n");
        printf("3 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            bancoAberto = 1;
            printf("Banco aberto!\n");
            menuBanco();
        } else if (opcao == 2) {
            consultarHistorico();
        } else if (opcao == 3) {
            printf("Encerrando o sistema.\n");
        } else {
            printf("Opcao invalida.\n");
        }

    } while (opcao != 3);

    return 0;
}
