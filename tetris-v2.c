#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAXFILA 5
#define MAXPILHA 3

// Peças disponívels para serem escolhidas aleatoriamente
char pecasPossiveis[4] = {'O','I','T','L'};

// Estrutura das peças
typedef struct {
    char forma;
    int id;
} Peca;

// Estrutura da Fila com as variaveis de controle
typedef struct {
    Peca itens[MAXFILA];
    int inicio;
    int final;
    int total;
} Fila;

// Estrutura da pilha
typedef struct {
    Peca itens[MAXPILHA];
    int topo;
} Pilha;

// Limpa o buffer
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Gera peça aleatória
Peca gerarPeca(int id) {
    Peca retorno;
    char forma = pecasPossiveis[rand() % 4];
    retorno.forma = forma;
    retorno.id = id;
    return retorno;
}

/*

FUNÇÕES DA FILA

*/

// Inicia a fila para uso
void iniciarFila(Fila *f) {
    f->final = 0;
    f->inicio = 0;
    f->total = 0;
}

// Vê se a fila está cheia/vazia
int filaCheia(Fila *f) {
    return f->total == MAXFILA;
}
int filaVazia(Fila *f) {
    return f->total == 0;
}

// Função de inserir item no fim da lista
int inserir(Fila *f, Peca p) {
    printf("--------------------------------------------\n");
    if (filaCheia(f)) { // Pula se a fila estiver cheia
        printf("Fila cheia, nao e possivel inserir mais uma peca.\n");
        return -1;
    }
    f->itens[f->final] = p; // Adiciona item
    f->final = (f->final + 1) % MAXFILA; // Atualiza os valores
    f->total++;
    printf("Peca %c (id %d) inserida com sucesso.\n", p.forma, p.id);
    return 0;
}

// Função de remover item do inicio da fila
void remover(Fila *f, Peca *p) {
    printf("--------------------------------------------\n");
    if (filaVazia(f)) { // Pula se estiver vazia
        printf("Fila vazia, nao ha nada a remover.\n");
        return;
    }
    *p = f->itens[f->inicio]; // Salva o item a remover
    f->inicio = (f->inicio + 1) % MAXFILA; // Atulaiza os numeros
    f->total--;
    printf("Peca %c (id %d) removida com sucesso.\n", p->forma, p->id);
}

// Exibe a fila no console
void mostrarFila(const Fila *f) {
    printf("--------------------------------------------\n");
    printf("Fila: ");
    for (int i = 0, idx = f->inicio; i < f->total; i++, idx = (idx + 1) % MAXFILA) { // Loopar para cada item
        printf("[%c, %d] ", f->itens[idx].forma, f->itens[idx].id);
    }
    printf("\n");
}

/*

FUNÇÕES DA PILHA

*/

// Inicia a pilha
void iniciarPilha(Pilha *p) {
    p->topo = -1;
}

// Testa se a pilha está vazia/cheia
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}
int pilhaCheia(Pilha *p) {
    return p->topo == MAXPILHA - 1;
}

void push(Pilha *p, Peca novo) {
    printf("--------------------------------------------\n");
    if (pilhaCheia(p)) { // Testa se está cheio
        printf("Pilha cheia. Impossivel adicionar.\n");
        return;
    }
    p->topo++; // Incrementa o topo
    p->itens[p->topo] = novo; // Adiciona peça
    printf("Peca %c (id %d) reservada com sucesso.\n", novo.forma, novo.id);
}

void pop(Pilha *p, Peca *pRemovido) {
    printf("--------------------------------------------\n");
    if (pilhaVazia(p)) { // Testa se está vazio
        printf("Pilha Vazia. Nada a remover.\n");
        return;
    }
    *pRemovido = p->itens[p->topo]; // Salva o item
    p->topo--; // Decrementa o topo
    printf("Peca %c (id %d) usada da reserva.\n", pRemovido->forma, pRemovido->id);
}

// Exibe a pilha no console
void mostrarPilha(Pilha *p) {
    printf("--------------------------------------------\n");
    printf("Pilha (Topo -> base): \n");
    for (int i = p->topo; i >= 0; i--) { // Percorre a pilha
        printf(" [%c, %d] \n", p->itens[i].forma, p->itens[i].id); // E imprime o item
    }
    printf("\n");
} 

// Função principal
int main() {
    // Variaveis globais
    int opcao, vezes = 0;
    Peca temp, removida;

    // Inicia a fila
    Fila fila; // Cria e inicializa a fila
    iniciarFila(&fila);
    
    // Inicia a pilha
    Pilha pilha;
    iniciarPilha(&pilha);

    // Inicia o aleatorizador
    srand(time(NULL));

    // Pequeno loop que preenche a lisa no inicio
    for (int i = 0; i < MAXFILA; i++) {
        temp = gerarPeca(vezes); // Gera uma nova peça
        inserir(&fila, temp);    // E a insere na lista
        vezes++;                 // Incrementa o id
    }

    do { // Loop interativo
        mostrarFila(&fila);
        mostrarPilha(&pilha);
        printf("--------------------------------------------\n");
        printf("  1. Jogar peca   \n");
        printf("  2. Reservar peca   \n");
        printf("  3. Usar peça reservada   \n");
        printf("  0. Sair   \n");
        printf("--------------------------------------------\n");
        printf("Digite uma opcao: ");
        scanf("%d", &opcao);
        limparBufferEntrada();

        switch(opcao) {
            case 1: 
                remover(&fila, &removida); // Remove a peça
                temp = gerarPeca(vezes); // Gera uma nova peça
                inserir(&fila, temp); // E a insere na lista
                vezes++; // Incrementa o id
                break;
            case 2: 
                remover(&fila, &removida); // Remove o item da lista
                push(&pilha, removida); // E adiciona-o a pilha
                temp = gerarPeca(vezes); // Gera uma nova peça
                inserir(&fila, temp); // E a insere na lista
                vezes++; // Incrementa o id
                break;
            case 3: 
                pop(&pilha, &removida);
                break;
            case 0:
                printf("Saindo... \n");
                break;
            default:
                printf("Opcao invalida. \n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
