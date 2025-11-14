#include <stdio.h>

#define TAM 10         // tamanho do tabuleiro
#define NAVIO 3        // valor que representa navio no tabuleiro
#define HABIL 5        // valor que representa área afetada (apenas para exibição)
#define SK 7           // tamanho das matrizes de habilidade (SK x SK)
#define MID (SK/2)     // centro da matriz de habilidade (3 para SK=7)

// Funções auxiliares (protótipos)
void inicializarTabuleiro(int tab[TAM][TAM]);
void posicionarNavios(int tab[TAM][TAM]);
void construirHabilidades(int cone[SK][SK], int cruz[SK][SK], int octa[SK][SK]);
void aplicarHabilidadeAoTabuleiro(int overlay[TAM][TAM], int skill[SK][SK], int origemLin, int origemCol);
void imprimirTabuleiroComHabilidades(int tab[TAM][TAM], int overlay[TAM][TAM]);

int main() {
    int tabuleiro[TAM][TAM];
    int overlay[TAM][TAM]; // marca posições afetadas pelas habilidades (0/1)

    // Matrizes de habilidade (0 ou 1)
    int cone[SK][SK];
    int cruz[SK][SK];
    int octa[SK][SK];

    // 1) Inicializa tabuleiro e overlay
    inicializarTabuleiro(tabuleiro);
    inicializarTabuleiro(overlay); // usa mesma função (0s)

    // 2) Posiciona navios previamente (coordenadas fixas, validadas manualmente)
    posicionarNavios(tabuleiro);

    // 3) Construir dinamicamente as matrizes de habilidade
    construirHabilidades(cone, cruz, octa);

    // 4) Definir pontos de origem no tabuleiro para cada habilidade
    // As origens estão em coordenadas (linha, coluna).
    // Nota: as coordenadas são escolhidas para que a habilidade caiba razoavelmente no tabuleiro.
    int origemConeLin = 2, origemConeCol = 2;   // Ex.: cone apontando para baixo a partir de (2,2)
    int origemCruzLin = 5, origemCruzCol = 5;   // Ex.: cruz centrada em (5,5)
    int origemOctaLin = 7, origemOctaCol = 2;   // Ex.: octaedro (losango) centrado em (7,2)

    // 5) Aplicar habilidades ao overlay (não alteramos tabuleiro original para preservar navios)
    aplicarHabilidadeAoTabuleiro(overlay, cone, origemConeLin, origemConeCol);
    aplicarHabilidadeAoTabuleiro(overlay, cruz, origemCruzLin, origemCruzCol);
    aplicarHabilidadeAoTabuleiro(overlay, octa, origemOctaLin, origemOctaCol);

    // 6) Imprimir tabuleiro com as áreas afetadas (habilidade tem prioridade visual)
    imprimirTabuleiroComHabilidades(tabuleiro, overlay);

    return 0;
}

/* --------------------------------------------------------
   Inicializa uma matriz TAM x TAM com zeros
   -------------------------------------------------------- */
void inicializarTabuleiro(int tab[TAM][TAM]) {
    for (int i = 0; i < TAM; i++)
        for (int j = 0; j < TAM; j++)
            tab[i][j] = 0;
}

/* --------------------------------------------------------
   Posiciona alguns navios fixos no tabuleiro.
   Dois lineares (horizontal e vertical) e dois diagonais.
   (As posições foram escolhidas para evitar sobreposição
   e garantir boa visualização das habilidades)
   -------------------------------------------------------- */
void posicionarNavios(int tab[TAM][TAM]) {
    // Navio horizontal (linha 1, col 1..3)
    int h_lin = 1, h_col = 1;
    for (int i = 0; i < 3; i++) tab[h_lin][h_col + i] = NAVIO;

    // Navio vertical (col 7, lin 4..6)
    int v_lin = 4, v_col = 7;
    for (int i = 0; i < 3; i++) tab[v_lin + i][v_col] = NAVIO;

    // Navio diagonal ↘ (6,1),(7,2),(8,3)
    int d1_lin = 6, d1_col = 1;
    for (int i = 0; i < 3; i++) tab[d1_lin + i][d1_col + i] = NAVIO;

    // Navio diagonal ↙ (1,8),(2,7),(3,6)
    int d2_lin = 1, d2_col = 8;
    for (int i = 0; i < 3; i++) tab[d2_lin + i][d2_col - i] = NAVIO;
}

/* --------------------------------------------------------
   Constrói dinamicamente as matrizes de habilidade:
   - cone[SK][SK]: topo no meio da primeira linha; expande para baixo
       condição: abs(col - MID) <= row  --> marca 1
   - cruz[SK][SK]: linha central e coluna central = 1
       condição: row == MID || col == MID
   - octa/losango[SK][SK]: |row - MID| + |col - MID| <= MID
       condição de Manhattan distance
   Uso de loops aninhados e condicionais conforme pedido.
   -------------------------------------------------------- */
void construirHabilidades(int cone[SK][SK], int cruz[SK][SK], int octa[SK][SK]) {
    for (int r = 0; r < SK; r++) {
        for (int c = 0; c < SK; c++) {
            // Inicializa
            cone[r][c] = 0;
            cruz[r][c] = 0;
            octa[r][c] = 0;

            // CONE (ponto de origem no topo, centro da linha 0)
            // condição: coluna dentro do "cone" definido pela linha r
            // em r=0 apenas mid, em r cresce o intervalo
            if ( (c >= MID - r) && (c <= MID + r) ) {
                // Garante que a forma seja "triangular" (apenas linhas r>=0)
                cone[r][c] = 1;
            }

            // CRUZ (linha e coluna do meio)
            if (r == MID || c == MID) {
                cruz[r][c] = 1;
            }

            // OCTAEDRO (vistão frontal -> losango / diamante)
            // Usa distância de Manhattan do centro
            int manh = (r > MID ? r - MID : MID - r) + (c > MID ? c - MID : MID - c);
            if (manh <= MID) {
                octa[r][c] = 1;
            }
        }
    }

    // Observação: as matrizes acima têm tamanho SK x SK (ex.: 7x7).
    // Elas foram geradas com condicionais dentro dos loops aninhados.
}

/* --------------------------------------------------------
   Sobrepõe a matriz de habilidade 'skill' (SK x SK) ao tabuleiro,
   centrando a skill em (origemLin, origemCol).
   Marca posições no overlay (0/1) sem alterar o tabuleiro original.
   Verifica limites do tabuleiro para não escrever fora.
   -------------------------------------------------------- */
void aplicarHabilidadeAoTabuleiro(int overlay[TAM][TAM], int skill[SK][SK], int origemLin, int origemCol) {
    for (int r = 0; r < SK; r++) {
        for (int c = 0; c < SK; c++) {
            if (skill[r][c] != 1) continue; // só aplicar células ativas

            // Mapeia coordenadas da skill para o tabuleiro centralizando no ponto de origem
            int tabR = origemLin - MID + r;
            int tabC = origemCol - MID + c;

            // Validação de limites simplificada (não aplica fora do tabuleiro)
            if (tabR < 0 || tabR >= TAM || tabC < 0 || tabC >= TAM) continue;

            // Marca overlay (1 = afetado). Se já houver 1, mantém 1 (sobreposição múltipla).
            overlay[tabR][tabC] = 1;
        }
    }
}

/* --------------------------------------------------------
   Imprime o tabuleiro levando em conta o overlay de habilidades.
   - Se overlay == 1 -> imprime HABIL (5)
   - else imprime valor do tabuleiro (0 ou 3)
   Exibição limpa com separação por espaços.
   -------------------------------------------------------- */
void imprimirTabuleiroComHabilidades(int tab[TAM][TAM], int overlay[TAM][TAM]) {
    printf("\n===== TABULEIRO COM HABILIDADES =====\n\n");
    printf("Legenda: 0=agua  3=navio  5=area_afetada\n\n");

    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (overlay[i][j]) {
                // habilidade tem prioridade visual
                printf("%d ", HABIL);
            } else {
                printf("%d ", tab[i][j]);
            }
        }
        printf("\n");
    }
}
