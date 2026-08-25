/*
 * ast_walk.c — Percorrimento da AST: esboço para completar
 *
 * INF01083 — Linguagens de Programação II / Compiladores — 2026/1
 * UFRGS / INF — Prof. Nicolas Maillard
 *
 * Este arquivo contém um exemplo de função que percorre recursivamente
 * a AST para coletar estatísticas. Ele está INTENCIONALMENTE INCOMPLETO:
 * a função ast_count_nodes() compila e executa, mas não produz resultados
 * corretos ainda. O procedimento ast_count_leaves() está totalmente
 * esqueleto (retorna sempre 0).
 */

#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

/* -----------------------------------------------------------------------
 * (E) ast_count_nodes — conta o número total de nós da AST
 * ----------------------------------------------------------------------- */
int ast_count_nodes(const ast_node_t *node)
{
    if (node == NULL)
        return 0;

    int count = 1;  /* conta este nó */

    /* Percorre todos os filhos */
    for (int i = 0; i < AST_MAX_CHILDREN; i++)
        count += ast_count_nodes(node->children[i]);

    count += ast_count_nodes(node->next); 

    return count;
}

/* -----------------------------------------------------------------------
 * (F) ast_count_leaves — conta o número de folhas da AST
 * ----------------------------------------------------------------------- */
int ast_count_leaves(const ast_node_t *node)
{

    if (node == NULL)
        return 0;

    int count = 0;  /* inicia o contador */
    int isLeaf = 1; /* indica se é folha */

    /* Percorre todos os filhos */
    for (int i = 0; i < AST_MAX_CHILDREN; i++) {
        /* Verifica o filho existe, se exitir, não é folha */
        if(node->children[i] != NULL) {
            isLeaf = 0;
        }

        count += ast_count_leaves(node->children[i]);
    }
        

    /* Percorre o próximo do encademaneto */
    count += ast_count_leaves(node->next); 

    /* Verifica existe próximo, se exitir, não é folha */
     if(node->next != NULL)
            isLeaf = 0; 

    count += isLeaf;

    return count;
}

/* -----------------------------------------------------------------------
 * (G) ast_max_depth — retorna a profundidade máxima da AST
 * ----------------------------------------------------------------------- */
static int max(int a, int b) { return (a > b) ? a : b; }

int ast_max_depth(const ast_node_t *node)
{
    if (node == NULL)
        return -1;

    int maxDepth = 0;

    /* Percorre todos os filhos */
    for (int i = 0; i < AST_MAX_CHILDREN; i++)
        maxDepth = max(maxDepth, 1 + ast_max_depth(node->children[i])); 

    /* Percorre o próximo do encademaneto */
    maxDepth = max(maxDepth, ast_max_depth(node->next));

    return maxDepth;
}

/* -----------------------------------------------------------------------
 * main_walk — demonstra as funções acima após análise sintática
 *
 * Esta função deve ser chamada em main.c após a análise bem-sucedida.
 * ----------------------------------------------------------------------- */
void main_walk(const ast_node_t *root)
{
    if (root == NULL) {
        printf("[WALK] AST vazia — nada a percorrer.\n");
        return;
    }

    printf("\n=== Estatísticas da AST ===\n");
    printf("  Nós totais  : %d\n", ast_count_nodes(root));
    printf("  Folhas      : %d\n", ast_count_leaves(root));
    printf("  Profund. max: %d\n", ast_max_depth(root));
    printf("===========================\n\n");
}
