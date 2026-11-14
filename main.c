// Herick Victor Rodrigues | SC3038904

#include<stdio.h>
#include"stack.h"

void swap(int *a, int *b) {
    int aux = *a;
    *a = *b;
    *b = aux;
}

int partition(int *vetor, int inicio, int fim) {
    int pivo = vetor[fim];
    int i = inicio - 1;
    for (int j = inicio; j < fim; j++) {
        if (vetor[j] <= pivo) {
            i++;
            swap(&vetor[i], &vetor[j]);
        }
    }
    swap(&vetor[i + 1], &vetor[fim]);
    return i + 1;
}

int push_range(t_stack *pilha, int inicio, int fim) {
    if (inicio >= fim) {
        return 1;
    }
    return push(pilha, inicio) && push(pilha, fim);
}

int quick_sort(int *vetor, int n) {
    if (n < 2) {
        return 1;
    }
    t_stack *pilha = create_stack(2 * n);
    if (pilha == NULL) {
        return 0;
    }
    int ok = push_range(pilha, 0, n - 1);
    int inicio, fim;
    while (ok && !is_empty(pilha)) {
        pop(pilha, &fim);
        pop(pilha, &inicio);
        int indice_pivo = partition(vetor, inicio, fim);
        printf("debug: [%d, %d] pivo em %d\n", inicio, fim, indice_pivo);
        ok = push_range(pilha, inicio, indice_pivo - 1) && push_range(pilha, indice_pivo + 1, fim);
    }
    destroy(pilha);
    return ok;
}

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;
    int vetor[] = {5, 2, 8, 1, 0, 3};
    int n = 6;
    if (!quick_sort(vetor, n)) {
        return 1;
    }
    for (int i = 0; i < n; i++) {
        printf("%d ", vetor[i]);
    }
    printf("\n");
    return 0;
}
