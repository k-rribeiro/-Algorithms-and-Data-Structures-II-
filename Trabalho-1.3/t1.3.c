#include <stdio.h>
#include <stdlib.h>

// a ideia do exercicio é que primeiro recebamos um numero de moedas que os garotos receberam, onde esse numero varia de 2 a 100(logo pode usar como tipo int)
// em seguida adicionar em um array, de n casas, o peso de cada moeda e utilizando esse array vamos dividir as moedas entre os dois meninos buscando que a diferença de valor 
// que cada um vai receber seja minima

//essa funcao calcula a menor diferença possível entre duas partes do array
int aux(int n, int *valor, int somatudo) {
    int maior_soma;

    //durante esse codigo ha varias funçoes auxiliares, essa em especifico divide nosso array dos valores no meio 
    //para trabalharmos dividualmente cada um
    int aux1 = somatudo / 2;
    //criando um array aux2
    int *aux2 = (int *)malloc((aux1 + 1) *sizeof(int));
        if (aux2 == NULL) {
            printf("Erro na alocação de memória 2\n");
            return 1;
        }

        //array de somas possiveis
        aux2[0] = 1;
        for (int i = 1; i < aux1 + 1; i++) {
            aux2[i] = 0;
        }

        //preenche o mesmo
        for (int i = 0; i < n; i++) {
            for (int j = aux1; j >= valor[i]; j--) {
                if(aux2[j - valor[i]] == 1) {
                    aux2[j] = 1;
                }
            }
        
        }
    
   //esse for funciona como uma busca ao contrario que visa encontrar a maior soma de pesos dentro do array aux2
    for (maior_soma = aux1; maior_soma >= 0; maior_soma--) {
        if (aux2[maior_soma] == 1) {
            break;
        }
    }

     //para conseguirmos ter a diferença entre os valores subtrairmos a somatudo a partir do nosso array de valores com
   //duas vezes a nossa variavel maior_soma
    int diferenca = somatudo - (2 * maior_soma);

    return diferenca;


}

int main() {
    //variavel criada para ja armazernar a soma total das moedas entregues
    int somatudo = 0;
    int n;
    //recebe o numero de moedas
    scanf("%d", &n);

    //criacao do array para armazenar os valores das n moedas
    int *valor = (int *)malloc(n *sizeof(int));
    //caso a alocacao der errado
    if (valor == NULL) {
        printf("Erro de alocação de memória 1 \n");
        return 1;
    }

    //recebe os valores
    for (int i = 0; i < n; i++) {
        scanf("%d", &valor[i]);
        //para reutilizar esse for o valor total das moedas é somado nele
        somatudo +=valor[i];
    }
    //chamada da funcao auxiliar onde ela ja entrega a diferença entre os valores que os dois meninos vao receber
    int diferenca = aux(n, valor, somatudo);
    printf("%d\n", diferenca);

    return 0;
}