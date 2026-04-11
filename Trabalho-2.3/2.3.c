//includes necessarios
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//definicao de valores maximos fixos para algumas variaveis de acordo com o enunciado
#define Tnome 11
#define maxcont 1000000

//uma struct para guardar o nome e o numero de telefone da pessoa
typedef struct {
    char N[Tnome];
    char telefone[10];
} contatinho;

//aqui ha a agenda que é um array que vai armazenar todos os contatos da pessoa
contatinho A[maxcont];
int total = 0;

//uma funcao que acontece a busca pelo nome na agenda e devolve -1 se nn achar
int busca(char *N) {

    for (int i = 0; i < total; i++) {
        if (strcmp(A[i].N, N) == 0)
            return i;
    }
    return -1;
}

//uma funcao para colocar um contatinho na agenda
void coloca(char *N, char *telefone) {
    //primeiro procura se o contatinho ja esta na agenda, pq se ja estiver ele nn coloca
    if (busca(N) != -1) {
        printf("Contatinho ja inserido\n");
        return;
    }
    //caso ele nao esteja na agenda coloca ele 
    strcpy(A[total].N, N);
    strcpy(A[total].telefone, telefone);
    //e incrementa um valor para o total de contatinhos dentro da agenda
    total++;
}

//aqui é uma funcao para caso seja necessario mudar o numero de telefone de um contato
void mudatel(char *N, char *telefone) {
    int i = busca(N);

    //se caso esse contato nn esteja na agenda entao fala que nao pode mudar pq o contato nao esta na agenda
    if (i == -1) {
        printf("Operacao invalida: contatinho nao encontrado\n");
    } 
    //caso o contato esteja na agenda entao muda o numero de telefone antigo dele
    else {
        strcpy(A[i].telefone, telefone);
    }
}

//funcao para remover um contato da agenda
void remover(char *N) {
    int i = busca(N);

    // caso o contato nao esteja na agenda
    if (i == -1) {
        printf("Operacao invalida: contatinho nao encontrado\n");
    }
    // caso ele esteja na agenda, remove
    else {
        A[i] = A[total - 1];  // substitui pelo último contato
        total--;
    }
}

//funcao para procurar o telefone de algum contato na agenda
void pesquisar(char *N) {
    int i = busca(N);
    //caso o contato nn esteja na agenda fala que nao achou
    if (i == -1) {
        printf("Contatinho nao encontrado\n");
    } 
    //e caso esteja na agenda fala qual é seu numero de telefone
    else {
        printf("Contatinho encontrado: telefone %s\n", A[i].telefone);
    }
}

//funcao principal
int main() {
    //variavel pra escolher qual opcao vai ser feita 
    char opcao;
    //armazena o nome dos contatinhos
    char N[Tnome];
    //e o telefone dos contatinhos
    char telefone[10];

    //enquanto nn retornar o valor 0 nn acaba esse loop
    while (scanf(" %c", &opcao) && opcao != '0') {
        //caso entregue a letra I entao vai colocar um telefone na agenda
        if (opcao == 'I') {
            scanf("%s %s", N, telefone);
            coloca(N, telefone);

        } 
        //caso seja a letra P entao vai procurar um telefone na agenda
        else if (opcao == 'P') {
            scanf("%s", N);
            pesquisar(N);

        } 
        //caso entregue a letra R remove um contato da agenda
        else if (opcao == 'R') {
            scanf("%s", N);
            remover(N);

        } 
        //e por fim caso entregue a letra A muda o telefone de um contato existente na agenda
        else if (opcao == 'A') {
            scanf("%s %s", N, telefone);
            mudatel(N, telefone);

        }
    }

    return 0;
}
