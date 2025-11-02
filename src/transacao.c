#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/transacao.h"

#define ARQ_TRANS "../data/transacoes.dat"

// =============================
// Função auxiliar para data/hora
// =============================
void obterDataHora(char *buffer, int tamanho) {
    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);
    strftime(buffer, tamanho, "%d/%m/%Y %H:%M", info);
}

// =============================
// Registrar uma transação
// =============================
void registrarTransacao(int idCliente, const char *tipo, float valor, int contaDestino) {
    FILE *fp = fopen(ARQ_TRANS, "ab");
    if (!fp) {
        printf("Erro ao abrir arquivo de transações.\n");
        return;
    }

    Transacao t;
    t.idCliente = idCliente;
    strcpy(t.tipo, tipo);
    t.valor = valor;
    t.contaDestino = contaDestino;
    obterDataHora(t.dataHora, sizeof(t.dataHora));

    fwrite(&t, sizeof(Transacao), 1, fp);
    fclose(fp);
}

// =============================
// Exibir extrato de um cliente
// =============================
void exibirExtrato(int idCliente) {
    FILE *fp = fopen(ARQ_TRANS, "rb");
    if (!fp) {
        printf("Nenhuma transação registrada ainda.\n");
        return;
    }

    Transacao t;
    int encontrou = 0;

    printf("\n===== EXTRATO DE TRANSAÇÕES =====\n");
    while (fread(&t, sizeof(Transacao), 1, fp)) {
        if (t.idCliente == idCliente) {
            printf("[%s] %-15s R$%.2f", t.dataHora, t.tipo, t.valor);
            if (strcmp(t.tipo, "Transferência") == 0)
                printf(" → Conta %d", t.contaDestino);
            printf("\n");
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("Nenhuma transação encontrada.\n");

    fclose(fp);
    printf("=================================\n");
}