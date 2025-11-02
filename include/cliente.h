#ifndef CLIENTE_H
#define CLIENTE_H

typedef struct {
    int id;
    char nome[100];
    char cpf[15];
    char senha[20];
} Cliente;

void cadastrarCliente();
int cpfExiste(const char *cpf);
int loginCliente(Cliente *clienteLogado);
void listarClientes();

#endif
