//no exercicio proposto é solicitado que nosso personagem chegue primeiro no vertice 0 antes do impostor, caminhando a partir de um grafo entregue,
// para percorrer o grafo e ver quem chega primeiro é utilizado o algoritmo de dijkstra. a estrategia escolhida foi analisar a menor distancia de qq vertice para o 0
// em relação ao amogus e o impostor e entregar o defeat ou victory

//includes necessarios
#include <stdio.h>
#include <stdlib.h>
#include <float.h>

//aqui resolvi usar essa pratica pois temos que a constante INF será substituída pelo valor DBL_MAX em todo o codigo antes da compilaçao
// onde DBL_MAX significa um macro dado na biblioteca <float.h>, onde ela representa o maior valor finito representavel por um tipo de ponto flutuante double
//estava com problema de colocar um valor minimo para fazer essa ideia funcionar, entao vi esse metodo no stackoverflow e deu certo
#define INF DBL_MAX

//criação de uma struct para armazenar os valores que cada aresta precisa ter
//nesse caso é para qual vertice ela vai e qual a sua distancia
struct Aresta {
    int destino;
    double distancia;
};

//100 por conta de ser o numero maximo de M para armazenar o grafo dos corredores
struct Aresta grafo[100][100];
//guarda qual o numero de arestas podemos ter no total e o de tubulações
int num_ar[100] = {0};
int t[100][100] = {{0}};

double distAMOGUS[100];  
double distIMP[100];     
int visiAMOGUS[100];
int visiIMP[100];



// funcao principal onde recebe M,E,N,c e os valores das triplas (U,V,D) e (U,V)
int main() {
    //lembrando que os valores recebidos sao-------------------------------------
    //2<=M<=100
    //M<=E<=M^(2)-M
    //2<=N<=20
    //2<=C<=M
    int M, E, N, C;
    scanf("%d %d %d %d", &M, &E, &N, &C);

    //inicializa (U,V,D)
    int U, V;
    double D;

    //inicializa a variavel que armazena a consulta
    int consu;

    //inicializa o array da tubulação
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < M; j++) {
            t[i][j] = 0;
        }
    }

    //le os valores das triplas (U,V,D) e armazena
    for (int i = 0; i < E; i++) {
        scanf("%d %d %lf", &U, &V, &D);
        grafo[U][num_ar[U]++] = (struct Aresta){V, D};
        grafo[V][num_ar[V]++] = (struct Aresta){U, D};
    }

    //le os valores de (U,V)
    for (int i = 0; i < N; i++) {
        int U, V;
        scanf("%d %d", &U, &V);
        t[U][V] = 1;
        t[V][U] = 1;
    }

    //chama as funçoes de dijkstra para calcular a distancia dos personagens, tanto do impostor quanto do nosso robozinho
    //do amongus, para o personagem ele ve o menor caminho de 0 até todas, utilizando apenas os corredores e para o impostor
    // faz a mesma ideia de calculo de 0 até todas utilizando os corredores e os tubos
    dijkstra_personagem(M, 0);
    dijkstra_impostor(M, 0);

    //nessa parte do codigo realiza as consultas feitas para ver quem chega primeiro
    //o amogus ou o impostor
    for (int i = 0; i < C; i++) {
        //recebe a consulta
        scanf("%d", &consu);

        //caso a distancia que o impostor esta menor do que a distancia do amogus então o impostor ganhou e mostra defeat
        if (distIMP[consu] < distAMOGUS[consu]) {
            printf("defeat\n");
        } 
        //caso contrario entrega vitoria
        else {
            printf("victory\n");
        }
    }

    return 0;
}

//========================================================================================================================================================
//função para calcular o menor caminho mais curto de um dado no inicial para todos os outros nos no grafo
void dijkstra_personagem(int M, int inicio) {

    //aqui acontece um loop que inicializa todas as distancias do personagem para o inf
    for (int i = 0; i < M; i++) {
        distAMOGUS[i] = INF;
        //e marca todos os nos com 0, assim deixando eles como nao visitados
        visiAMOGUS[i] = 0;
    }
    //define a distancia do no para ele mesmo com0.0
    distAMOGUS[inicio] = 0.0;

    //aqui temos o loop que é executado M ( por conta de dijkstra processar cada no so uma vez), onde cada 
    //vez que é executado ele encontra o no nao visitado com a menor distancia e o processa
    for (int count = 0; count < M; count++) {
        int u = -1;
        double min_dist = INF;
        for (int v = 0; v < M; v++) {
            if (!visiAMOGUS[v] && distAMOGUS[v] < min_dist) {
                min_dist = distAMOGUS[v];
                u = v;
            }
        }

        //se por acaso u permanecer como -1 apos ver todos os nos, significa que nao ha mais nos alcancaveis
        if (u == -1) break;

        //marca os nos visitado, ou seja quand u é slecionado e seu caminho mais curto a partir da origem é considerado finalizado
        visiAMOGUS[u] = 1;

        //aqui acontece a iteracao por todos os nos vizinhos do no que acabou de ser visitado
        for (int i = 0; i < num_ar[u]; i++) {
            //onde para cada vizinho verifica se ele ainda nn foi visitado  e ve se por acaso o caminho para o destino de u é mais 
            //curto do que a distancia mais curta ja conhecida, caso encontre o mais curto de todos entao é atualizado com essa nova distancia 
            struct Aresta a = grafo[u][i];
            if (!visiAMOGUS[a.destino] && 
                distAMOGUS[u] + a.distancia < distAMOGUS[a.destino]) {
                distAMOGUS[a.destino] = distAMOGUS[u] + a.distancia;
            }
        }
    }
}

//========================================================================================================================================================
//função feita para encontrar os caminhos mais curtos do nosso grafo, porem dessa vez para o impostor, onde o mesmo pode se mover pelas tubulações e pelos corredores
void dijkstra_impostor(int M, int inicio) {
    
    //inicializa todas as distancias do impostor com o inf e marca os nos nao visitado com 0
    for (int i = 0; i < M; i++) {
        distIMP[i] = INF;
        visiIMP[i] = 0;
    }

    //distancia dele para si mesmo deixa como 0
    distIMP[inicio] = 0.0;

    //aqui ele encontra o no não visitado com a menor distancia e o processa
    for (int count = 0; count < M; count++) {
        int u = -1;
        double min_dist = INF;
        // itera por todos os nos para encontrar o o u que tem o menor valor na distIMP entre todos os nós não visitados
        for (int v = 0; v < M; v++) {
            if (!visiIMP[v] && distIMP[v] < min_dist) {
                //u armazena o indice do no selecionado e o min_dist vai armazenar sua distancia mais curta atual
                min_dist = distIMP[v];
                u = v;
            }
        }
        //caso u ficar como -1 significa que nao ha mais nos alcançaveis e nao visitados
        if (u == -1) break;
        //quando o no u é selecionado, seu caminho mais curto a partir da origem e considerado finalizado e ele é marcado como 1
        visiIMP[u] = 1;

        //aqui acontece a iteracao por todos os nos vizinhos do no que acabou de ser visitado
        for (int i = 0; i < num_ar[u]; i++) {
            //onde para cada vizinho verifica se ele ainda nn foi visitado  e ve se por acaso o caminho para o destino de u é mais 
            //curto do que a distancia mais curta ja conhecida, caso encontre o mais curto de todos entao é atualizado com essa nova distancia 
            struct Aresta a = grafo[u][i];
            if (!visiIMP[a.destino] && 
                distIMP[u] + a.distancia < distIMP[a.destino]) {
                distIMP[a.destino] = distIMP[u] + a.distancia;
            }
        }

        //realiza a mesma iteracao porem agora para as tubulaçoes
        for (int v = 0; v < M; v++) {
            //Verifica se o caminho para v através de u na tubulaçao é mais curto do que a distancia atualmente conhecida para v
            if (t[u][v] && !visiIMP[v] && 
                //1.0 e fixo pois no enunciado e dado que a distancia entre os tubos de ventilacao e 1
                distIMP[u] + 1.0 < distIMP[v]) {
                distIMP[v] = distIMP[u] + 1.0;
            }
        }
    }
}

