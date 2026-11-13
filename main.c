// Herick Victor Rodrigues | SC3038904

#include<stdio.h>
#include"stack.h"

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;
    t_stack *pilha = create_stack(3);
    if (pilha == NULL) {
        return 1;
    }
    push(pilha, 1);
    push(pilha, 2);
    push(pilha, 3);
    printf("cheia: %d, tamanho: %d\n", is_full(pilha), size(pilha));
    int x;
    while (pop(pilha, &x)) {
        printf("%d\n", x);
    }
    destroy(pilha);
    return 0;
}
