/* 
Pedro Henrique Ferreira Motta Tavares - Matricula 2024101016
Maria Isabel Silva Dias - Matricula 2017101093
Julia Soares Ferraz - Matricula 2024100857
Joao Pedro Macario Pereira Alves De Sousa - Matricula 2024100954
*/

#include <stdio.h>
#include <stdlib.h>

#define MAX 50

int vetor[MAX];
int tamanho = 0;
int ordenado = 0; 

int faixaValida(int num) {
    if ((num >= 1 && num <= 20) || (num >= 50 && num <= 60) || (num >= 100 && num <= 120))
        return 1;
    return 0;
}

int existeNoVetor(int num) {
    for (int i = 0; i < tamanho; i++) {
        if (vetor[i] == num)
            return 1;
    }
    return 0;
}

void adicionarNumero() {
    int num;
    if (tamanho >= MAX) {
        printf("Vetor cheio, nao e possivel adicionar mais numeros.\n");
        return;
    }
    printf("Digite um numero para adicionar: ");
    scanf("%d", &num);

    if (!faixaValida(num)) {
        printf("Numero fora das faixas permitidas!\n");
        return;
    }

    if (existeNoVetor(num)) {
        printf("Numero ja existe no vetor!\n");
        return;
    }

    vetor[tamanho++] = num;
    ordenado = 0; 
    printf("Numero %d adicionado com sucesso!\n", num);
}

int pesquisaSequencial(int num) {
    for (int i = 0; i < tamanho; i++) {
        if (vetor[i] == num) return i;
    }
    return -1;
}

int pesquisaBinaria(int num) {
    int esq = 0, dir = tamanho - 1, meio;
    while (esq <= dir) {
        meio = (esq + dir) / 2;
        if (vetor[meio] == num) return meio;
        else if (vetor[meio] < num) esq = meio + 1;
        else dir = meio - 1;
    }
    return -1;
}

void bubbleSort() {
    int i, j, temp;
    for (i = 0; i < tamanho - 1; i++) {
        for (j = 0; j < tamanho - i - 1; j++) {
            if (vetor[j] > vetor[j + 1]) {
                temp = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temp;
            }
        }
    }
    ordenado = 1;
    printf("Vetor ordenado com Bubble Sort!\n");
}

void insertionSort() {
    int i, j, chave;
    for (i = 1; i < tamanho; i++) {
        chave = vetor[i];
        j = i - 1;
        while (j >= 0 && vetor[j] > chave) {
            vetor[j + 1] = vetor[j];
            j--;
        }
        vetor[j + 1] = chave;
    }
    ordenado = 1;
    printf("Vetor ordenado com Insertion Sort!\n");
}

void removerUm() {
    int num, pos;
    printf("Digite o numero a ser removido: ");
    scanf("%d", &num);

    pos = pesquisaSequencial(num);
    if (pos == -1) {
        printf("Numero nao encontrado!\n");
        return;
    }

    for (int i = pos; i < tamanho - 1; i++) {
        vetor[i] = vetor[i + 1];
    }
    tamanho--;
    printf("Numero %d removido!\n", num);
}

void removerTodos() {
    tamanho = 0;
    ordenado = 0;
    printf("Todos os elementos foram removidos!\n");
}

void mostrarVetor() {
    if (tamanho == 0) {
        printf("Vetor vazio.\n");
        return;
    }
    printf("Vetor: ");
    for (int i = 0; i < tamanho; i++) {
        printf("%d ", vetor[i]);
    }
    printf("\n");
}

int main() {
    int opcao, metodo, num, pos;

    do {
        printf("\n--- MENU ---\n");
        printf("1 - Adicionar numero\n");
        printf("2 - Pesquisar numero\n");
        printf("3 - Ordenar vetor\n");
        printf("4 - Remover numero\n");
        printf("5 - Remover todos os numeros\n");
        printf("6 - Mostrar vetor\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            adicionarNumero();
            break;
        case 2:
            printf("Digite o numero a ser pesquisado: ");
            scanf("%d", &num);
            printf("1 - Sequencial | 2 - Binaria: ");
            scanf("%d", &metodo);
            if (metodo == 1) {
                pos = pesquisaSequencial(num);
                if (pos != -1) printf("Numero encontrado na posicao %d\n", pos);
                else printf("Numero nao encontrado!\n");
            } else {
                if (!ordenado) {
                    printf("O vetor nao esta ordenado! Escolha o metodo de ordenacao:\n");
                    printf("1 - Bubble Sort | 2 - Insertion Sort: ");
                    scanf("%d", &metodo);
                    if (metodo == 1) bubbleSort();
                    else insertionSort();
                }
                pos = pesquisaBinaria(num);
                if (pos != -1) printf("Numero encontrado na posicao %d\n", pos);
                else printf("Numero nao encontrado!\n");
            }
            break;
        case 3:
            if (ordenado) {
                printf("O vetor ja esta ordenado!\n");
            } else {
                printf("Escolha o metodo de ordenacao:\n");
                printf("1 - Bubble Sort | 2 - Insertion Sort: ");
                scanf("%d", &metodo);
                if (metodo == 1) bubbleSort();
                else insertionSort();
            }
            break;
        case 4:
            removerUm();
            break;
        case 5:
            removerTodos();
            break;
        case 6:
            mostrarVetor();
            break;
        case 0:
            printf("Saindo...\n");
            break;
        default:
            printf("Opcao invalida!\n");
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

