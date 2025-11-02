🏦 Sistema Bancário em C

Um sistema bancário completo desenvolvido em linguagem C, com persistência em arquivos binários, múltiplos módulos, operações financeiras reais e relatórios administrativos.

Este projeto foi criado para consolidar o domínio de programação estruturada em C, manipulação de arquivos, modularização, estruturas de dados e boas práticas de engenharia de software.

🚀 Funcionalidades Principais
👤 Módulo de Clientes

Cadastro de clientes (nome, CPF, senha)

Login seguro com validação de credenciais

Cada cliente possui uma conta bancária exclusiva

💳 Módulo de Contas

Criação automática de número de conta

Consulta de saldo

Depósito e saque com persistência

Transferência entre contas

Registro automático de todas as operações

📄 Módulo de Transações

Registro completo de cada operação (transacoes.dat)

Armazenamento de data e hora (time.h)

Extrato individual por cliente

Extrato geral para administrador

🧾 Módulo Administrativo

Listagem de todas as contas do banco

Cálculo do saldo total armazenado

Visualização de todas as transações do sistema

🧱 Estrutura do Projeto
SistemaBancario/
├── include/
│   ├── admin.h
│   ├── cliente.h
│   ├── conta.h
│   ├── transacao.h
│   └── util.h
├── src/
│   ├── admin.c
│   ├── cliente.c
│   ├── conta.c
│   ├── transacao.c
│   ├── util.c
│   └── main.c
├── data/
│   ├── clientes.dat
│   ├── contas.dat
│   └── transacoes.dat
└── README.md

⚙️ Compilação e Execução
🔹 Usando gcc manualmente
gcc src/*.c -o sistema_bancario
./sistema_bancario

🔹 Usando Makefile (opcional)

Crie um arquivo chamado Makefile:

all:
	gcc src/*.c -o sistema_bancario
run:
	./sistema_bancario
clean:
	rm -f sistema_bancario


Então execute:

make
make run

💾 Persistência de Dados

Todos os dados são salvos automaticamente na pasta /data:

Arquivo	Conteúdo
clientes.dat	Dados dos clientes
contas.dat	Saldos e informações de contas
transacoes.dat	Histórico completo de operações

🔐 O sistema garante consistência entre clientes, contas e transações.

🧠 Conceitos Aplicados

Structs e Modularização
Separação lógica por arquivos .h e .c.

Manipulação de Arquivos Binários
Persistência com fwrite / fread.

Validação e Controle de Fluxo
Regras para saldo, login e operações.

Data e Hora em Tempo Real
Registro de transações com time.h.

Boas Práticas em C
Código limpo, modular e extensível.

🧩 Próximos Passos (Versões Futuras)

🔒 Criptografar senhas dos clientes

🌐 Implementar interface gráfica em C/GTK ou integração com Qt

🧾 Exportar extratos em formato .txt ou .csv

📡 Comunicação cliente-servidor para múltiplos usuários simultâneos

👨‍💻 Autor

Higor Gabriel
📘 Estudante de Ciência da Computação
💻 Focado em C, C++, Python e desenvolvimento de sistemas complexos