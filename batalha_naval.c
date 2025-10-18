// =====================================================================
//      PROJETO BATALHA NAVAL
//      Arquivo: batalha_naval.c
//      Descrição: Jogo de Batalha Naval simples onde o jogador tenta
//                 adivinhar a posição dos navios em um tabuleiro.
// =====================================================================

#include <stdio.h>
#include <ctype.h> // Para a função toupper

// Constantes para o tamanho do tabuleiro
#define TAMANHO 10

// Protótipos das funções
void inicializarTabuleiros(char gabarito[TAMANHO][TAMANHO], char jogador[TAMANHO][TAMANHO]);
void posicionarNavios(char gabarito[TAMANHO][TAMANHO]);
void imprimirTabuleiroJogador(char jogador[TAMANHO][TAMANHO]);

int main() {
    char tabuleiro_gabarito[TAMANHO][TAMANHO];
    char tabuleiro_jogador[TAMANHO][TAMANHO];
    char entrada[4]; // Para "A5\n\0"
    int linha, coluna;
    int acertos = 0;
    int total_de_partes_navios = 5 + 4 + 3; // Total de posições de navios a serem acertadas

    inicializarTabuleiros(tabuleiro_gabarito, tabuleiro_jogador);
    posicionarNavios(tabuleiro_gabarito);

    printf("--- BEM-VINDO A BATALHA NAVAL ---\n");
    printf("Acerte os 3 navios escondidos.\n");

    // Loop principal do jogo
    while (acertos < total_de_partes_navios) {
        imprimirTabuleiroJogador(tabuleiro_jogador);

        // Receber a jogada
        printf("\nDigite a coordenada do seu tiro (ex: A5): ");
        fgets(entrada, sizeof(entrada), stdin);

        // Validar e converter a entrada
        if (entrada[0] >= 'A' && entrada[0] <= 'J' && entrada[1] >= '0' && entrada[1] <= '9') {
            coluna = entrada[0] - 'A'; // Converte 'A'-'J' para 0-9
            linha = entrada[1] - '0';  // Converte '0'-'9' para 0-9
        } else if (toupper(entrada[0]) >= 'A' && toupper(entrada[0]) <= 'J' && entrada[1] >= '0' && entrada[1] <= '9') {
            coluna = toupper(entrada[0]) - 'A';
            linha = entrada[1] - '0';
        } else {
            printf("Entrada invalida! Tente novamente.\n");
            continue; // Pula para a próxima iteração do loop
        }

        // Processar o tiro
        if (tabuleiro_jogador[linha][coluna] != '~') {
            printf("Voce ja atirou aqui! Tente outro lugar.\n");
        } else if (tabuleiro_gabarito[linha][coluna] == 'N') {
            printf("\n>>> FOGO! Voce acertou um navio! <<<\n");
            tabuleiro_jogador[linha][coluna] = 'X';
            acertos++;
        } else {
            printf("\n>>> AGUA! Voce errou. <<<\n");
            tabuleiro_jogador[linha][coluna] = 'O';
        }
    }
    
    // Fim de jogo
    printf("\n\n==================================\n");
    printf(" PARABENS! Voce afundou todos os navios!\n");
    printf("==================================\n");
    imprimirTabuleiroJogador(tabuleiro_jogador);

    return 0;
}


void inicializarTabuleiros(char gabarito[TAMANHO][TAMANHO], char jogador[TAMANHO][TAMANHO]) {
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            gabarito[i][j] = '~'; // Água
            jogador[i][j] = '~';  // Água
        }
    }
}

void posicionarNavios(char gabarito[TAMANHO][TAMANHO]) {
    // Porta-aviões (5 posições)
    for (int i = 0; i < 5; i++) gabarito[1][i+1] = 'N';
    // Encouraçado (4 posições)
    for (int i = 0; i < 4; i++) gabarito[3][i+3] = 'N';
    // Submarino (3 posições)
    for (int i = 0; i < 3; i++) gabarito[i+5][8] = 'N';
}


void imprimirTabuleiroJogador(char jogador[TAMANHO][TAMANHO]) {
    printf("\n   "); // Espaçamento inicial
    // Imprime as letras da coluna
    for (int i = 0; i < TAMANHO; i++) {
        printf(" %c ", 'A' + i);
    }
    printf("\n");

    for (int i = 0; i < TAMANHO; i++) {
        // Imprime o número da linha
        printf(" %d ", i);
        if (i < 10) printf(" "); // Alinhamento para números < 10
        
        for (int j = 0; j < TAMANHO; j++) {
            printf("[%c]", jogador[i][j]);
        }
        printf("\n");
    }
}