#include <stdio.h>

#define TAM 10
#define NAVIO 3
#define TAM_NAVIO 3

// ------------------------------------------------------
// Verifica navio linear
// ------------------------------------------------------
int podeColocarLinear(int tab[TAM][TAM], int lin, int col, int horizontal) {
    for (int i = 0; i < TAM_NAVIO; i++) {
        int r = horizontal ? lin : lin + i;
        int c = horizontal ? col + i : col;

        if (r >= TAM || c >= TAM) return 0;
        if (tab[r][c] != 0) return 0;
    }
    return 1;
}

void colocarLinear(int tab[TAM][TAM], int lin, int col, int horizontal) {
    for (int i = 0; i < TAM_NAVIO; i++) {
        int r = horizontal ? lin : lin + i;
        int c = horizontal ? col + i : col;
        tab[r][c] = NAVIO;
    }
}

// ------------------------------------------------------
// Verifica navio diagonal
// tipo = 0 → diagonal ↘
// tipo = 1 → diagonal ↙
// ------------------------------------------------------
int podeColocarDiagonal(int tab[TAM][TAM], int lin, int col, int tipo) {
    for (int i = 0; i < TAM_NAVIO; i++) {
        int r = lin + i;
        int c = (tipo == 0) ? col + i : col - i;

        if (r >= TAM || c < 0 || c >= TAM) return 0;
        if (tab[r][c] != 0) return 0;
    }
    return 1;
}

void colocarDiagonal(int tab[TAM][TAM], int lin, int col, int tipo) {
    for (int i = 0; i < TAM_NAVIO; i++) {
        int r = lin + i;
        int c = (tipo == 0) ? col + i : col - i;
        tab[r][c] = NAVIO;
    }
}

// ------------------------------------------------------
// Imprimir tabuleiro
// ------------------------------------------------------
void imprimirTabuleiro(int tab[TAM][TAM]) {
    printf("\n===== TABULEIRO =====\n\n");
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            printf("%d ", tab[i][j]);
        }
        printf("\n");
    }
}

// ------------------------------------------------------
// PROGRAMA PRINCIPAL (CORRIGIDO)
// ------------------------------------------------------
int main() {
    int tabuleiro[TAM][TAM] = {0};

    // -----------------------------
    // NAVIOS LINEARES (válidos)
    // -----------------------------
    int H_lin = 1, H_col = 1;  // horizontal → 1,1   1,2   1,3
    int V_lin = 4, V_col = 7;  // vertical   → 4,7   5,7   6,7

    colocarLinear(tabuleiro, H_lin, H_col, 1);
    colocarLinear(tabuleiro, V_lin, V_col, 0);

    // -----------------------------
    // NAVIOS DIAGONAIS (AJUSTADOS)
    // NENHUMA SOBREPOSIÇÃO
    // -----------------------------
    int D1_lin = 6, D1_col = 1; // ↘ → (6,1), (7,2), (8,3)
    int D2_lin = 1, D2_col = 8; // ↙ → (1,8), (2,7), (3,6)

    // garantia validada
    colocarDiagonal(tabuleiro, D1_lin, D1_col, 0);
    colocarDiagonal(tabuleiro, D2_lin, D2_col, 1);

    // -----------------------------
    // Exibir tabuleiro final
    // -----------------------------
    imprimirTabuleiro(tabuleiro);

    return 0;
}
