🛳️ Batalha Naval – Projeto Completo (Nível Novato → Mestre)

Este repositório contém a evolução completa de um projeto de Batalha Naval em linguagem C, desenvolvido em três níveis de complexidade: Novato, Intermediário e Mestre.
Cada fase adiciona novos conceitos, estruturas, validações e recursos visuais no tabuleiro.

📖 Sobre o Projeto

Este projeto implementa um jogo Batalha Naval simplificado, com foco em:

Uso de matrizes bidimensionais

Estruturas de repetição (for, while)

Condicionais (if, else)

Validação de coordenadas

Impressão formatada de tabuleiro

Simulação de habilidades especiais com áreas de efeito

Construção dinâmica de padrões geométricos (cone, cruz e octaedro)

O objetivo é exercitar lógica de programação, manipulação de matrizes e organização de código.

🚀 Níveis do Projeto
🟩 1. Nível Novato – Tabuleiro e Navios Lineares

No primeiro nível, o objetivo é:

✔️ Criar um tabuleiro 10×10

Representado por uma matriz preenchida com 0 (água).

✔️ Posicionar 2 navios lineares

Um horizontal

Um vertical

Representados pelo valor 3

Tamanho fixo: 3 células

✔️ Exibir o tabuleiro

Utilizando loops aninhados e printf.

🎯 Habilidades desenvolvidas:

Matrizes 2D

Loops aninhados

Validação simples de limites

🟦 2. Nível Intermediário – Navios Diagonais

Neste nível, o tabuleiro é estendido com mais complexidade:

✔️ Quatro navios:

2 lineares (horizontal/vertical)

2 diagonais:

🡺↘ inclinada para a direita

🡺↙ inclinada para a esquerda

✔️ Regras aplicadas:

Tamanho fixo dos navios: 3 células

Navios não podem se sobrepor

A matriz continua sendo 10×10

Navios diagonal são representados com 3

O código deve validar:

limites do tabuleiro

sobreposições

🎯 Habilidades desenvolvidas:

Condicionais mais complexas

Manipulação de índices simultâneos (linha e coluna)

Garantir integridade do tabuleiro

🟥 3. Nível Mestre – Habilidades Especiais e Áreas de Efeito

Aqui o projeto se torna mais avançado e adiciona elementos táticos:

✔️ Implementação de três matrizes de habilidade (7×7):
🔸 Cone

Origem no topo da matriz

Expansão para baixo

Criado com base em diferenças de colunas vs. linha atual

✝️ Cruz

Linha e coluna centrais ativadas

Origem no centro da matriz

🔷 Octaedro (losango)

Baseado na distância de Manhattan

Representa a vista frontal de um octaedro

Todas as matrizes usam:

0 = fora da área de efeito
1 = dentro da área de efeito

✔️ Posicionamento das habilidades no tabuleiro

Cada habilidade é aplicada no tabuleiro como uma sobreposição, centrada em um ponto definido no código.

✔️ Representação gráfica
Valor	Representa
0	Água
3	Navio
5	Área afetada por habilidades
✔️ Regras da sobreposição

As habilidades não substituem navios, mas visualmente têm prioridade na exibição.

Sobreposição é validada para não ultrapassar limites da matriz 10×10.

🎯 Habilidades desenvolvidas:

Geometria em matrizes

Distância de Manhattan

Sobreposição com validação de limites

Desenho de padrões usando loops e condicionais

Código modular com múltiplas funções

🛠️ Como Compilar

Qualquer nível pode ser compilado com:

gcc main.c -o batalha
./batalha

📌 Tecnologias Utilizadas

Linguagem C

Matrizes 2D

Estruturas de repetição

Condicionais

Modularização de código

Impressão formatada