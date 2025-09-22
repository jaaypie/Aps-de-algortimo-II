/* 
Pedro Henrique Ferreira Motta Tavares - Matricula 2024101016
Maria Isabel Silva Dias - Matricula 2017101093
Julia Soares Ferraz - Matricula 2024100857
Joao Pedro Macario Pereira Alves De Sousa - Matricula 2024100954
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

typedef struct {
    int id;
    char nome[50];
    float media;
    int aprovado;
} Aluno;

Aluno alunos[MAX];
int tamanho = 0;
int ordenado = 0;

int buscarSequencial(int id) {
    for (int i = 0; i < tamanho; i++) {
        if (alunos[i].id == id) return i;
    }
    return -1;
}

int buscarBinaria(int id) {
    int esq = 0, dir = tamanho - 1, meio;
    while (esq <= dir) {
        meio = (esq + dir) / 2;
        if (alunos[meio].id == id) return meio;
        else if (alunos[meio].id < id) esq = meio + 1;
        else dir = meio - 1;
    }
    return -1;
}

void insertionSort() {
    int i, j;
    Aluno chave;
    for (i = 1; i < tamanho; i++) {
        chave = alunos[i];
        j = i - 1;
        while (j >= 0 && alunos[j].id > chave.id) {
            alunos[j + 1] = alunos[j];
            j--;
        }
        alunos[j + 1] = chave;
    }
    ordenado = 1;
    printf("Ordenado com Insertion Sort!\n");
}

void selectionSort() {
    int i, j, min;
    Aluno temp;
    for (i = 0; i < tamanho - 1; i++) {
        min = i;
        for (j = i + 1; j < tamanho; j++) {
            if (alunos[j].id < alunos[min].id) {
                min = j;
            }
        }
        if (min != i) {
            temp = alunos[i];
            alunos[i] = alunos[min];
            alunos[min] = temp;
        }
    }
    ordenado = 1;
    printf("Ordenado com Selection Sort!\n");
}

void quickSort(int inicio, int fim) {
    if (inicio < fim) {
        int pivo = alunos[fim].id;
        int i = inicio - 1;
        Aluno temp;

        for (int j = inicio; j < fim; j++) {
            if (alunos[j].id <= pivo) {
                i++;
                temp = alunos[i];
                alunos[i] = alunos[j];
                alunos[j] = temp;
            }
        }
        temp = alunos[i + 1];
        alunos[i + 1] = alunos[fim];
        alunos[fim] = temp;

        int part = i + 1;
        quickSort(inicio, part - 1);
        quickSort(part + 1, fim);
    }
}

void ordenarQuickSort() {
    quickSort(0, tamanho - 1);
    ordenado = 1;
    printf("Ordenado com QuickSort!\n");
}

void adicionarAluno() {
    if (tamanho >= MAX) {
        printf("Vetor cheio, nao e possivel adicionar mais alunos!\n");
        return;
    }

    Aluno novo;
    printf("Digite o identificador do aluno: ");
    scanf("%d", &novo.id);

    if (buscarSequencial(novo.id) != -1) {
        printf("Aluno com esse identificador ja existe!\n");
        return;
    }

    printf("Digite o nome do aluno: ");
    scanf(" %[^\n]", novo.nome);
    printf("Digite a media do aluno: ");
    scanf("%f", &novo.media);

    novo.aprovado = (novo.media >= 7) ? 1 : 0;

    alunos[tamanho++] = novo;
    ordenado = 0;
    printf("Aluno adicionado com sucesso!\n");
}

void pesquisarAluno() {
    int id, metodo, pos;
    printf("Digite o identificador do aluno: ");
    scanf("%d", &id);

    printf("Escolha o metodo de pesquisa:\n1 - Sequencial\n2 - Binaria\n");
    scanf("%d", &metodo);

    if (metodo == 1) {
        pos = buscarSequencial(id);
    } else {
        if (!ordenado) {
            int escolha;
            printf("O vetor nao esta ordenado! Escolha metodo de ordenacao:\n");
            printf("1 - Insertion Sort | 2 - Selection Sort | 3 - QuickSort: ");
            scanf("%d", &escolha);
            if (escolha == 1) insertionSort();
            else if (escolha == 2) selectionSort();
            else ordenarQuickSort();
        }
        pos = buscarBinaria(id);
    }

    if (pos != -1) {
        printf("\nAluno encontrado:\n");
        printf("ID: %d | Nome: %s | Media: %.2f | %s\n",
               alunos[pos].id, alunos[pos].nome,
               alunos[pos].media,
               alunos[pos].aprovado ? "Aprovado" : "Reprovado");
    } else {
        printf("Aluno nao encontrado!\n");
    }
}

void ordenarAlunos() {
    if (ordenado) {
        printf("O vetor ja esta ordenado!\n");
        return;
    }

    int metodo;
    printf("Escolha o metodo de ordenacao:\n");
    printf("1 - Insertion Sort | 2 - Selection Sort | 3 - QuickSort\n");
    scanf("%d", &metodo);

    if (metodo == 1) insertionSort();
    else if (metodo == 2) selectionSort();
    else ordenarQuickSort();
}

void exibirAlunos() {
    if (tamanho == 0) {
        printf("Nenhum aluno cadastrado.\n");
        return;
    }

    int opcao;
    printf("\nCriterios de exibicao:\n");
    printf("1 - Aprovados\n");
    printf("2 - Reprovados\n");
    printf("3 - Media >= 9\n");
    printf("4 - Media <= 5\n");
    printf("5 - Todos os alunos\n");
    scanf("%d", &opcao);

    printf("\n--- Lista de Alunos ---\n");
    for (int i = 0; i < tamanho; i++) {
        int mostrar = 0;

        if (opcao == 1 && alunos[i].aprovado) mostrar = 1;
        else if (opcao == 2 && !alunos[i].aprovado) mostrar = 1;
        else if (opcao == 3 && alunos[i].media >= 9) mostrar = 1;
        else if (opcao == 4 && alunos[i].media <= 5) mostrar = 1;
        else if (opcao == 5) mostrar = 1;

        if (mostrar) {
            printf("ID: %d | Nome: %s | Media: %.2f | %s\n",
                   alunos[i].id, alunos[i].nome,
                   alunos[i].media,
                   alunos[i].aprovado ? "Aprovado" : "Reprovado");
        }
    }
}

int main() {
    int opcao;
    do {
        printf("\n--- MENU ---\n");
        printf("1 - Adicionar aluno\n");
        printf("2 - Pesquisar aluno\n");
        printf("3 - Ordenar alunos\n");
        printf("4 - Exibir alunos\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: adicionarAluno(); break;
            case 2: pesquisarAluno(); break;
            case 3: ordenarAlunos(); break;
            case 4: exibirAlunos(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}

/* 
Pedro Henrique Ferreira Motta Tavares - Matricula 2024101016
Maria Isabel Silva Dias - Matricula 2017101093
Julia Soares Ferraz - Matricula 2024100857
Joao Pedro Macario Pereira Alves De Sousa - Matricula 2024100954
*/

