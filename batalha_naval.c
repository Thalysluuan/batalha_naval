#include <stdio.h>

#define TAB_SIZE 10
#define NAV_SIZE 3
#define HABIL_SIZE 5

// Função para inicializar tabuleiro com 0 (água)
void inicializaTabuleiro(int tab[TAB_SIZE][TAB_SIZE]) {
    for (int i = 0; i < TAB_SIZE; i++)
        for (int j = 0; j < TAB_SIZE; j++)
            tab[i][j] = 0;
}

// Função para posicionar um navio horizontal (marca com 3)
void posicionaNavioHorizontal(int tab[TAB_SIZE][TAB_SIZE], int linha, int coluna, int tamanho) {
    for (int c = coluna; c < coluna + tamanho; c++) {
        if (c < TAB_SIZE) {
            tab[linha][c] = 3;
        }
    }
}

// Função para posicionar um navio vertical (marca com 3)
void posicionaNavioVertical(int tab[TAB_SIZE][TAB_SIZE], int linha, int coluna, int tamanho) {
    for (int l = linha; l < linha + tamanho; l++) {
        if (l < TAB_SIZE) {
            tab[l][coluna] = 3;
        }
    }
}

// Função que cria matriz da habilidade Cone (5x5)
// Um "cone" apontando para baixo, com o topo na linha 0 do 5x5, expandindo para base
void criaHabilidadeCone(int hab[HABIL_SIZE][HABIL_SIZE]) {
    // Zera toda a matriz
    for (int i = 0; i < HABIL_SIZE; i++) {
        for (int j = 0; j < HABIL_SIZE; j++) {
            hab[i][j] = 0;
        }
    }

    // Define o cone:
    // Linha 0: só o centro (posição 2)
    hab[0][2] = 1;
    // Linha 1: posições 1,2,3
    for (int j = 1; j <= 3; j++) hab[1][j] = 1;
    // Linha 2: posições 0 a 4
    for (int j = 0; j < HABIL_SIZE; j++) hab[2][j] = 1;
    // Linha 3: posições 1,2,3
    for (int j = 1; j <= 3; j++) hab[3][j] = 1;
    // Linha 4: só o centro (posição 2)
    hab[4][2] = 1;
}

// Função que cria matriz da habilidade Cruz (5x5)
void criaHabilidadeCruz(int hab[HABIL_SIZE][HABIL_SIZE]) {
    // Zera matriz
    for (int i = 0; i < HABIL_SIZE; i++)
        for (int j = 0; j < HABIL_SIZE; j++)
            hab[i][j] = 0;

    // Define cruz: linha do meio e coluna do meio são 1
    int meio = HABIL_SIZE / 2;
    for (int i = 0; i < HABIL_SIZE; i++) {
        hab[meio][i] = 1;  // linha do meio toda 1
        hab[i][meio] = 1;  // coluna do meio toda 1
    }
}

// Função que cria matriz da habilidade Octaedro (5x5)
// Um losango com o ponto de origem no centro
void criaHabilidadeOctaedro(int hab[HABIL_SIZE][HABIL_SIZE]) {
    // Zera matriz
    for (int i = 0; i < HABIL_SIZE; i++)
        for (int j = 0; j < HABIL_SIZE; j++)
            hab[i][j] = 0;

    int meio = HABIL_SIZE / 2;

    // Usamos a distância manhattan para desenhar um losango
    for (int i = 0; i < HABIL_SIZE; i++) {
        for (int j = 0; j < HABIL_SIZE; j++) {
            int dist = abs(i - meio) + abs(j - meio);
            if (dist <= meio) {
                hab[i][j] = 1;
            }
        }
    }
}

// Função para sobrepor a matriz de habilidade ao tabuleiro, centrada na origem dada
// Marca com 5 as posições afetadas que não sejam navios (3)
void sobreporHabilidade(int tab[TAB_SIZE][TAB_SIZE], int hab[HABIL_SIZE][HABIL_SIZE], int origemLinha, int origemColuna) {
    int meio = HABIL_SIZE / 2;

    for (int i = 0; i < HABIL_SIZE; i++) {
        for (int j = 0; j < HABIL_SIZE; j++) {
            // Calcula posição no tabuleiro relativa ao ponto origem
            int tabLinha = origemLinha - meio + i;
            int tabColuna = origemColuna - meio + j;

            // Verifica se está dentro do tabuleiro
            if (tabLinha >= 0 && tabLinha < TAB_SIZE && tabColuna >= 0 && tabColuna < TAB_SIZE) {
                if (hab[i][j] == 1) {
                    // Marca somente se não for navio (3)
                    if (tab[tabLinha][tabColuna] != 3) {
                        tab[tabLinha][tabColuna] = 5;
                    }
                }
            }
        }
    }
}

// Função que imprime o tabuleiro com representação amigável
void imprimeTabuleiro(int tab[TAB_SIZE][TAB_SIZE]) {
    printf("Tabuleiro (0=água, 3=navio, 5=area de habilidade):\n\n");
    for (int i = 0; i < TAB_SIZE; i++) {
        for (int j = 0; j < TAB_SIZE; j++) {
            if (tab[i][j] == 0)
                printf("~ ");  // Água
            else if (tab[i][j] == 3)
                printf("N ");  // Navio
            else if (tab[i][j] == 5)
                printf("* ");  // Área afetada pela habilidade
            else
                printf("? ");  // Caso inesperado
        }
        printf("\n");
    }
}

int main() {
    int tabuleiro[TAB_SIZE][TAB_SIZE];
    inicializaTabuleiro(tabuleiro);

    // Posiciona 2 navios para teste
    posicionaNavioHorizontal(tabuleiro, 2, 3, NAV_SIZE);
    posicionaNavioVertical(tabuleiro, 5, 7, NAV_SIZE);

    // Matrizes para habilidades
    int cone[HABIL_SIZE][HABIL_SIZE];
    int cruz[HABIL_SIZE][HABIL_SIZE];
    int octaedro[HABIL_SIZE][HABIL_SIZE];

    // Cria as matrizes de habilidade
    criaHabilidadeCone(cone);
    criaHabilidadeCruz(cruz);
    criaHabilidadeOctaedro(octaedro);

    // Origem de cada habilidade no tabuleiro
    int origemConeLinha = 1, origemConeColuna = 4;
    int origemCruzLinha = 6, origemCruzColuna = 7;
    int origemOctaedroLinha = 8, origemOctaedroColuna = 2;

    // Sobrepõe as habilidades no tabuleiro
    sobreporHabilidade(tabuleiro, cone, origemConeLinha, origemConeColuna);
    sobreporHabilidade(tabuleiro, cruz, origemCruzLinha, origemCruzColuna);
    sobreporHabilidade(tabuleiro, octaedro, origemOctaedroLinha, origemOctaedroColuna);

    // Imprime o tabuleiro final
    imprimeTabuleiro(tabuleiro);

    return 0;
}
