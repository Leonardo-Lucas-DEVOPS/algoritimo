#include <stdio.h>
#include <locale.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>

// Definindo cores ANSI
#define VERMELHO "\x1b[31m"
#define VERDE "\x1b[32m"
#define AMARELO "\x1b[33m"
#define AZUL "\x1b[34m"
#define ROXO "\x1b[35m"
#define CIANO "\x1b[36m"
#define BRANCO "\x1b[37m"
#define AZUL_CLARO "\x1b[94m"
#define VERDE_CLARO "\x1b[92m"
#define LARANJA "\x1b[38;5;208m"
#define RESET "\x1b[0m"

#define listaFilme 10
//model dos filmes 
typedef struct
{
    const char *nome;
    int ingressosVendidos;
} Filme;
// cores do grafico 
const char *cores[listaFilme] = {
    VERMELHO, VERDE, AMARELO, AZUL, ROXO, CIANO,
    BRANCO, AZUL_CLARO, VERDE_CLARO, LARANJA
};
//função para a ordenação dos filmes (ASC)
int compararFilmes(const void *a, const void *b)
{
    Filme *filmeA = (Filme *)a;
    Filme *filmeB = (Filme *)b;
    return (filmeB->ingressosVendidos - filmeA->ingressosVendidos);
}

void registrarVendas(Filme filmes[])
{
    printf("============================================\n\n");
    printf("Registro de vendas de ingressos\n\n");
    printf("============================================\n");
    printf("Informe a quantidade de ingressos vendidos.\n");
    for (int i = 0; i < listaFilme; i++)
    {
        printf("%d - %s: ", i + 1, filmes[i].nome);
        scanf("%d", &filmes[i].ingressosVendidos);
    }

    printf(VERDE "\nIngressos registrados com sucesso!\n" RESET);
    Sleep(2000);
}

void registrarVendasPorID(Filme filmes[])
{
    int id, vendas;
    printf("\n============================================\n");
    printf("Registro de vendas por Filme\n");
    printf("============================================\n\n");

    for (int i = 0; i < listaFilme; i++)
    {
        printf("%d - %s\n", i + 1, filmes[i].nome);
    }

    printf("\nSelecione o ID do filme (1 a %d) ou 0 para voltar: ", listaFilme);
    scanf("%d", &id);

    if (id > 0 && id <= listaFilme)
    {
        printf("Quantos ingressos foram vendidos para %s? ", filmes[id - 1].nome);
        scanf("%d", &vendas);

        filmes[id - 1].ingressosVendidos += vendas;
        printf(VERDE "Vendas registradas com sucesso!\n" RESET);
        Sleep(2000);
    }
    else if (id == 0)
    {
        printf("Retornando ao menu principal.\n");
    }
    else
    {
        printf(VERMELHO "ID inválido, tente novamente.\n" RESET);
    }
}

void relatorio(Filme filmes[])
{
    Filme filmesCopia[listaFilme];
    memcpy(filmesCopia, filmes, sizeof(Filme) * listaFilme);

    qsort(filmesCopia, listaFilme, sizeof(Filme), compararFilmes);

    int maxVendas = filmesCopia[0].ingressosVendidos;
    int escolha;

    if (maxVendas == 0)
    {
        printf("\nNenhum ingresso foi vendido ainda.\n");
        Sleep(2000);
        return;
    }

    printf("\n============================================\n\n");
    printf("Relatorio de Vendas (ordenado)\n\n");
    printf("============================================\n\n");

    // Exibindo a legenda colorida
    printf("Legenda:\n");
    for (int i = 0; i < listaFilme; i++)
    {
        // Apenas o '#' fica colorido, o resto é resetado
        printf("%s#%s %s\n", cores[i], RESET, filmes[i].nome);
    }

    printf("\n--- Grafico de Vendas ---\n\n");

    for (int i = 0; i < listaFilme; i++)
    {
        int corIndex = 0;
        for (int j = 0; j < listaFilme; j++)
        {
            if (strcmp(filmesCopia[i].nome, filmes[j].nome) == 0)
            {
                corIndex = j;
                break;
            }
        }
        
        // Removido o nome do filme do gráfico para deixá-lo mais limpo
        printf(" | ");
        int larguraBarra = (int)((double)filmesCopia[i].ingressosVendidos / maxVendas * 50);

        printf("%s", cores[corIndex]); // Aplica a cor para o gráfico
        for (int j = 0; j < larguraBarra; j++)
        {
            printf("#");
        }
        printf("%s %d\n", RESET, filmesCopia[i].ingressosVendidos);
    }

    while (1)
    {
        printf("\nAperte 0 para voltar para o menu anterior: ");
        scanf("%d", &escolha);
        if (escolha == 0)
        {
            break;
        }
        else
        {
            printf(VERMELHO "Opção inválida, tente novamente" RESET);
        }
    }
}

int main()
{
    SetConsoleOutputCP(65001); // UTF-8

    Filme filmes[listaFilme] = {
        {"Um Lugar Silencioso", 0},
        {"A Hora do Mal", 0},
        {"Tumulo dos Vagalumes", 0},
        {"Seven - Os Sete Crimes Capitais", 0},
        {"A Vida é Bela", 0},
        {"A Chave de Sarah", 0},
        {"Alice no País das Maravilhas", 0},
        {"A Garota que Roubava Livros", 0},
        {"A Origem dos Guardiões", 0},
        {"Cidade de Deus", 0}
    };

    int opcao;

    do
    {
        system("cls");
        printf("=======================================\n\n");
        printf("Menu Film.com\n\n");
        printf("=======================================\n\n");
        printf("1 - Resgistrar vendas (todos os filmes)\n");
        printf("2 - Resgistrar vendas por filmes (por ID)\n");
        printf("3 - Mostrar relatório de vendas\n");
        printf("0 - Sair\n");
        printf("\n");
        printf("Selecione o numero da Opção: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            system("cls");
            registrarVendas(filmes);
            break;
        case 2:
            system("cls");
            registrarVendasPorID(filmes);
            break;
        case 3:
            system("cls");
            relatorio(filmes);
            break;
        case 0:
            system("cls");
            printf(VERMELHO "\nSaindo do programa...\n" RESET);
            Sleep(2000);
            return 0;
        default:
            printf(VERMELHO "Opção inválida, tente novamente." RESET);
            Sleep(2000);
            break;
        }

    } while (opcao != 0);
    return 0;
}