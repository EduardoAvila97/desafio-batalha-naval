#include <stdio.h>
#include <stdlib.h>

/*
 * Desafio: Posicionando Navios no Tabuleiro - Nível Novato
 * Representa um tabuleiro 10x10.
 * Posiciona dois navios de tamanho 3 (um vertical, um horizontal) no código.
 * Requisitos: 0 = Água, 3 = Navio.
 */

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define SIMBOLO_AGUA 0
#define SIMBOLO_NAVIO 3

// Coordenadas iniciais e orientação definidas no código (Requisito 2 e Simplificação)
// Navio 1: Vertical, começando em (1, 1) -> (Linha 1, Coluna 1)
#define NAVIO1_L 1
#define NAVIO1_C 1
// Navio 2: Horizontal, começando em (5, 5) -> (Linha 5, Coluna 5)
#define NAVIO2_L 5
#define NAVIO2_C 5


// =========================================================
// FUNÇÃO PRINCIPAL DO POSICIONAMENTO
// =========================================================

/**
 * @brief Inicializa e exibe o tabuleiro com dois navios posicionados.
 */
void posicionar_navios() {
    // 1. Represente o Tabuleiro: Matriz 10x10 inicializada com 0 (Água)
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];

    // Inicializa todas as posições com 0 (Água)
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = SIMBOLO_AGUA;
        }
    }

    // 2. Posicione os Navios (Vertical e Horizontal)

    // --- NAVIO 1: VERTICAL (3 posições) ---
    // Posições: (NAVIO1_L, NAVIO1_C), (NAVIO1_L + 1, NAVIO1_C), (NAVIO1_L + 2, NAVIO1_C)
    
    // O loop verifica se o navio está dentro dos limites (opcional neste nível, mas boa prática)
    // E checa se não há sobreposição (simplificada: assume-se que as coordenadas escolhidas não se sobrepõem)
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        int linha_atual = NAVIO1_L + i;
        int coluna_atual = NAVIO1_C;

        // Verifica se a coordenada está dentro do tabuleiro (Linha 0-9, Coluna 0-9)
        if (linha_atual < TAMANHO_TABULEIRO) {
            tabuleiro[linha_atual][coluna_atual] = SIMBOLO_NAVIO;
        }
    }

    // --- NAVIO 2: HORIZONTAL (3 posições) ---
    // Posições: (NAVIO2_L, NAVIO2_C), (NAVIO2_L, NAVIO2_C + 1), (NAVIO2_L, NAVIO2_C + 2)
    for (int j = 0; j < TAMANHO_NAVIO; j++) {
        int linha_atual = NAVIO2_L;
        int coluna_atual = NAVIO2_C + j;

        // Verifica se a coordenada está dentro do tabuleiro
        // Também verifica se a posição já está ocupada (validação de sobreposição simplificada)
        if (coluna_atual < TAMANHO_TABULEIRO && tabuleiro[linha_atual][coluna_atual] == SIMBOLO_AGUA) {
             tabuleiro[linha_atual][coluna_atual] = SIMBOLO_NAVIO;
        } 
        // Se houver sobreposição, este navio não será posicionado naquela casa.
        // Como escolhemos (1,1) e (5,5), não há sobreposição neste código.
    }


    // 3. Exiba o Tabuleiro

    printf("--- Batalha Naval: Posicionamento dos Navios (10x10) ---\n\n");
    
    // Imprime as coordenadas da coluna (0 a 9)
    printf("   0 1 2 3 4 5 6 7 8 9\n");
    printf("  +---------------------\n");

    // Loops Aninhados para percorrer e imprimir a matriz
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%d |", i); // Imprime a coordenada da linha (0 a 9)
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            // Imprime o valor na célula seguido por um espaço
            printf(" %d", tabuleiro[i][j]); 
        }
        printf(" \n");
    }
    printf("\nLegenda: 0 = Água, 3 = Navio (Tamanho %d)\n", TAMANHO_NAVIO);
}

// =========================================================
// FUNÇÃO PRINCIPAL
// =========================================================

int main() {
    posicionar_navios();
    return 0;
}