#include <stdio.h>
#include <stdlib.h>
#include <math.h> // Necessário para a função abs()

/*
 * Desafio: Batalha Naval - Nível Mestre (Habilidades Especiais)
 * Objetivo: Criar e sobrepor 3 áreas de efeito (Cone, Cruz, Octaedro) no tabuleiro 10x10.
 */

#define TAMANHO_TABULEIRO 10
#define TAMANHO_HABILIDADE 7 // Tamanho razoável (ex: 5x5 ou 7x7)
#define CENTRO_HABILIDADE (TAMANHO_HABILIDADE / 2) // Índice central (ex: 3 para 7x7)

#define SIMBOLO_AGUA 0
#define SIMBOLO_NAVIO 3
#define SIMBOLO_HABILIDADE 5

// Navios (Reutilizados do Nível Aventureiro)
#define NAVIO1_L 1 // Vertical
#define NAVIO1_C 1
#define NAVIO2_L 5 // Horizontal
#define NAVIO2_C 5
#define NAVIO3_L 7 // Diagonal Crescente (na prática, D- para caber)
#define NAVIO3_C 2
#define NAVIO4_L 3 // Diagonal Decrescente (na prática, D- para caber)
#define NAVIO4_C 6
#define TAMANHO_NAVIO 3

// Pontos de Origem das Habilidades (Centros no Tabuleiro 10x10)
#define ORIGEM_CONE_L 0 // Topo no ponto mais alto (0)
#define ORIGEM_CONE_C 5
#define ORIGEM_CRUZ_L 5
#define ORIGEM_CRUZ_C 2
#define ORIGEM_OCTAEDRO_L 7
#define ORIGEM_OCTAEDRO_C 7

// =========================================================
// FUNÇÕES DE CRIAÇÃO DAS HABILIDADES (Matrizes 7x7)
// =========================================================

void criar_cone(int matriz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    for (int l = 0; l < TAMANHO_HABILIDADE; l++) {
        for (int c = 0; c < TAMANHO_HABILIDADE; c++) {
            int dist_c = abs(c - CENTRO_HABILIDADE);
            
            if (l >= dist_c) {
                matriz[l][c] = 1; // Área afetada
            } else {
                matriz[l][c] = 0; // Área não afetada
            }
        }
    }
}

void criar_cruz(int matriz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    for (int l = 0; l < TAMANHO_HABILIDADE; l++) {
        for (int c = 0; c < TAMANHO_HABILIDADE; c++) {
            if (l == CENTRO_HABILIDADE || c == CENTRO_HABILIDADE) {
                matriz[l][c] = 1; // Área afetada
            } else {
                matriz[l][c] = 0; // Área não afetada
            }
        }
    }
}

void criar_octaedro(int matriz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    for (int l = 0; l < TAMANHO_HABILIDADE; l++) {
        for (int c = 0; c < TAMANHO_HABILIDADE; c++) {
            int dist_manhattan = abs(l - CENTRO_HABILIDADE) + abs(c - CENTRO_HABILIDADE);
            
            if (dist_manhattan <= CENTRO_HABILIDADE) {
                matriz[l][c] = 1; // Área afetada
            } else {
                matriz[l][c] = 0; // Área não afetada
            }
        }
    }
}

// =========================================================
// FUNÇÕES DE INTEGRAÇÃO (Sobrepor Habilidade)
// =========================================================

void integrar_habilidade(int tab[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                        int habilidade[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE],
                        int l_orig, int c_orig) {
    
    for (int l = 0; l < TAMANHO_HABILIDADE; l++) { 
        for (int c = 0; c < TAMANHO_HABILIDADE; c++) { 
            
            int l_tab = l_orig + (l - CENTRO_HABILIDADE);
            int c_tab = c_orig + (c - CENTRO_HABILIDADE);

            // Verifica se a posição está dentro dos limites do tabuleiro 10x10
            if (l_tab >= 0 && l_tab < TAMANHO_TABULEIRO &&
                c_tab >= 0 && c_tab < TAMANHO_TABULEIRO) {
                
                if (habilidade[l][c] == 1) {
                    // Marca com 5, sem substituir navios (3)
                    if (tab[l_tab][c_tab] != SIMBOLO_NAVIO) {
                        tab[l_tab][c_tab] = SIMBOLO_HABILIDADE;
                    }
                }
            }
        }
    }
}

// =========================================================
// FUNÇÕES DE INICIALIZAÇÃO E EXIBIÇÃO
// =========================================================

void inicializar_navios(int tab[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    // Navio 1: Vertical (1,1)
    for(int i=0; i<TAMANHO_NAVIO; i++) tab[NAVIO1_L + i][NAVIO1_C] = SIMBOLO_NAVIO;
    // Navio 2: Horizontal (5,5)
    for(int i=0; i<TAMANHO_NAVIO; i++) tab[NAVIO2_L][NAVIO2_C + i] = SIMBOLO_NAVIO;
    // Navio 3: Diagonal Crescente (7,2)
    for(int i=0; i<TAMANHO_NAVIO; i++) tab[NAVIO3_L - i][NAVIO3_C + i] = SIMBOLO_NAVIO;
    // Navio 4: Diagonal Decrescente (3,6)
    for(int i=0; i<TAMANHO_NAVIO; i++) tab[NAVIO4_L - i][NAVIO4_C + i] = SIMBOLO_NAVIO;
}

/**
 * @brief Exibe o tabuleiro com todos os elementos (Água, Navios, Habilidades).
 */
void exibir_tabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("--- Batalha Naval: TABULEIRO FINAL (NIVEL MESTRE) ---\n\n");
    
    // Imprime as coordenadas da coluna (0 a 9)
    printf("   0 1 2 3 4 5 6 7 8 9\n");
    printf("  +---------------------\n");

    // Loop externo corrigido: 'for'
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%d |", i); 
        
        // Loop interno corrigido: 'for'
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            if (tabuleiro[i][j] == SIMBOLO_AGUA) {
                printf(" ~"); // Água
            } else if (tabuleiro[i][j] == SIMBOLO_NAVIO) {
                printf(" N"); // Navio
            } else if (tabuleiro[i][j] == SIMBOLO_HABILIDADE) {
                printf(" X"); // Área de Habilidade
            } else {
                 printf(" %d", tabuleiro[i][j]); 
            }
        }
        printf(" \n");
    }
    printf("\nLegenda: ~ = Água (0), N = Navio (3), X = Área de Habilidade (5)\n");
    printf("Habilidades (7x7) centradas em: Cone(0,5), Cruz(5,2), Octaedro(7,7)\n");
}

// =========================================================
// FUNÇÃO PRINCIPAL
// =========================================================

int main() {
    int cone[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int cruz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int octaedro[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];

    // Inicializa Tabuleiro com Água
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = SIMBOLO_AGUA;
        }
    }
    
    // Posiciona os Navios
    inicializar_navios(tabuleiro);

    // Cria as Matrizes de Habilidade
    criar_cone(cone);
    criar_cruz(cruz);
    criar_octaedro(octaedro);

    // Integra as Habilidades ao Tabuleiro 10x10
    integrar_habilidade(tabuleiro, cone, ORIGEM_CONE_L, ORIGEM_CONE_C);
    integrar_habilidade(tabuleiro, cruz, ORIGEM_CRUZ_L, ORIGEM_CRUZ_C);
    integrar_habilidade(tabuleiro, octaedro, ORIGEM_OCTAEDRO_L, ORIGEM_OCTAEDRO_C);

    // Exibe o Tabuleiro Final
    exibir_tabuleiro(tabuleiro);

    return 0;
}