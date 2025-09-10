/* supertrunfo.c
   Versão básica de Super Trunfo (terminal): jogador vs CPU.
   Compile: gcc supertrunfo.c -o supertrunfo
   Execute: ./supertrunfo
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CARDS 40
#define NUM_ATTR 4
#define MAX_NAME 64
#define MAX_ROUNDS 1000

const char *attr_names[NUM_ATTR] = {"Velocidade", "Potencia", "Consumo", "Durabilidade"};

typedef struct {
    char name[MAX_NAME];
    int attr[NUM_ATTR];
} Card;

typedef struct {
    Card cards[MAX_CARDS];
    int size;
} Deck;

/* Deck helpers */
void deck_init(Deck *d) { d->size = 0; }

int deck_is_empty(Deck *d) { return d->size == 0; }

void deck_push_back(Deck *d, Card c) {
    if (d->size < MAX_CARDS) d->cards[d->size++] = c;
}

Card deck_pop_front(Deck *d) {
    Card tmp = d->cards[0];
    for (int i = 1; i < d->size; ++i) d->cards[i-1] = d->cards[i];
    if (d->size > 0) d->size--;
    return tmp;
}

/* Simple shuffle */
void shuffle(Card *arr, int n) {
    for (int i = n-1; i > 0; --i) {
        int j = rand() % (i+1);
        Card t = arr[i]; arr[i] = arr[j]; arr[j] = t;
    }
}

/* Create a small example deck */
int create_example_deck(Card *out) {
    int idx = 0;
    // Exemplo: carros (nome, velocidade, potencia, consumo, durabilidade)
    Card c;
    strcpy(c.name, "Furia GT"); c.attr[0]=320; c.attr[1]=420; c.attr[2]=7;   c.attr[3]=80; out[idx++]=c;
    strcpy(c.name, "Raptor X"); c.attr[0]=280; c.attr[1]=460; c.attr[2]=9;   c.attr[3]=85; out[idx++]=c;
    strcpy(c.name, "Eclipse S");c.attr[0]=300; c.attr[1]=390; c.attr[2]=6;   c.attr[3]=70; out[idx++]=c;
    strcpy(c.name, "Veloce Z"); c.attr[0]=310; c.attr[1]=410; c.attr[2]=8;   c.attr[3]=75; out[idx++]=c;
    strcpy(c.name, "Comet 1");  c.attr[0]=260; c.attr[1]=330; c.attr[2]=5;   c.attr[3]=65; out[idx++]=c;
    strcpy(c.name, "Titan V");  c.attr[0]=240; c.attr[1]=520; c.attr[2]=12;  c.attr[3]=90; out[idx++]=c;
    strcpy(c.name, "Storm Q");  c.attr[0]=275; c.attr[1]=350; c.attr[2]=6;   c.attr[3]=60; out[idx++]=c;
    strcpy(c.name, "Nebula");   c.attr[0]=295; c.attr[1]=400; c.attr[2]=7;   c.attr[3]=72; out[idx++]=c;
    strcpy(c.name, "Blaze R");  c.attr[0]=330; c.attr[1]=440; c.attr[2]=10;  c.attr[3]=78; out[idx++]=c;
    strcpy(c.name, "Aurora");   c.attr[0]=255; c.attr[1]=310; c.attr[2]=5;   c.attr[3]=60; out[idx++]=c;
    strcpy(c.name, "Phantom");  c.attr[0]=305; c.attr[1]=405; c.attr[2]=7;   c.attr[3]=76; out[idx++]=c;
    strcpy(c.name, "Vanguard"); c.attr[0]=270; c.attr[1]=360; c.attr[2]=8;   c.attr[3]=68; out[idx++]=c;
    return idx;
}

/* CPU chooses an attribute: choose highest attribute of its top card */
int cpu_choose_attr(Card *c) {
    int best = 0;
    for (int i=1;i<NUM_ATTR;i++)
        if (c->attr[i] > c->attr[best]) best = i;
    return best;
}

/* Print card info (player sees full card) */
void print_card(const Card *c) {
    printf("Carta: %s\n", c->name);
    for (int i=0;i<NUM_ATTR;i++) {
        printf("  %d) %s: %d\n", i+1, attr_names[i], c->attr[i]);
    }
}

/* Print top-card (for CPU we don't show attributes to player) */
void print_top_card_for_cpu(const Card *c) {
    printf("CPU tem: %s\n", c->name);
}

/* main game loop */
int main() {
    srand((unsigned) time(NULL));
    Card full_deck[MAX_CARDS];
    int total = create_example_deck(full_deck);

    shuffle(full_deck, total);

    Deck player, cpu;
    deck_init(&player);
    deck_init(&cpu);

    /* repartir igual */
    for (int i=0;i<total;i++) {
        if (i % 2 == 0) deck_push_back(&player, full_deck[i]);
        else deck_push_back(&cpu, full_deck[i]);
    }

    Card table_pile[MAX_CARDS];
    int table_size = 0;

    printf("=== Super Trunfo — Versão C (simples) ===\n");
    printf("Você vs CPU. Quem ficar com todas as cartas vence.\n\n");

    int rounds = 0;
    while (!deck_is_empty(&player) && !deck_is_empty(&cpu) && rounds < MAX_ROUNDS) {
        rounds++;
        printf("\n--- Rodada %d ---\n", rounds);

        Card pcard = deck_pop_front(&player);
        Card ccard = deck_pop_front(&cpu);

        printf("Sua carta:\n");
        print_card(&pcard);

        printf("\nEscolha o atributo para competir (1-%d): ", NUM_ATTR);
        int escolha = 0;
        int ok = 0;
        while (!ok) {
            if (scanf("%d", &escolha) != 1) {
                while (getchar()!='\n'); // limpar buffer
                printf("Entrada inválida. Digite um número entre 1 e %d: ", NUM_ATTR);
            } else if (escolha < 1 || escolha > NUM_ATTR) {
                printf("Escolha inválida. Digite 1-%d: ", NUM_ATTR);
            } else ok = 1;
        }
        escolha--; // índice 0-based

        /* CPU escolhe (mostra escolha) */
        int cpu_choice = cpu_choose_attr(&ccard);
        printf("\nCPU escolheu o atributo: %s\n", attr_names[cpu_choice]);

        printf("\nCarta CPU (topo):\n");
        print_top_card_for_cpu(&ccard);
        printf("Valor do seu atributo: %d\n", pcard.attr[escolha]);
        printf("Valor do atributo CPU: %d\n", ccard.attr[cpu_choice]);

        /* Empilha cartas na mesa (para desempate) */
        table_pile[table_size++] = pcard;
        table_pile[table_size++] = ccard;

        /* Decide vencedor: compara atributo escolhido (usuário escolheu seu atributo; CPU escolheu o seu) */
        int player_value = pcard.attr[escolha];
        int cpu_value = ccard.attr[cpu_choice];

        if (player_value > cpu_value) {
            printf("\nVocê venceu esta rodada! Leva as cartas da mesa (%d cartas).\n", table_size);
            for (int i=0;i<table_size;i++) deck_push_back(&player, table_pile[i]);
            table_size = 0;
        } else if (player_value < cpu_value) {
            printf("\nCPU venceu esta rodada. CPU leva as cartas da mesa (%d cartas).\n", table_size);
            for (int i=0;i<table_size;i++) deck_push_back(&cpu, table_pile[i]);
            table_size = 0;
        } else {
            printf("\nEmpate! As cartas ficam na mesa (próxima rodada decide).\n");
            /* Nesse caso, as cartas permanecem em table_pile */
        }

        printf("Estado: Você:%d cartas | CPU:%d cartas | Mesa:%d cartas\n", player.size, cpu.size, table_size);
    }

    if (deck_is_empty(&player)) {
        printf("\n=== Fim de jogo: CPU venceu! ===\n");
    } else if (deck_is_empty(&cpu)) {
        printf("\n=== Parabéns! Você venceu o jogo! ===\n");
    } else {
        printf("\n=== Fim por limite de rodadas. Empate técnico. ===\n");
    }

    return 0;
}
