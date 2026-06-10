#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "contas.dat"

typedef struct
{
    int conta;
    char nome[50];
    float saldo;
} Cliente;

void cadastrarCliente()
{
    FILE *fp = fopen(ARQUIVO, "r+b");

    if (fp == NULL)
    {
        fp = fopen(ARQUIVO, "w+b");
        if (fp == NULL)
        {
            printf("Erro ao abrir arquivo!\n");
            return;
        }
    }

    Cliente c;
    int pos;

    printf("Posicao para cadastrar: ");
    scanf("%d", &pos);

    printf("Numero da conta: ");
    scanf("%d", &c.conta);

    printf("Nome: ");
    getchar();
    fgets(c.nome, sizeof(c.nome), stdin);
    c.nome[strcspn(c.nome, "\n")] = '\0';

    printf("Saldo: ");
    scanf("%f", &c.saldo);

    fseek(fp, pos * sizeof(Cliente), SEEK_SET);
    fwrite(&c, sizeof(Cliente), 1, fp);

    fclose(fp);
    printf("Cliente cadastrado com sucesso!\n");
}

void consultarCliente()
{
    FILE *fp = fopen(ARQUIVO, "rb");

    if (fp == NULL)
    {
        printf("Arquivo inexistente!\n");
        return;
    }

    int conta;
    Cliente c;
    int encontrado = 0;

    printf("Digite o numero da conta: ");
    scanf("%d", &conta);

    while (fread(&c, sizeof(Cliente), 1, fp))
    {
        if (c.conta == conta)
        {
            printf("\nConta: %d\n", c.conta);
            printf("Nome : %s\n", c.nome);
            printf("Saldo: %.2f\n", c.saldo);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("Cliente nao encontrado.\n");

    fclose(fp);
}

void atualizarSaldo()
{
    FILE *fp = fopen(ARQUIVO, "r+b");

    if (fp == NULL)
    {
        printf("Arquivo inexistente!\n");
        return;
    }

    int conta;
    Cliente c;
    float novoSaldo;
    int encontrado = 0;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    while (fread(&c, sizeof(Cliente), 1, fp))
    {
        if (c.conta == conta)
        {
            printf("Saldo atual: %.2f\n", c.saldo);

            printf("Novo saldo: ");
            scanf("%f", &novoSaldo);

            c.saldo = novoSaldo;

            fseek(fp, -sizeof(Cliente), SEEK_CUR);
            fwrite(&c, sizeof(Cliente), 1, fp);

            encontrado = 1;
            printf("Saldo atualizado com sucesso!\n");
            break;
        }
    }

    if (!encontrado)
        printf("Conta nao encontrada.\n");

    fclose(fp);
}

// Encerrar conta (remover cliente)
void removerCliente()
{
    FILE *fp = fopen(ARQUIVO, "rb");

    if (fp == NULL)
    {
        printf("Arquivo inexistente!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");

    Cliente c;
    int conta;
    int encontrado = 0;

    printf("Numero da conta a remover: ");
    scanf("%d", &conta);

    while (fread(&c, sizeof(Cliente), 1, fp))
    {
        if (c.conta != conta)
        {
            fwrite(&c, sizeof(Cliente), 1, temp);
        }
        else
        {
            encontrado = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove(ARQUIVO);
    rename("temp.dat", ARQUIVO);

    if (encontrado)
        printf("Conta removida com sucesso!\n");
    else
        printf("Conta nao encontrada.\n");
}

// Listar clientes
void listarClientes(FILE *fp)
{
    Cliente c;

    printf("\n===== LISTA DE CLIENTES =====\n");

    while (fread(&c, sizeof(Cliente), 1, fp))
    {
        printf("Conta: %d\n", c.conta);
        printf("Nome : %s\n", c.nome);
        printf("Saldo: %.2f\n", c.saldo);
        printf("---------------------------\n");
    }
}

void restaurarLeitura(FILE *fp)
{
    rewind(fp);
    printf("Leitura reposicionada no inicio do arquivo.\n");
}

int main()
{
    int opcao;

    FILE *arquivoLista = NULL;

    do
    {
        printf("\n===== MENU =====\n");
        printf("1. Cadastrar novo cliente\n");
        printf("2. Consultar cliente\n");
        printf("3. Atualizar saldo\n");
        printf("4. Encerrar conta\n");
        printf("5. Listar todos os clientes\n");
        printf("6. Restaurar leitura com rewind()\n");
        printf("7. Encerrar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            cadastrarCliente();
            break;

        case 2:
            consultarCliente();
            break;

        case 3:
            atualizarSaldo();
            break;

        case 4:
            removerCliente();
            break;

        case 5:
            if (arquivoLista == NULL)
            {
                arquivoLista = fopen(ARQUIVO, "rb");
                if (arquivoLista == NULL)
                {
                    printf("Arquivo vazio ou inexistente.\n");
                    break;
                }
            }

            listarClientes(arquivoLista);
            break;

        case 6:
            if (arquivoLista != NULL)
                restaurarLeitura(arquivoLista);
            else
                printf("Primeiro realize uma listagem.\n");
            break;

        case 7:
            printf("Encerrando sistema...\n");
            break;

        default:
            printf("Opcao invalida!\n");
        }

    } while (opcao != 7);

    if (arquivoLista != NULL)
        fclose(arquivoLista);

    return 0;
}