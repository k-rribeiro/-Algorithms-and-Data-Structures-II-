#include <stdio.h>
#include <stdlib.h>

// a ideia do exercicio é ordenar um array de n elem onde, caso a divisão do numero de trocas(durante a ordenação)
//por 2 seja 0 entregue que quem ganhou é o "fino" e caso entregue algo diferente de 0 seja o 'jacques'

//para realizar a ordenação pensei em utilizar a estrutura quicksort, porém é solicitado que seja armazenadas as trocas em sequencias
// das gomas oq não acontece com  o quicksort pois o mesmo troca em relação ao pivo e não com o seu vizinho na sequencia
// então optei por usar o mergesort ja que nele obedece essa condição 

//aqui tem a função mergesort que vai separar o vetor no meio e ir comparando ate estar ordenado
// e também conta o numero de inversões
long long merge(int array[], int aux[], int esq, int meio, int dir) {
    //cria variaveis para os array que indicam o inicio da primeira parte do array, o inicio da segunda 
    //parte do array e marca a posição em que o menor elemento entre os dois ultimos array citados que 
    //deve ser adicionado.
    int i = esq;    
    int j = meio;   
    int k = esq;     
    long long num = 0;
    
    while ((i <= meio - 1) && (j <= dir)) {
        if (array[i] <= array[j]) {
            aux[k++] = array[i++];
        }
        else {
            aux[k++] = array[j++];
            
           
            num += (meio - i);
        }
    }
    
    //cola os elementos que sobraram do array da esquerda
    while (i <= meio - 1) {
        aux[k++] = array[i++];
    }
    //faz o mesmo com o lado esquerdo
    while (j <= dir) {
        aux[k++] = array[j++];
    }
    
    //recoloca todos os elementos no nosso array original
    for (i = esq; i <= dir; i++) {
        array[i] = aux[i];
    }
    
    return num;
}

//aqui é a função que vai dividir nosso array e também contar as inversoes
long long mergeSort(int array[], int aux[], int esq, int dir) {
    long long num = 0;
    int meio;
    
    if (dir > esq) {
       //aqui vamos dividir o array no meio para aplicar a divisão e conquista
        meio = (esq + dir) / 2;
        
        //adiciona na variavel cada vez que troca de posicao cada uma das metades
        num += mergeSort(array, aux, esq, meio);
        num += mergeSort(array, aux, meio + 1, dir);
        
        //aqui junta as duas prtes do array e conta as trocas que ocorreram nelas
        num += merge(array, aux, esq, meio + 1, dir);
    }
    
    return num;
}

//resolvi fazer uma funcao especifica para contas as inversoes sequenciais que serao feitas
long long conta(int array[], int n) {

    //cria um array para armazenar o numero de invercoes conforma vai adicionando
    int* aux = (int*)malloc(n * sizeof(int));

    //variavel para armazenar o valor de inversoes final
    long long num = mergeSort(array, aux, 0, n - 1);

    //libera o array e devolve o num de inversao
    free(aux);

    return num;
}

//Nesta funcao vamos ver quem de fato ganhou ocm base no numero de trocas
char* vencedor(int sequencia[], int n) {
   
    int* copia = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        copia[i] = sequencia[i];
    }
    
    //pega o numero de inversoes com o mergesort
    long long num_inversoes = conta(copia, n);
    
    free(copia);
    
    if (num_inversoes % 2 == 0) {
        return "Jaques";
    } 
    else {
        return "Fino";
    }
}

//funcao principal
int main() {
    int n;
    int* sequencia;
    
    while (1) {
        scanf("%d", &n);
        
        //para quando digitar 0 parar de receber arrays
        if (n == 0) {
            break;
        }
        
        sequencia = (int*)malloc(n * sizeof(int));
        
        //aqui recebe os valores do array
        for (int i = 0; i < n; i++) {
            scanf("%d", &sequencia[i]);
        }
        
        //mostra quem ganhou com a nossa funcao especifica para isso
        char* quemganhou = vencedor(sequencia, n);
        printf("%s\n", quemganhou);
        
        
        free(sequencia);
    }
    
    return 0;
}