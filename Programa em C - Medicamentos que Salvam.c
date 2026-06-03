#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Medicamento
{
    char nome[50];
    char quantidade[30];
    char dias[100];
    char horario[20];
};

struct Medicamento meds[MAX];
int totalMedicamentos = 0;

/* Funcao para salvar no txt */

void salvarMedicamento(struct Medicamento med)
{
    FILE *arquivo;

    arquivo = fopen("medicamentos.txt", "a");

    if (arquivo == NULL)
    {
        printf("\nErro ao abrir o arquivo!\n");
        return;
    }

    fprintf(arquivo, "Nome: %s\n", med.nome);
    fprintf(arquivo, "Quantidade: %s\n", med.quantidade);
    fprintf(arquivo, "Dias: %s\n", med.dias);
    fprintf(arquivo, "Horario: %s\n", med.horario);
    fprintf(arquivo, "----------------------------------------\n");

    fclose(arquivo);
}

/* Cabecalho do sistema */

void cabecalho()
{
    printf("\n=================================================");
    printf("\n           MEDICAMENTOS QUE SALVAM");
    printf("\n=================================================");
    printf("\n      Sistema de Controle de Medicamentos");
    printf("\n=================================================\n");
}

/* Cadastro */

void cadastrarMedicamento()
{
    if(totalMedicamentos >= MAX)
    {
        printf("\nLimite de medicamentos atingido!\n");
        return;
    }

    cabecalho();

    getchar();

    printf("Nome do medicamento: ");
    fgets(meds[totalMedicamentos].nome, 50, stdin);
    meds[totalMedicamentos].nome[
        strcspn(meds[totalMedicamentos].nome, "\n")
    ] = '\0';

    printf("Quantidade (Ex: 2 comprimidos): ");
    fgets(meds[totalMedicamentos].quantidade, 30, stdin);
    meds[totalMedicamentos].quantidade[
        strcspn(meds[totalMedicamentos].quantidade, "\n")
    ] = '\0';

    printf("Dias da semana: ");
    fgets(meds[totalMedicamentos].dias, 100, stdin);
    meds[totalMedicamentos].dias[
        strcspn(meds[totalMedicamentos].dias, "\n")
    ] = '\0';

    printf("Horario (Ex: 08:00): ");
    fgets(meds[totalMedicamentos].horario, 20, stdin);
    meds[totalMedicamentos].horario[
        strcspn(meds[totalMedicamentos].horario, "\n")
    ] = '\0';

    salvarMedicamento(meds[totalMedicamentos]);

    totalMedicamentos++;

    printf("\nMedicamento cadastrado com sucesso!\n");
}

/* Listar medicamentos */

void listarMedicamentos()
{
    FILE *arquivo;
    char linha[200];

    cabecalho();

    arquivo = fopen("medicamentos.txt", "r");

    if(arquivo == NULL)
    {
        printf("\nNenhum medicamento cadastrado.\n");
        return;
    }

    printf("========================================\n");
    printf("      MEDICAMENTOS CADASTRADOS\n");
    printf("========================================\n\n");

    while(fgets(linha, sizeof(linha), arquivo) != NULL)
    {
        printf("%s", linha);
    }

    fclose(arquivo);

    printf("\nPressione ENTER para continuar...");
    getchar();
    getchar();
}

/* Buscar por horario */

void buscarPorHorario()
{
    char horarioBusca[20];
    int i;
    int encontrou = 0;

    if(totalMedicamentos == 0)
    {
        printf("\nNenhum medicamento cadastrado.\n");
        return;
    }

    cabecalho();

    printf("Horarios cadastrados:\n\n");

    for(i = 0; i < totalMedicamentos; i++)
    {
        printf("- %s\n", meds[i].horario);
    }

    getchar();

    printf("\nDigite o horario desejado: ");
    fgets(horarioBusca, 20, stdin);

    horarioBusca[strcspn(horarioBusca, "\n")] = '\0';

    printf("\n========================================\n");
    printf("RESULTADO DA BUSCA\n");
    printf("========================================\n");

    for(i = 0; i < totalMedicamentos; i++)
    {
        if(strcmp(meds[i].horario, horarioBusca) == 0)
        {
            printf("\nNome: %s\n", meds[i].nome);
            printf("Quantidade: %s\n", meds[i].quantidade);
            printf("Dias: %s\n", meds[i].dias);

            encontrou = 1;
        }
    }

    if(!encontrou)
    {
        printf("\nNenhum medicamento encontrado neste horario.\n");
    }
}

/* Programa principal */

int main()
{
    int opcao;

    system("color 0A");

    do
    {
        cabecalho();

        printf("1 - Cadastrar medicamento\n");
        printf("2 - Listar medicamentos\n");
        printf("3 - Buscar por horario\n");
        printf("4 - Sair\n");

        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                cadastrarMedicamento();
                break;

            case 2:
                listarMedicamentos();
                break;

            case 3:
                buscarPorHorario();
                break;

            case 4:
                printf("\n========================================\n");
                printf(" Obrigado por utilizar o sistema!\n");
                printf(" Medicamentos que Salvam\n");
                printf(" Cuide da sua saude.\n");
                printf("========================================\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while(opcao != 4);

    return 0;
}