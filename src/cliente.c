#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/cliente.h"

#define ARQ_CLIENTES "../data/clientes.dat"

// =============================
// Funções de utilidade interna
// =============================

// Conta quantos clientes existem (para gerar ID)
int gerarNovoId() {
    FILE *fp = fopen(ARQ_CLIENTES, "rb");
    if (!fp) return 1;

    Cliente c;
    int count = 0;
    while (fread(&c, sizeof(Cliente), 1, fp))
        count++;
    
    fclose(fp);
    return count + 1;
}

// Verifica se o CPF já está cadastrado
int cpfExiste(const char *cpf) {
    FILE *fp = fopen(ARQ_CLIENTES, "rb");
    if (!fp) return 0;

    Cliente c;
    while (fread(&c, sizeof(Cliente), 1, fp)) {
        if (strcmp(c.cpf, cpf) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// =============================
// Cadastro de novo cliente
// =============================
void cadastrarCliente() {
    Cliente novo;

    printf("\n=== CADASTRO DE CLIENTE ===\n");
    printf("Nome: ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    do {
        printf("CPF (somente números): ");
        fgets(novo.cpf, sizeof(novo.cpf), stdin);
        novo.cpf[strcspn(novo.cpf, "\n")] = '\0';

        if (cpfExiste(novo.cpf))
            printf("⚠️ CPF já cadastrado! Tente novamente.\n");

    } while (cpfExiste(novo.cpf));

    printf("Senha: ");
    fgets(novo.senha, sizeof(novo.senha), stdin);
    novo.senha[strcspn(novo.senha, "\n")] = '\0';

    novo.id = gerarNovoId();

    FILE *fp = fopen(ARQ_CLIENTES, "ab");
    if (!fp) {
        printf("Erro ao abrir arquivo de clientes.\n");
        return;
    }

    fwrite(&novo, sizeof(Cliente), 1, fp);
    fclose(fp);

    printf("\n✅ Cliente cadastrado com sucesso! ID: %d\n", novo.id);
}

// =============================
// Login de cliente
// =============================
int loginCliente(Cliente *logado) {
    char cpf[15], senha[20];
    printf("\n=== LOGIN DE CLIENTE ===\n");
    printf("CPF: ");
    fgets(cpf, sizeof(cpf), stdin);
    cpf[strcspn(cpf, "\n")] = '\0';

    printf("Senha: ");
    fgets(senha, sizeof(senha), stdin);
    senha[strcspn(senha, "\n")] = '\0';

    FILE *fp = fopen(ARQ_CLIENTES, "rb");
    if (!fp) {
        printf("Erro ao abrir arquivo.\n");
        return 0;
    }

    Cliente c;
    while (fread(&c, sizeof(Cliente), 1, fp)) {
        if (strcmp(c.cpf, cpf) == 0 && strcmp(c.senha, senha) == 0) {
            *logado = c;
            fclose(fp);
            printf("\n✅ Login realizado com sucesso! Bem-vindo, %s.\n", c.nome);
            return 1;
        }

    }

    fclose(fp);
    printf("\n❌ CPF ou senha incorretos.\n");
    return 0;
}

// =============================
// Listagem (modo admin)
// =============================
void listarClientes() {
    FILE *fp = fopen(ARQ_CLIENTES, "rb");
    if (!fp) {
        printf("\nNenhum cliente cadastrado.\n");
        return;
    }

    Cliente c;
    printf("\n=== LISTA DE CLIENTES ===\n");
    while (fread(&c, sizeof(Cliente), 1, fp)) {
        printf("ID: %d | Nome: %-20s | CPF: %s\n", c.id, c.nome, c.cpf);
    }

    fclose(fp);
}