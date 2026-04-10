// a ideia para esse problema é receber na primeira linha o numero de itens comprado na loja, a proxima o preço dos itens
// de cada um dos n itens da lista (entregue na primeira linha) e devolver na saida o valor do maior desconto que voce vai pegar nessa black friday
// pois tem o sistema de promoçao com o famoso compre 3 e pague 2, sempre que passa no caixa com mais de 3 produtos 

//imports necessarios 
#include <stdio.h>   
#include <stdlib.h>  

//aqui é uma funcao de comparaçao para qsort onde ela vai devolver um valor maior que 0 se b deve vir antes de a
int compare(const void *a, const void *b) {
    return (*(int*)b - *(int*)a); 
}

//funcao principal
int main() {
    //variavel que armazena o valor total do desconto
    long long total = 0;
    //recebe o numero total de itens que a pessoa comprou
    int n; 
    scanf("%d", &n);
    
    //alocacao de memoria do vetor para armazenar os precos
    int *precos = (int *)malloc(n * sizeof(int));
    //caso nao funcione a alocacao
    if (precos == NULL) {
        printf(stderr, "Erro ao alocar memoria\n");
        return 1; 
    }
    
    //recebe os valores dos precos de cada item comprado
    for (int i = 0; i < n; ++i) {
        scanf("%d", &precos[i]);
    }
    
    //aqui ocorre a ordenacao dos precos do mais caro para o mais barato junto com a funcao compare 
    qsort(precos, n, sizeof(int), compare);
    
    //acontece aqui a soma de todos os descontos 
    for (int i = 2; i < n; i += 3) {
        total += precos[i];
    }

    printf("%lld\n", total);

    //libera a memoria alocada
    free(precos); 

    return 0;
}

