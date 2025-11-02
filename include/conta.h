#ifndef CONTA_H
#define CONTA_H

typedef struct {
    int numero;
    int idCliente; // chave estrangeira para Cliente.id
    float saldo;
} Conta;

void criarConta(int idCliente);
float consultarSaldo(int idCliente);
void depositar(int idCliente, float valor);
void sacar(int idCliente, float valor);

#endif