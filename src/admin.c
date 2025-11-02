#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/conta.h"
#include "../include/cliente.h"
#include "../include/transacao.h"

#define ARQ_CONTAS "../data/contas.dat"
#define ARQ_CLIENTES "../data/clientes.dat"
#define ARQ_TRANS "../data/transacoes.dat"

// =============================
// Listar todas as contas do banco
// =============================
void listarContas() {
    FILE *fp = fopen(ARQ_CONTAS, "rb");
    if (!fp) {
        printf("Nenhuma conta encontrada.\n");
        return;
    }

    Conta c;
    printf("\n===== LISTA DE CONTAS =====\n");
    while (fread(&c, sizeof(Conta), 1, fp)) {
        printf("Conta Nº: %d | ID Cliente: %d | Saldo: R$%.2f\n", c.numero, c.idCliente, c.saldo);
    }
    printf("===========================\n");

    fclose(fp);
}

// =============================
// Calcular saldo total do banco
// =============================
void saldoTotalBanco() {
    FILE *fp = fopen(ARQ_CONTAS, "rb");
    if (!fp) {
        printf("Nenhuma conta encontrada.\n");
        return;
    }

    float total = 0;
    Conta c;

    while (fread(&c, sizeof(Conta), 1, fp))
        total += c.saldo;

    fclose(fp);
    printf("\n🏦 Total em caixa (soma de todas as contas): R$%.2f\n", total);
}

// =============================
// Exibir extrato geral de todos os clientes
// =============================
void extratoGeral() {
    FILE *fp = fopen(ARQ_TRANS, "rb");
    if (!fp) {
        printf("Nenhuma transação registrada.\n");
        return;
    }

    Transacao t;
    printf("\n===== EXTRATO GERAL DE TRANSAÇÕES =====\n");
    while (fread(&t, sizeof(Transacao), 1, fp)) {
        printf("Cliente %d | %-15s | R$%.2f | %s", t.idCliente, t.tipo, t.valor, t.dataHora);
        if (strcmp(t.tipo, "Transferência") == 0)
            printf(" → Conta %d", t.contaDestino);
        printf("\n");
    }

    fclose(fp);
    printf("=======================================\n");
}