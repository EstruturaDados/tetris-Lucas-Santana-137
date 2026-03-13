#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 5

// Peças disponívels para serem escolhidas aleatoriamente
char pecasPossiveis[4] = {'O','I','T','L'};

// Estrutura das peças
typedef struct {
    char forma;
    int id;
} Peca;

// Estrutura da Fila com as variaveis de controle
typedef struct {
    Peca itens[MAX];
    int inicio;
    int final;
    int total;
} Fila;

// Limpa o buffer
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
};

// Inicia a fila para uso
void iniciarFila(Fila *f) {
    f->final = 0;
    f->inicio = 0;
    f->total = 0;
}

// Vê se a fila está cheia/vazia
int filaCheia(Fila *f) {
    return f->total == MAX;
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
    f->final = (f->final + 1) % MAX; // Atualiza os valores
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
    f->inicio = (f->inicio + 1) % MAX; // Atulaiza os numeros
    f->total--;
    printf("Peca %c (id %d) removida com sucesso.\n", p->forma, p->id);
}

// Exibe a fila no console
void mostrarFila (const Fila *f) {
    printf("--------------------------------------------\n");
    printf("Fila: ");
    for (int i = 0, idx = f->inicio; i < f->total; i++, idx = (idx + 1) % MAX) { // Loopar para cada item
        printf("[%c, %d] ", f->itens[idx].forma, f->itens[idx].id);
    }
    printf("\n");
}

int main() {
    // Inicia a fila
    Fila fila; // Cria e inicializa a fila
    iniciarFila(&fila);
    int opcao, vezes = 0;

    // Inicia o aleatorizador
    srand(time(NULL));

    do { // Loop interativo
        mostrarFila(&fila);
        printf("--------------------------------------------\n");
        printf("  1. Jogar peca   \n");
        printf("  2. Adicionar peca   \n");
        printf("  0. Sair   \n");
        printf("--------------------------------------------\n");
        printf("Digite uma opcao: ");
        scanf("%d", &opcao);
        limparBufferEntrada();

        switch(opcao) {
            case 1: 
                Peca removida;
                remover(&fila, &removida); // Remove a peça
                break;
            case 2: 
                char forma = pecasPossiveis[rand() % 4]; // Escolhe aleatoriamente uma peca
                Peca temp = {forma, vezes}; // Armazena numa estrutura
                int a = inserir(&fila, temp); // E armazena na fila
                if (a == 0) { // Se foi adicionado com sucesso
                    vezes++; // Incrementa o id do próximo
                }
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
