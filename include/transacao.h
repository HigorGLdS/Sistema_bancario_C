#ifndef TRANSACOES_H
#define TRANSACOES_H

#include <time.h>

typedef struct {
    int idCliente;        // Cliente dono da transação
    char tipo[20];        // "Depósito", "Saque", "Transferência"
    float valor;          // Valor da operação
    char dataHora[20];    // Data/hora formatada
    int contaDestino;     // Em caso de transferência
} Transacao;

void registrarTransacao(int idCliente, const char *tipo, float valor, int contaDestino);
void exibirExtrato(int idCliente);
void transferir(int idOrigem, int idDestino, float valor);

#endif
