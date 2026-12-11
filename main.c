
/* Programa em C para acompanhamento de testes de software por sprint
   Problema: calcular a taxa de aprovacao dos testes ao final de cada
   sprint e verificar se a meta de 90% foi atingida (empresa APsolutions).
   Autores: grupo de Bases de Programacao - UVA, 2026. */

#include <stdio.h>
#include <math.h>

#define META 90.0
#define ATENCAO 70.0
#define MAX_SPRINTS 10

/* Le um inteiro entre minimo e maximo, repetindo ate valer. */
int lerInteiroValido(char mensagem[], int minimo, int maximo)
{
    int valor;
    int leu;
    int caractere;

    do {
        printf("%s", mensagem);
        leu = scanf("%d", &valor);

        if (leu != 1) {
            printf("Erro: digite um numero inteiro.\n");

            while ((caractere = getchar()) != '\n' &&
                   caractere != EOF);

            valor = minimo - 1;

        } else if (valor < minimo || valor > maximo) {
            printf("Erro: digite um valor entre %d e %d.\n",
                   minimo, maximo);
        }

    } while (leu != 1 || valor < minimo || valor > maximo);

    return valor;
}

/* Calcula a taxa de aprovacao de uma sprint. */
float calcularTaxa(int executados, int falhas)
{
    return (float)(executados - falhas) / executados * 100;
}

/* Classifica a taxa de aprovacao. */
char classificarTaxa(float taxa)
{
    if (taxa >= META) {
        return 'A';
    } else if (taxa >= ATENCAO) {
        return 'B';
    } else {
        return 'C';
    }
}

/* Exibe a mensagem correspondente a classificacao. */
void exibirClassificacao(char status)
{
    switch (status) {
        case 'A':
            printf("Parabens! Voce atingiu a meta.\n");
            break;

        case 'B':
            printf("Quase la! Voce esta abaixo da meta, mas acima de 70%%.\n");
            break;

        case 'C':
            printf("Meta nao atingida.\n");
            break;

        default:
            printf("Erro: classificacao invalida.\n");
            break;
    }
}

/* Calcula a media das taxas guardadas no vetor. */
double calcularMedia(double taxas[], int n)
{
    double soma = 0.0;
    int i;

    for (i = 0; i < n; i++) {
        soma += taxas[i];
    }

    return soma / n;
}

/* Calcula o desvio-padrao das taxas. */
double calcularDesvioPadrao(double taxas[], int n, double media)
{
    double soma = 0.0;
    int i;

    for (i = 0; i < n; i++) {
        soma += (taxas[i] - media) * (taxas[i] - media);
    }

    return sqrt(soma / n);
}

/* Registra as sprints e armazena os dados nos vetores. */
int registrarSprints(double taxas[], int executados[], int falhas[])
{
    int n;
    int i;
    int exec;
    int fal;
    float taxa;
    char status;

    n = lerInteiroValido(
        "Quantas sprints deseja registrar (1 a 10)? ",
        1, MAX_SPRINTS
    );

    for (i = 0; i < n; i++) {

        printf("\nSprint %d\n", i + 1);

        exec = lerInteiroValido(
            "Testes executados: ", 1, 10000
        );

        do {
            fal = lerInteiroValido(
                "Testes com falha: ", 0, 10000
            );

            if (fal > exec) {
                printf("Erro: as falhas devem estar entre 0 e %d.\n",
                       exec);
            }

        } while (fal > exec);

        taxa = calcularTaxa(exec, fal);
        status = classificarTaxa(taxa);

        taxas[i] = taxa;
        executados[i] = exec;
        falhas[i] = fal;

        printf("Taxa de aprovacao: %.1f%% - ", taxa);
        exibirClassificacao(status);
    }

    return n;
}

/* Exibe as taxas guardadas no vetor. */
void exibirTaxas(double taxas[], int n)
{
    int i;

    if (n == 0) {
        printf("Nenhuma sprint registrada. Escolha a opcao 1 no menu.\n");
        return;
    }

    printf("\n===== TAXAS REGISTRADAS =====\n");

    for (i = 0; i < n; i++) {
        printf("Sprint %d: %.1f%%\n", i + 1, taxas[i]);
    }
}

/* Exibe o resumo estatistico geral. */
void exibirResumo(double taxas[], int executados[],
                  int falhas[], int n)
{
    int i;
    int totalExec = 0;
    int totalFalhas = 0;
    int naMeta = 0;

    double maior;
    double menor;
    double media;
    double desvio;

    if (n == 0) {
        printf("Nenhuma sprint registrada. Escolha a opcao 1 no menu.\n");
        return;
    }

    maior = taxas[0];
    menor = taxas[0];

    for (i = 0; i < n; i++) {

        totalExec += executados[i];
        totalFalhas += falhas[i];

        if (taxas[i] > maior) {
            maior = taxas[i];
        }

        if (taxas[i] < menor) {
            menor = taxas[i];
        }

        if (taxas[i] >= META) {
            naMeta++;
        }
    }

    media = calcularMedia(taxas, n);
    desvio = calcularDesvioPadrao(taxas, n, media);

    printf("\n========== RESUMO GERAL ==========\n");

    printf("Quantidade total de testes executados: %d\n", totalExec);
    printf("Quantidade total de testes com falha: %d\n", totalFalhas);
    printf("Taxa media de aprovacao: %.1f%%\n", media);
    printf("Maior taxa de aprovacao: %.1f%%\n", maior);
    printf("Menor taxa de aprovacao: %.1f%%\n", menor);
    printf("Desvio padrao das taxas de aprovacao: %.1f\n", desvio);
    printf("Quantidade de sprints que atingiram a meta: %d de %d\n",
           naMeta, n);
}

/* Funcao principal do programa. */
int main(void)
{
    double taxas[MAX_SPRINTS];
    int executados[MAX_SPRINTS];
    int falhas[MAX_SPRINTS];

    int n = 0;
    int opcao;
    int caractere;

    printf("Programa em C para acompanhamento de testes por sprint\n");
    printf("Meta de aprovacao: %.0f%%\n", META);

    do {

        printf("\n========================================\n");
        printf("              APSOLUTIONS               \n");
        printf("    CONTROLE DE TESTES POR SPRINT       \n");
        printf("========================================\n");
        printf("              MENU PRINCIPAL            \n");
        printf("----------------------------------------\n");
        printf(" [1] Registrar sprints\n");
        printf(" [2] Exibir taxas registradas\n");
        printf(" [3] Exibir resumo geral\n");
        printf(" [0] Encerrar programa\n");
        printf("----------------------------------------\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {

            printf("\nErro: digite um numero inteiro.\n");

            while ((caractere = getchar()) != '\n' &&
                   caractere != EOF);

            opcao = -1;

        } else if (opcao < 0 || opcao > 3) {

            printf("\nErro: escolha uma opcao de 0 a 3.\n");
            opcao = -1;
        }


switch (opcao) {

    case 1:
        n = registrarSprints(taxas, executados, falhas);
        break;

    case 2:
        exibirTaxas(taxas, n);
        break;

    case 3:
        exibirResumo(taxas, executados, falhas, n);
        break;

    case 0:
        printf("Encerrando o programa...\n");
        break;

    default:
        printf("Opcao invalida! Tente novamente.\n");
        break;
}

} while (opcao != 0);

return 0;
}
