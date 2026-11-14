// Herick Victor Rodrigues | SC3038904

#include<stdio.h>
#include<stdlib.h>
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
        ok = push_range(pilha, inicio, indice_pivo - 1) && push_range(pilha, indice_pivo + 1, fim);
    }
    destroy(pilha);
    return ok;
}


int read_array(int *vetor, int n) {
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &vetor[i]) != 1) {
            return 0;
        }
    }
    return 1;
}

void print_array(int *vetor, int n) {
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            printf(" ");
        }
        printf("%d", vetor[i]);
    }
    printf("\n");
}

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;
    int n;
    if (scanf("%d", &n) != 1 || n < 0) {
        return 1;
    }
    if (n == 0) {
        printf("\n");
        return 0;
    }
    int *vetor = malloc(sizeof(int) * n);
    if (vetor == NULL) {
        return 1;
    }
    if (!read_array(vetor, n) || !quick_sort(vetor, n)) {
        free(vetor);
        return 1;
    }
    print_array(vetor, n);
    free(vetor);
    return 0;
}
