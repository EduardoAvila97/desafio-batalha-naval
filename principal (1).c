#include <stdio.h>
#include <stdlib.h>

/*
 * Desafio: Batalha Naval - Nível Aventureiro (Navios Diagonais)
 * Objetivo: Posicionar 4 navios de tamanho 3 (2 H/V, 2 Diagonais) em um tabuleiro 10x10.
 * Garante que os navios fiquem dentro dos limites e não se sobreponham.
 */

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define SIMBOLO_AGUA 0
#define SIMBOLO_NAVIO 3

// Coordenadas iniciais (Definidas no código para evitar sobreposição nos testes)
// 1. Vertical (V)
#define NAVIO1_L 1
#define NAVIO1_C 1
// 2. Horizontal (H)
#define NAVIO2_L 5
#define NAVIO2_C 5
// 3. Diagonal (D+): Crescente (L+1, C+1)
#define NAVIO3_L 7
#define NAVIO3_C 2
// 4. Diagonal (D-): Decrescente (L-1, C+1)
#define NAVIO4_L 3
#define NAVIO4_C 6


// =========================================================
// FUNÇÕES DE VALIDAÇÃO
// =========================================================

/**
 * @brief Checa se a posição (linha, coluna) está dentro dos limites do tabuleiro.
 */
int esta_dentro_limites(int linha, int coluna) {
    return (linha >= 0 && linha < TAMANHO_TABULEIRO &&
            coluna >= 0 && coluna < TAMANHO_TABULEIRO);
}

/**
 * @brief Checa se o navio de tamanho TAMANHO_NAVIO, na orientação dada, cabe no tabuleiro.
 * @param orientacao: 'V', 'H', 'D+' (Crescente), 'D-' (Decrescente)
 */
int cabe_no_tabuleiro(int l_ini, int c_ini, char orientacao) {
    if (orientacao == 'V') {
        // Verifica se a última posição está dentro (l_ini + tamanho - 1)
        return esta_dentro_limites(l_ini + TAMANHO_NAVIO - 1, c_ini);
    } 
    if (orientacao == 'H') {
        // Verifica se a última posição está dentro (c_ini + tamanho - 1)
        return esta_dentro_limites(l_ini, c_ini + TAMANHO_NAVIO - 1);
    }
    if (orientacao == 'D+') {
        // Verifica se a última posição está dentro (l_ini + tamanho - 1, c_ini + tamanho - 1)
        return esta_dentro_limites(l_ini + TAMANHO_NAVIO - 1, c_ini + TAMANHO_NAVIO - 1);
    }
    if (orientacao == 'D-') {
        // Verifica se a última posição está dentro (l_ini - tamanho + 1, c_ini + tamanho - 1)
        return esta_dentro_limites(l_ini - TAMANHO_NAVIO + 1, c_ini + TAMANHO_NAVIO - 1);
    }
    return 0;
}

/**
 * @brief Garante que um navio não se sobreponha a outro.
 * A validação de sobreposição simplificada verifica apenas se as casas
 * já estão ocupadas por outro navio (valor 3).
 *
 * @return 1 se for seguro, 0 se houver sobreposição.
 */
int checar_sobreposicao_e_posicionar(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                                     int l_ini, int c_ini, char orientacao) {
    
    // 1. Checagem de Limites
    if (!cabe_no_tabuleiro(l_ini, c_ini, orientacao)) {
        printf("ERRO: Navio %c nao cabe no tabuleiro a partir de (%d, %d).\n", orientacao, l_ini, c_ini);
        return 0;
    }

    // 2. Pré-checagem de Sobreposição (Primeira Passagem)
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        int l_atual = l_ini;
        int c_atual = c_ini;

        if (orientacao == 'V') l_atual += i;
        else if (orientacao == 'H') c_atual += i;
        else if (orientacao == 'D+') { l_atual += i; c_atual += i; }
        else if (orientacao == 'D-') { l_atual -= i; c_atual += i; }

        if (tabuleiro[l_atual][c_atual] != SIMBOLO_AGUA) {
            printf("ERRO: Sobreposicao encontrada para o navio %c em (%d, %d).\n", orientacao, l_ini, c_ini);
            return 0; // Sobreposição detectada
        }
    }
    
    // 3. Posicionamento (Segunda Passagem, se a pré-checagem passou)
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        int l_atual = l_ini;
        int c_atual = c_ini;

        if (orientacao == 'V') l_atual += i;
        else if (orientacao == 'H') c_atual += i;
        else if (orientacao == 'D+') { l_atual += i; c_atual += i; }
        else if (orientacao == 'D-') { l_atual -= i; c_atual += i; }

        tabuleiro[l_atual][c_atual] = SIMBOLO_NAVIO;
    }

    printf("Navio %c posicionado com sucesso em (%d, %d).\n", orientacao, l_ini, c_ini);
    return 1;
}


// =========================================================
// FUNÇÕES DE EXIBIÇÃO
// =========================================================

/**
 * @brief Exibe o tabuleiro 10x10.
 */
void exibir_tabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("--- Batalha Naval: Tabuleiro Aventureiro ---\n\n");
    
    // Imprime as coordenadas da coluna (0 a 9)
    printf("   0 1 2 3 4 5 6 7 8 9\n");
    printf("  +---------------------\n");

    // Loops Aninhados para percorrer e imprimir a matriz
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%d |", i); // Imprime a coordenada da linha (0 a 9)
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf(" %d", tabuleiro[i][j]); 
        }
        printf(" \n");
    }
    printf("\nLegenda: 0 = Água, 3 = Navio (Tamanho %d)\n", TAMANHO_NAVIO);
}

// =========================================================
// FUNÇÃO PRINCIPAL DO PROGRAMA
// =========================================================

int main() {
    // 1. Criar e Inicializar o Tabuleiro
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];

    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = SIMBOLO_AGUA;
        }
    }

    // 2. Posicionar Quatro Navios (Com validação de Limites e Sobreposição)
    printf("--- Iniciando Posicionamento dos Navios ---\n");

    // Navio 1: Vertical (V)
    checar_sobreposicao_e_posicionar(tabuleiro, NAVIO1_L, NAVIO1_C, 'V');
    
    // Navio 2: Horizontal (H)
    checar_sobreposicao_e_posicionar(tabuleiro, NAVIO2_L, NAVIO2_C, 'H');

    // Navio 3: Diagonal Crescente (D+) - Linha e Coluna aumentam
    checar_sobreposicao_e_posicionar(tabuleiro, NAVIO3_L, NAVIO3_C, 'D+');

    // Navio 4: Diagonal Decrescente (D-) - Linha diminui, Coluna aumenta
    checar_sobreposicao_e_posicionar(tabuleiro, NAVIO4_L, NAVIO4_C, 'D-');

    printf("---------------------------------------------\n");
    
    // 3. Exibir o Tabuleiro
    exibir_tabuleiro(tabuleiro);

    return 0;
}
