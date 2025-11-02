#include <stdio.h>
#include <stdlib.h>
#include "../include/cliente.h"
#include "../include/conta.h"
#include "../include/transacao.h"
#include "../include/admin.h"
#include "../include/utils.h"

void menuCliente(Cliente cliente) {
    int opcao;
    float valor;

    do {
        limparTela();
        printf("===== MENU DO CLIENTE =====\n");
        printf("Cliente: %s (ID: %d)\n", cliente.nome, cliente.id);
        printf("----------------------------\n");
        printf("1 - Criar conta\n");
        printf("2 - Consultar saldo\n");
        printf("3 - Depositar\n");
        printf("4 - Sacar\n");
        printf("5 - Transferir\n");
        printf("6 - Extrato de transações\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                criarConta(cliente.id);
                pausar();
                break;
            case 2: {
                float saldo = consultarSaldo(cliente.id);
                if (saldo >= 0)
                    printf("\n💰 Saldo atual: R$%.2f\n", saldo);
                else
                    printf("\n⚠️  Conta não encontrada.\n");
                pausar();
                break;
            }
            case 3:
                printf("Valor do depósito: R$");
                scanf("%f", &valor);
                getchar();
                depositar(cliente.id, valor);
                pausar();
                break;
            case 4:
                printf("Valor do saque: R$");
                scanf("%f", &valor);
                getchar();
                sacar(cliente.id, valor);
                pausar();
                break;
            case 5:
                printf("Número da conta destino: ");
                int contaDest;
                scanf("%d", &contaDest);
                printf("Valor da transferência: R$");
                scanf("%f", &valor);
                getchar();
                transferir(cliente.id, contaDest, valor);
                pausar();
                break;
            case 6:
                exibirExtrato(cliente.id);
                pausar();
                break;
            case 0:
                printf("\nSaindo da conta...\n");
                break;
            default:
                printf("\nOpção inválida!\n");
                pausar();
        }

    } while (opcao != 0);
}

// =============================
// Menu Administrativo
// =============================
void menuAdmin() {
    int opcao;
    do {
        limparTela();
        printf("===== MENU ADMINISTRATIVO =====\n");
        printf("1 - Listar contas\n");
        printf("2 - Ver saldo total do banco\n");
        printf("3 - Extrato geral de transações\n");
        printf("0 - Voltar\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                listarContas();
                pausar();
                break;
            case 2:
                saldoTotalBanco();
                pausar();
                break;
            case 3:
                extratoGeral();
                pausar();
                break;
            case 0:
                break;
            default:
                printf("Opção inválida!\n");
                pausar();
        }
    } while (opcao != 0);
}

int main() {
    int opcao;
    Cliente clienteLogado;

    do {
        limparTela();
        printf("====== SISTEMA BANCARIO ======\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Fazer login\n");
        printf("3 - Listar clientes (admin)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                cadastrarCliente();
                pausar();
                break;
            case 2:
                if (loginCliente(&clienteLogado)) {
                    menuCliente(clienteLogado);
                } else {
                    pausar();
                }
                break;
            case 3:
                listarClientes();
                menuAdmin();
                pausar();
                break;
            case 0:
                printf("\nEncerrando o sistema...\n");
                break;
            default:
                printf("Opção inválida!\n");
                pausar();
        }

    } while (opcao != 0);

    return 0;
}