#include <stdio.h>

#define TAM 10      // Tamanho fixo do tabuleiro (10x10)
#define NAVIO 3     // Valor que representa navio no tabuleiro
#define TAM_NAV 3   // Tamanho de cada navio

int main() {

    // -----------------------------
    // 1. DECLARAÇÃO DO TABULEIRO
    // -----------------------------
    int tabuleiro[TAM][TAM];

    // Inicializa todas as posições com 0 (água)
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            tabuleiro[i][j] = 0;
        }
    }

    // -----------------------------
    // 2. NAVIOS (vetores unidimensionais)
    // -----------------------------
    int navio1[TAM_NAV] = {NAVIO, NAVIO, NAVIO};   // Navio horizontal
    int navio2[TAM_NAV] = {NAVIO, NAVIO, NAVIO};   // Navio vertical

    // Coordenadas iniciais definidas diretamente no código
    // (pode alterar para testar)
    int l1 = 2, c1 = 3;  // Navio 1 (horizontal)
    int l2 = 5, c2 = 6;  // Navio 2 (vertical)

    // -----------------------------
    // 3. VALIDAÇÃO DOS NAVIOS
    // -----------------------------

    // Validação do navio horizontal
    if (c1 + TAM_NAV > TAM) {
        printf("Erro: Navio horizontal ultrapassa o limite do tabuleiro.\n");
        return 1;
    }

    // Validação do navio vertical
    if (l2 + TAM_NAV > TAM) {
        printf("Erro: Navio vertical ultrapassa o limite do tabuleiro.\n");
        return 1;
    }

    // Validação de sobreposição
    for (int i = 0; i < TAM_NAV; i++) {
        // Posições finais do navio 1 e navio 2
        int h_l = l1;
        int h_c = c1 + i;
        int v_l = l2 + i;
        int v_c = c2;

        if (h_l == v_l && h_c == v_c) {
            printf("Erro: Os navios se sobrepõem!\n");
            return 1;
        }
    }

    // -----------------------------
    // 4. POSICIONAR NAVIO 1 (Horizontal)
    // -----------------------------
    for (int i = 0; i < TAM_NAV; i++) {
        tabuleiro[l1][c1 + i] = navio1[i];
    }

    // -----------------------------
    // 5. POSICIONAR NAVIO 2 (Vertical)
    // -----------------------------
    for (int i = 0; i < TAM_NAV; i++) {
        tabuleiro[l2 + i][c2] = navio2[i];
    }

    // -----------------------------
    // 6. EXIBIR TABULEIRO
    // -----------------------------
    printf("\n===== TABULEIRO BATALHA NAVAL =====\n\n");
    
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    return 0;
}
