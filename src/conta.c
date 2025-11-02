#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/conta.h"
#include "../include/transacao.h"

#define ARQ_CONTAS "../data/contas.dat"

// =============================
// Funções internas
// =============================

// Gera número de conta incremental
int gerarNumeroConta() {
    FILE *fp = fopen(ARQ_CONTAS, "rb");
    if (!fp) return 1001;

    Conta c;
    int count = 1000;
    while (fread(&c, sizeof(Conta), 1, fp))
        count++;
    
    fclose(fp);
    return count +1;
}

// Verifica se o cliente já tem conta
int contaExiste(int idCliente) {
    FILE *fp = fopen(ARQ_CONTAS, "rb");
    if (!fp) return 0;

    Conta c;
    while (fread(&c,sizeof(Conta), 1, fp)) {
        if (c.idCliente == idCliente) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// =============================
// Cria conta nova
// =============================
void criarConta(int idCliente) {
    if (contaExiste(idCliente)) {
        printf("⚠️ Este cliente já possui uma conta!\n");
        return;
    } 

    Conta nova;
    nova.numero = gerarNumeroConta();
    nova.idCliente = idCliente;
    nova.saldo = 0.0;

    FILE *fp = fopen(ARQ_CONTAS, "ab");
    if (!fp) {
        printf("Erro ao abrir arquivo de contas.\n");
        return;
    }
    fwrite(&nova, sizeof(Conta), 1, fp);
    fclose(fp);

    printf("\n✅ Conta criada com sucesso! Número da conta: %d\n", nova.numero);
}

// =============================
// Consulta saldo
// =============================
float consultarSaldo(int idCliente) {
    FILE *fp = fopen(ARQ_CONTAS, "rb");
    if (!fp) return 0;

    Conta c;
    while (fread(&c, sizeof(Conta), 1, fp)) {
        if (c.idCliente == idCliente) {
            fclose(fp);
            return c.saldo;
        }
    }

    fclose(fp);
    return -1;
}

// =============================
// Depósito
// =============================
void depositar(int idCliente, float valor) {
    FILE *fp = fopen(ARQ_CONTAS, "r+b");
    if (!fp) {
        printf("Erro ao abrir arquivo de contas.\n");
        return;
    }

    registrarTransacao(idCliente, "Depósito", valor, 0);
    Conta c;
    while (fread(&c, sizeof(Conta), 1, fp)) {
        if (c.idCliente == idCliente) {
            c.saldo += valor;
            fseek(fp, -(long)sizeof(Conta), SEEK_CUR);
            fwrite(&c, sizeof(Conta), 1, fp);
            fclose(fp);
            printf("\n✅ Depósito de R$%.2f realizado com sucesso!\n", valor);
            return;
        }
    }

    fclose(fp);
    printf("⚠️  Conta não encontrada.\n");
}

// =============================
// Saque
// =============================
void sacar(int idCliente, float valor) {
    FILE *fp = fopen(ARQ_CONTAS, "r+b");
    if (!fp) {
        printf("Erro ao abrir arquivo de contas.\n");
        return;
    }

    Conta c;
    while (fread(&c, sizeof(Conta), 1, fp)) {
        if (c.idCliente == idCliente) {
            if (c.saldo < valor) {
                printf("❌ Saldo insuficiente!\n");
                fclose(fp);
                return;
            }

            registrarTransacao(idCliente, "Saque", valor, 0);
            c.saldo -= valor;
            fseek(fp, -(long)sizeof(Conta), SEEK_CUR);
            fwrite(&c, sizeof(Conta), 1, fp);
            fclose(fp);
            printf("\n✅ Saque de R$%.2f realizado com sucesso!\n", valor);
            return;
        }
    }

    fclose(fp);
    printf("⚠️  Conta não encontrada.\n");
}

// =============================
// Transferência entre contas
// =============================
void transferir(int idClienteOrigem, int numeroContaDestino, float valor) {
    FILE *fp = fopen(ARQ_CONTAS, "r+b");
    if (!fp) {
        printf("Erro ao abrir arquivo de contas.\n");
        return;
    }

    Conta origem, destino;
    int achouOrigem = 0, achouDestino = 0;
    long posOrigem = 0, posDestino = 0;

    // Procurar contas
    while (fread(&origem, sizeof(Conta), 1, fp)) {
        if (origem.idCliente == idClienteOrigem) {
            achouOrigem = 1;
            posOrigem = ftell(fp) - sizeof(Conta);
        }
        if (origem.numero == numeroContaDestino) {
            destino = origem;
            achouDestino = 1;
            posDestino = ftell(fp) - sizeof(Conta);
        }
    }

    if (!achouOrigem || !achouDestino) {
        printf("⚠️  Conta origem ou destino não encontrada.\n");
        fclose(fp);
        return;
    }

    // Validar saldo
    if (origem.saldo < valor) {
        printf("❌ Saldo insuficiente para transferência.\n");
        fclose(fp);
        return;
    }

    // Atualizar saldos
    origem.saldo -= valor;
    destino.saldo += valor;

    // Escrever atualizações
    fseek(fp, posOrigem, SEEK_SET);
    fwrite(&origem, sizeof(Conta), 1, fp);
    fseek(fp, posDestino, SEEK_SET);
    fwrite(&destino, sizeof(Conta), 1, fp);

    fclose(fp);

    // Registrar transação
    registrarTransacao(idClienteOrigem, "Transferência", valor, numeroContaDestino);

    printf("\n✅ Transferência de R$%.2f realizada com sucesso!\n", valor);
}