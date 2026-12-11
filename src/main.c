/* =====================================================================
 * TRABALHO DE MATEMÁTICA DISCRETA
 * Sistema de Operações com Conjuntos, Busca, Ordenação,
 * Relações Binárias e Funções
 *
 * Linguagem : C (padrão C99)
 * Versão    : 1.0.0
 * Compilação (a partir da pasta raiz do projeto):
 *     gcc -std=c99 -Wall -Wextra -pedantic src/main.c -o conjuntos
 * Execução  : ./conjuntos   (Ubuntu/Linux)   ou   .\conjuntos.exe   (Windows)
 *
 * Conceitos aplicados:
 *   - Conjuntos (sem repetição de elementos) e cardinalidade |A|
 *   - União, interseção, diferença e complementar em relação a U
 *   - Subconjunto (A ⊆ U)
 *   - Busca linear (sequencial)          -> O(n)
 *   - Ordenação Bubble Sort              -> O(n²)
 *   - Produto cartesiano A × B, relações binárias e funções
 *   - Funções injetoras, sobrejetoras e bijetoras
 * ===================================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>   /* Apenas para exibir acentos (UTF-8) no console do Windows */
#endif

/* ---------------------------------------------------------------------
 * CONSTANTES (limites de armazenamento)
 * ------------------------------------------------------------------- */
#define MAX_ELEMENTOS 50                     /* máximo de elementos cadastrados em A, B ou U */
#define MAX_RESULTADO (2 * MAX_ELEMENTOS)    /* a união pode ter até |A| + |B| elementos      */
#define MAX_PARES     (MAX_ELEMENTOS * MAX_ELEMENTOS) /* |A × B| máximo = 50 · 50           */
#define TAM_NOME      32                     /* tamanho do texto com o nome de um conjunto    */

/* Códigos das operações entre conjuntos (usados em várias partes do programa) */
#define OP_UNIAO      1
#define OP_INTERSECAO 2
#define OP_DIF_AB     3
#define OP_DIF_BA     4
#define OP_COMP_A     5
#define OP_COMP_B     6

/* ---------------------------------------------------------------------
 * ESTRUTURAS DE DADOS
 * ------------------------------------------------------------------- */

/* Um conjunto é guardado em um vetor (array) de inteiros.
 * - elementos[]: os valores do conjunto (nunca repetidos)
 * - tamanho    : quantidade de elementos, ou seja, a cardinalidade |C|
 * - cadastrado : 1 se o usuário já cadastrou o conjunto, 0 caso contrário */
typedef struct {
    int elementos[MAX_RESULTADO];
    int tamanho;
    int cadastrado;
} Conjunto;

/* Par ordenado (x, y) de uma relação binária R ⊆ A × B */
typedef struct {
    int origem;    /* x ∈ A */
    int destino;   /* y ∈ B */
} ParOrdenado;

/* ---------------------------------------------------------------------
 * PROTÓTIPOS DAS FUNÇÕES
 * ------------------------------------------------------------------- */
/* Leitura segura de dados */
void limparBuffer(void);
int  lerInteiro(const char *mensagem);
int  lerInteiroIntervalo(const char *mensagem, int minimo, int maximo);

/* Gerenciamento de conjuntos */
void inicializarConjunto(Conjunto *c);
int  adicionarElemento(Conjunto *c, int valor, int capacidade);
void cadastrarConjunto(Conjunto *c, const char *nome, int minimo);
void imprimirElementos(const Conjunto *c);
void exibirConjunto(const char *nome, const Conjunto *c);
int  verificarCadastro(const Conjunto *c, const char *nome);
int  ehSubconjunto(const Conjunto *sub, const Conjunto *universo, const char *nomeSub);

/* Operações com conjuntos */
void uniao(const Conjunto *a, const Conjunto *b, Conjunto *resultado);
void intersecao(const Conjunto *a, const Conjunto *b, Conjunto *resultado);
void diferenca(const Conjunto *a, const Conjunto *b, Conjunto *resultado);
void complementar(const Conjunto *universo, const Conjunto *a, Conjunto *resultado);
const char *descricaoOperacao(int op);
int  calcularOperacao(int op, const Conjunto *A, const Conjunto *B, const Conjunto *U,
                      Conjunto *resultado, char *nomeResultado);
void mostrarOperacao(int op, const Conjunto *A, const Conjunto *B, const Conjunto *U);

/* Busca */
int  buscaLinear(const Conjunto *c, int valor);
void buscarElemento(const Conjunto *A, const Conjunto *B);

/* Ordenação */
void bubbleSort(int v[], int n);
void ordenarEExibir(Conjunto *c, const char *nome);
void menuOrdenacao(Conjunto *A, Conjunto *B, Conjunto *U);

/* Relações binárias e funções */
void exibirProdutoCartesiano(const Conjunto *A, const Conjunto *B);
void exibirRelacao(const ParOrdenado r[], int qtd);
int  verificarRelacao(const ParOrdenado r[], int qtd, const Conjunto *A, const Conjunto *B);
void classificarFuncao(const ParOrdenado r[], int qtd, const Conjunto *A, const Conjunto *B);
void moduloRelacoes(const Conjunto *A, const Conjunto *B);

/* Menu */
void exibirMenu(void);

/* =====================================================================
 * LEITURA SEGURA DE DADOS
 * ===================================================================== */

/* Descarta o restante da linha digitada (até o ENTER).
 * Evita que caracteres inválidos fiquem "presos" no buffer do scanf. */
void limparBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* apenas descarta */
    }
}

/* Lê um número inteiro de forma segura.
 * - Se o usuário digitar letras ou símbolos, mostra erro e pede de novo.
 * - Se houver "lixo" após o número (ex.: "12abc"), a entrada é rejeitada.
 * - Se a entrada terminar (EOF), o programa é encerrado de forma limpa. */
int lerInteiro(const char *mensagem) {
    int valor, lidos, ch, sobrouLixo;

    while (1) {
        printf("%s", mensagem);
        lidos = scanf("%d", &valor);

        if (lidos == EOF) {                     /* fim da entrada (Ctrl+Z / Ctrl+D) */
            printf("\nEntrada encerrada. Programa finalizado.\n");
            exit(0);
        }

        if (lidos == 1) {
            /* Confere se o resto da linha contém apenas espaços */
            sobrouLixo = 0;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                if (ch != ' ' && ch != '\t' && ch != '\r') {
                    sobrouLixo = 1;
                }
            }
            if (!sobrouLixo) {
                return valor;                   /* leitura válida */
            }
        } else {
            limparBuffer();                     /* descarta o texto inválido */
        }
        printf("  [!] Entrada inválida. Digite apenas um número inteiro.\n");
    }
}

/* Lê um inteiro garantindo que esteja no intervalo [minimo, maximo]. */
int lerInteiroIntervalo(const char *mensagem, int minimo, int maximo) {
    int valor;
    while (1) {
        valor = lerInteiro(mensagem);
        if (valor >= minimo && valor <= maximo) {
            return valor;
        }
        printf("  [!] Valor fora do intervalo permitido (%d a %d).\n", minimo, maximo);
    }
}

/* =====================================================================
 * GERENCIAMENTO DE CONJUNTOS
 * ===================================================================== */

/* Deixa o conjunto vazio e marcado como "não cadastrado". */
void inicializarConjunto(Conjunto *c) {
    c->tamanho = 0;
    c->cadastrado = 0;
}

/* Insere 'valor' no conjunto, respeitando a definição de conjunto:
 * um elemento NÃO pode aparecer duas vezes.
 * Retorno:  1 = inserido | 0 = já existia (duplicado) | -1 = capacidade esgotada */
int adicionarElemento(Conjunto *c, int valor, int capacidade) {
    if (buscaLinear(c, valor) != -1) {
        return 0;                               /* duplicado: não insere */
    }
    if (c->tamanho >= capacidade) {
        return -1;                              /* vetor cheio */
    }
    c->elementos[c->tamanho] = valor;
    c->tamanho++;
    return 1;
}

/* Cadastra um conjunto lendo os elementos digitados pelo usuário.
 * 'minimo' define a menor quantidade aceita (0 permite o conjunto vazio). */
void cadastrarConjunto(Conjunto *c, const char *nome, int minimo) {
    char mensagem[64];
    int quantidade, valor, i;

    printf("\n--- CADASTRO DO CONJUNTO %s ---\n", nome);
    if (c->cadastrado) {
        printf("  (O conjunto %s atual será substituído.)\n", nome);
    }

    snprintf(mensagem, sizeof(mensagem),
             "Quantidade de elementos de %s (%d a %d): ", nome, minimo, MAX_ELEMENTOS);
    quantidade = lerInteiroIntervalo(mensagem, minimo, MAX_ELEMENTOS);

    inicializarConjunto(c);

    i = 0;
    while (i < quantidade) {
        snprintf(mensagem, sizeof(mensagem), "  Elemento %d de %d: ", i + 1, quantidade);
        valor = lerInteiro(mensagem);

        if (adicionarElemento(c, valor, MAX_ELEMENTOS) == 0) {
            /* Em um conjunto não há repetição: o usuário deve digitar outro valor */
            printf("  [!] O valor %d já pertence a %s. Informe um valor diferente.\n", valor, nome);
        } else {
            i++;
        }
    }

    c->cadastrado = 1;
    printf("Conjunto %s cadastrado com sucesso!\n", nome);
    exibirConjunto(nome, c);
}

/* Imprime apenas os elementos entre chaves. Ex.: {1, 2, 3} */
void imprimirElementos(const Conjunto *c) {
    int i;
    printf("{");
    for (i = 0; i < c->tamanho; i++) {
        printf("%d", c->elementos[i]);
        if (i < c->tamanho - 1) {
            printf(", ");
        }
    }
    printf("}");
}

/* Exibe o conjunto com seu nome e sua cardinalidade. Ex.: A = {1, 2}   |A| = 2 */
void exibirConjunto(const char *nome, const Conjunto *c) {
    printf("  %s = ", nome);
    if (!c->cadastrado) {
        printf("(ainda não cadastrado)\n");
        return;
    }
    imprimirElementos(c);
    if (c->tamanho == 0) {
        printf(" = ∅ (conjunto vazio)");
    }
    printf("   |%s| = %d\n", nome, c->tamanho);
}

/* Verifica se o conjunto já foi cadastrado; caso contrário, avisa o usuário. */
int verificarCadastro(const Conjunto *c, const char *nome) {
    if (!c->cadastrado) {
        if (strcmp(nome, "U") == 0) {
            printf("  [!] O conjunto universo U ainda não foi definido (use a opção 8).\n");
        } else {
            printf("  [!] O conjunto %s ainda não foi cadastrado (use a opção %d).\n",
                   nome, strcmp(nome, "A") == 0 ? 1 : 2);
        }
        return 0;
    }
    return 1;
}

/* Verifica se sub ⊆ universo, isto é, se TODO elemento de 'sub' pertence ao universo.
 * Lista os elementos que violam a condição. Retorna 1 (é subconjunto) ou 0. */
int ehSubconjunto(const Conjunto *sub, const Conjunto *universo, const char *nomeSub) {
    int i, valido = 1;
    for (i = 0; i < sub->tamanho; i++) {
        if (buscaLinear(universo, sub->elementos[i]) == -1) {
            printf("  [!] %d ∈ %s, mas %d ∉ U.\n", sub->elementos[i], nomeSub, sub->elementos[i]);
            valido = 0;
        }
    }
    return valido;
}

/* =====================================================================
 * OPERAÇÕES COM CONJUNTOS
 * Todas usam adicionarElemento(), que impede duplicações no resultado.
 * ===================================================================== */

/* UNIÃO: A ∪ B = { x | x ∈ A  ou  x ∈ B }
 * Copia todos os elementos de A e depois os de B (repetidos são ignorados). */
void uniao(const Conjunto *a, const Conjunto *b, Conjunto *resultado) {
    int i;
    inicializarConjunto(resultado);
    resultado->cadastrado = 1;
    for (i = 0; i < a->tamanho; i++) {
        adicionarElemento(resultado, a->elementos[i], MAX_RESULTADO);
    }
    for (i = 0; i < b->tamanho; i++) {
        adicionarElemento(resultado, b->elementos[i], MAX_RESULTADO);
    }
}

/* INTERSEÇÃO: A ∩ B = { x | x ∈ A  e  x ∈ B }
 * Percorre A e mantém apenas os elementos que também são encontrados em B. */
void intersecao(const Conjunto *a, const Conjunto *b, Conjunto *resultado) {
    int i;
    inicializarConjunto(resultado);
    resultado->cadastrado = 1;
    for (i = 0; i < a->tamanho; i++) {
        if (buscaLinear(b, a->elementos[i]) != -1) {
            adicionarElemento(resultado, a->elementos[i], MAX_RESULTADO);
        }
    }
}

/* DIFERENÇA: A - B = { x | x ∈ A  e  x ∉ B }
 * Percorre A e mantém apenas os elementos que NÃO estão em B.
 * Para calcular B - A, basta chamar diferenca(B, A, resultado). */
void diferenca(const Conjunto *a, const Conjunto *b, Conjunto *resultado) {
    int i;
    inicializarConjunto(resultado);
    resultado->cadastrado = 1;
    for (i = 0; i < a->tamanho; i++) {
        if (buscaLinear(b, a->elementos[i]) == -1) {
            adicionarElemento(resultado, a->elementos[i], MAX_RESULTADO);
        }
    }
}

/* COMPLEMENTAR: A' = U - A = { x | x ∈ U  e  x ∉ A }
 * É uma diferença em que o primeiro conjunto é o universo.
 * Pré-condição (verificada antes da chamada): A ⊆ U. */
void complementar(const Conjunto *universo, const Conjunto *a, Conjunto *resultado) {
    diferenca(universo, a, resultado);
}

/* Texto explicativo de cada operação (usado nos títulos). */
const char *descricaoOperacao(int op) {
    switch (op) {
        case OP_UNIAO:      return "UNIÃO  A ∪ B = { x | x ∈ A ou x ∈ B }";
        case OP_INTERSECAO: return "INTERSEÇÃO  A ∩ B = { x | x ∈ A e x ∈ B }";
        case OP_DIF_AB:     return "DIFERENÇA  A - B = { x | x ∈ A e x ∉ B }";
        case OP_DIF_BA:     return "DIFERENÇA  B - A = { x | x ∈ B e x ∉ A }";
        case OP_COMP_A:     return "COMPLEMENTAR DE A  A' = U - A = { x | x ∈ U e x ∉ A }";
        case OP_COMP_B:     return "COMPLEMENTAR DE B  B' = U - B = { x | x ∈ U e x ∉ B }";
        default:            return "OPERAÇÃO DESCONHECIDA";
    }
}

/* Verifica os pré-requisitos e calcula a operação 'op'.
 * Retorna 1 se o cálculo foi feito, ou 0 se faltou algum pré-requisito.
 * O nome do resultado (ex.: "A ∪ B") é gravado em 'nomeResultado'. */
int calcularOperacao(int op, const Conjunto *A, const Conjunto *B, const Conjunto *U,
                     Conjunto *resultado, char *nomeResultado) {
    switch (op) {
        case OP_UNIAO:
        case OP_INTERSECAO:
        case OP_DIF_AB:
        case OP_DIF_BA: {
            /* As quatro operações binárias exigem A e B cadastrados */
            int okA = verificarCadastro(A, "A");
            int okB = verificarCadastro(B, "B");
            if (!okA || !okB) {
                return 0;
            }
            if (op == OP_UNIAO)      { uniao(A, B, resultado);      strcpy(nomeResultado, "A ∪ B"); }
            if (op == OP_INTERSECAO) { intersecao(A, B, resultado); strcpy(nomeResultado, "A ∩ B"); }
            if (op == OP_DIF_AB)     { diferenca(A, B, resultado);  strcpy(nomeResultado, "A - B"); }
            if (op == OP_DIF_BA)     { diferenca(B, A, resultado);  strcpy(nomeResultado, "B - A"); }
            return 1;
        }
        case OP_COMP_A:
        case OP_COMP_B: {
            const Conjunto *X = (op == OP_COMP_A) ? A : B;
            const char *nomeX = (op == OP_COMP_A) ? "A" : "B";
            int okU = verificarCadastro(U, "U");
            int okX = verificarCadastro(X, nomeX);
            if (!okU || !okX) {
                return 0;
            }
            /* O complementar só faz sentido se X ⊆ U */
            if (!ehSubconjunto(X, U, nomeX)) {
                printf("  [!] %s não é subconjunto de U; o complementar de %s não pode ser calculado.\n",
                       nomeX, nomeX);
                printf("      Redefina U (opção 8) incluindo esses elementos.\n");
                return 0;
            }
            complementar(U, X, resultado);
            strcpy(nomeResultado, (op == OP_COMP_A) ? "A'" : "B'");
            return 1;
        }
        default:
            return 0;
    }
}

/* Calcula uma operação e mostra os conjuntos envolvidos e o resultado. */
void mostrarOperacao(int op, const Conjunto *A, const Conjunto *B, const Conjunto *U) {
    Conjunto resultado;
    char nome[TAM_NOME];

    printf("\n--- %s ---\n", descricaoOperacao(op));
    if (!calcularOperacao(op, A, B, U, &resultado, nome)) {
        return;
    }

    printf("Conjuntos envolvidos:\n");
    if (op == OP_COMP_A || op == OP_COMP_B) {
        exibirConjunto("U", U);
    }
    if (op != OP_COMP_B) exibirConjunto("A", A);
    if (op != OP_COMP_A) exibirConjunto("B", B);

    printf("Resultado:\n");
    exibirConjunto(nome, &resultado);

    /* Explica por que o resultado pode ser vazio */
    if (resultado.tamanho == 0) {
        printf("  >> O resultado é o conjunto vazio (∅). ");
        switch (op) {
            case OP_UNIAO:      printf("Isso ocorre porque A e B são vazios.\n"); break;
            case OP_INTERSECAO: printf("A e B não têm elementos em comum: são conjuntos DISJUNTOS.\n"); break;
            case OP_DIF_AB:     printf("Todo elemento de A também está em B, ou seja, A ⊆ B.\n"); break;
            case OP_DIF_BA:     printf("Todo elemento de B também está em A, ou seja, B ⊆ A.\n"); break;
            case OP_COMP_A:     printf("A contém todos os elementos do universo, ou seja, A = U.\n"); break;
            case OP_COMP_B:     printf("B contém todos os elementos do universo, ou seja, B = U.\n"); break;
        }
    }
}

/* =====================================================================
 * ALGORITMO DE BUSCA — BUSCA LINEAR (SEQUENCIAL)
 * Compara 'valor' com cada elemento, do primeiro ao último.
 *   Melhor caso: O(1)  (está na 1ª posição)
 *   Pior caso  : O(n)  (está na última posição ou não existe)
 * ===================================================================== */
int buscaLinear(const Conjunto *c, int valor) {
    int i;
    for (i = 0; i < c->tamanho; i++) {
        if (c->elementos[i] == valor) {
            return i;            /* encontrado: devolve a posição (índice) */
        }
    }
    return -1;                   /* percorreu tudo e não encontrou */
}

/* Pergunta um valor ao usuário e informa em quais conjuntos ele está. */
void buscarElemento(const Conjunto *A, const Conjunto *B) {
    int valor, posA = -1, posB = -1;

    printf("\n--- BUSCA LINEAR (SEQUENCIAL) ---\n");
    if (!A->cadastrado && !B->cadastrado) {
        printf("  [!] Nenhum conjunto cadastrado. Cadastre A e/ou B antes de pesquisar.\n");
        return;
    }

    valor = lerInteiro("Digite o valor a ser pesquisado: ");

    if (A->cadastrado) {
        posA = buscaLinear(A, valor);
        if (posA != -1)
            printf("  Em A: ENCONTRADO na posição %d (%d comparação(ões)).\n", posA + 1, posA + 1);
        else
            printf("  Em A: não encontrado (%d comparação(ões)).\n", A->tamanho);
    } else {
        printf("  Em A: conjunto não cadastrado.\n");
    }

    if (B->cadastrado) {
        posB = buscaLinear(B, valor);
        if (posB != -1)
            printf("  Em B: ENCONTRADO na posição %d (%d comparação(ões)).\n", posB + 1, posB + 1);
        else
            printf("  Em B: não encontrado (%d comparação(ões)).\n", B->tamanho);
    } else {
        printf("  Em B: conjunto não cadastrado.\n");
    }

    /* Conclusão em linguagem de conjuntos */
    if (posA != -1 && posB != -1)
        printf("  >> %d ∈ A e %d ∈ B, portanto %d ∈ A ∩ B.\n", valor, valor, valor);
    else if (posA != -1)
        printf("  >> %d pertence somente ao conjunto A (%d ∈ A - B).\n", valor, valor);
    else if (posB != -1)
        printf("  >> %d pertence somente ao conjunto B (%d ∈ B - A).\n", valor, valor);
    else
        printf("  >> O elemento %d NÃO foi encontrado em nenhum conjunto (%d ∉ A ∪ B).\n", valor, valor);
}

/* =====================================================================
 * ALGORITMO DE ORDENAÇÃO — BUBBLE SORT (ordem crescente)
 * Compara pares vizinhos e os troca quando estão fora de ordem.
 * A cada passada, o maior elemento restante "sobe" para o fim do vetor.
 * Se uma passada inteira não fizer trocas, o vetor já está ordenado.
 *   Pior caso / caso médio: O(n²)   Melhor caso (já ordenado): O(n)
 * ===================================================================== */
void bubbleSort(int v[], int n) {
    int i, j, aux, trocou;
    for (i = 0; i < n - 1; i++) {
        trocou = 0;
        /* Os últimos i elementos já estão nas posições definitivas */
        for (j = 0; j < n - 1 - i; j++) {
            if (v[j] > v[j + 1]) {
                aux = v[j];          /* troca v[j] com v[j+1] */
                v[j] = v[j + 1];
                v[j + 1] = aux;
                trocou = 1;
            }
        }
        if (!trocou) {
            break;                   /* nenhuma troca: já ordenado */
        }
    }
}

/* Mostra o conjunto antes e depois de ordená-lo. */
void ordenarEExibir(Conjunto *c, const char *nome) {
    if (!verificarCadastro(c, nome)) {
        return;
    }
    printf("  Antes : ");
    imprimirElementos(c);
    bubbleSort(c->elementos, c->tamanho);
    printf("\n  Depois: ");
    imprimirElementos(c);
    printf("   (%s ordenado)\n", nome);
}

/* Submenu de ordenação: conjuntos cadastrados ou resultado de uma operação. */
void menuOrdenacao(Conjunto *A, Conjunto *B, Conjunto *U) {
    int opcao, op;
    Conjunto resultado;
    char nome[TAM_NOME];

    printf("\n--- ORDENAÇÃO (BUBBLE SORT - ordem crescente) ---\n");
    printf("  1 - Ordenar o conjunto A\n");
    printf("  2 - Ordenar o conjunto B\n");
    printf("  3 - Ordenar o conjunto universo U\n");
    printf("  4 - Ordenar A e B\n");
    printf("  5 - Ordenar o resultado de uma operação\n");
    printf("  0 - Voltar\n");
    opcao = lerInteiroIntervalo("Escolha: ", 0, 5);

    switch (opcao) {
        case 1: ordenarEExibir(A, "A"); break;
        case 2: ordenarEExibir(B, "B"); break;
        case 3: ordenarEExibir(U, "U"); break;
        case 4: ordenarEExibir(A, "A"); ordenarEExibir(B, "B"); break;
        case 5:
            printf("  1 - A ∪ B   2 - A ∩ B   3 - A - B   4 - B - A   5 - A'   6 - B'\n");
            op = lerInteiroIntervalo("Qual resultado deseja ordenar? ", 1, 6);
            if (calcularOperacao(op, A, B, U, &resultado, nome)) {
                ordenarEExibir(&resultado, nome);
                if (resultado.tamanho == 0) {
                    printf("  >> O resultado é vazio (∅): não há o que ordenar.\n");
                }
            }
            break;
        default:
            break;
    }
    /* Lembrete didático: em um conjunto a ordem não importa, {3,1,2} = {1,2,3};
     * ordenar muda apenas a forma de apresentação. */
}

/* =====================================================================
 * RELAÇÕES BINÁRIAS E FUNÇÕES
 * ===================================================================== */

/* Exibe A × B = { (x, y) | x ∈ A e y ∈ B } (somente se não for grande demais). */
void exibirProdutoCartesiano(const Conjunto *A, const Conjunto *B) {
    int i, j, total = A->tamanho * B->tamanho, impressos = 0;

    printf("  |A × B| = |A| · |B| = %d · %d = %d pares\n", A->tamanho, B->tamanho, total);
    if (total == 0) {
        printf("  A × B = ∅\n");
        return;
    }
    if (total > 40) {
        printf("  (A × B é grande demais para ser listado por completo.)\n");
        return;
    }
    printf("  A × B = {");
    for (i = 0; i < A->tamanho; i++) {
        for (j = 0; j < B->tamanho; j++) {
            printf("(%d, %d)", A->elementos[i], B->elementos[j]);
            impressos++;
            if (impressos < total) printf(", ");
        }
    }
    printf("}\n");
}

/* Exibe a relação R como conjunto de pares ordenados. */
void exibirRelacao(const ParOrdenado r[], int qtd) {
    int i;
    printf("  R = {");
    for (i = 0; i < qtd; i++) {
        printf("(%d, %d)", r[i].origem, r[i].destino);
        if (i < qtd - 1) printf(", ");
    }
    printf("}%s   |R| = %d\n", qtd == 0 ? " = ∅" : "", qtd);
}

/* Verifica se R ⊆ A × B: cada par (x, y) precisa ter x ∈ A e y ∈ B.
 * Retorna 1 se todos os pares forem válidos, 0 caso contrário. */
int verificarRelacao(const ParOrdenado r[], int qtd, const Conjunto *A, const Conjunto *B) {
    int i, valida = 1;

    printf("\n[1] Os pares pertencem a A × B?\n");
    for (i = 0; i < qtd; i++) {
        int xEmA = (buscaLinear(A, r[i].origem) != -1);
        int yEmB = (buscaLinear(B, r[i].destino) != -1);
        if (!xEmA || !yEmB) {
            printf("    - (%d, %d) ∉ A × B porque", r[i].origem, r[i].destino);
            if (!xEmA) printf(" %d ∉ A", r[i].origem);
            if (!xEmA && !yEmB) printf(" e");
            if (!yEmB) printf(" %d ∉ B", r[i].destino);
            printf(".\n");
            valida = 0;
        }
    }

    if (valida)
        printf("  >> SIM: todos os pares pertencem a A × B, logo R ⊆ A × B (R é uma relação de A em B).\n");
    else
        printf("  >> NÃO: R não é uma relação de A em B. A classificação como função não será feita.\n");
    return valida;
}

/* Verifica se R é função de A em B e, sendo, se é injetora, sobrejetora e bijetora.
 * Pré-condição: R ⊆ A × B (já verificado por verificarRelacao). */
void classificarFuncao(const ParOrdenado r[], int qtd, const Conjunto *A, const Conjunto *B) {
    int imagem[MAX_RESULTADO];   /* imagem[i] = f(A[i]) */
    int i, j, p, contador;
    int ehFuncao = 1, injetora = 1, sobrejetora = 1;
    Conjunto conjuntoImagem;

    /* ---------- É FUNÇÃO? ----------
     * Definição: R é função de A em B se CADA x ∈ A está associado a
     * EXATAMENTE UM y ∈ B (nem zero, nem dois ou mais). */
    printf("\n[2] R é uma função f: A → B?\n");
    for (i = 0; i < A->tamanho; i++) {
        contador = 0;
        for (p = 0; p < qtd; p++) {
            if (r[p].origem == A->elementos[i]) {
                contador++;
                imagem[i] = r[p].destino;
            }
        }
        if (contador == 0) {
            printf("    - %d ∈ A não possui imagem (nenhum par começa com %d).\n",
                   A->elementos[i], A->elementos[i]);
            ehFuncao = 0;
        } else if (contador > 1) {
            printf("    - %d ∈ A está associado a %d elementos de B (deveria ser exatamente 1).\n",
                   A->elementos[i], contador);
            ehFuncao = 0;
        }
    }

    if (!ehFuncao) {
        printf("  >> NÃO é função: para ser função, cada elemento de A deve ter exatamente uma imagem em B.\n");
        printf("     Como não é função, não se classifica em injetora, sobrejetora ou bijetora.\n");
        return;
    }
    printf("  >> SIM: cada elemento de A possui exatamente uma imagem em B.\n");
    for (i = 0; i < A->tamanho; i++) {
        printf("       f(%d) = %d\n", A->elementos[i], imagem[i]);
    }

    /* Conjunto imagem Im(f) = { f(x) | x ∈ A } (sem repetições) */
    inicializarConjunto(&conjuntoImagem);
    conjuntoImagem.cadastrado = 1;
    for (i = 0; i < A->tamanho; i++) {
        adicionarElemento(&conjuntoImagem, imagem[i], MAX_RESULTADO);
    }
    exibirConjunto("Im(f)", &conjuntoImagem);

    /* ---------- INJETORA ----------
     * Elementos diferentes de A têm imagens diferentes:
     * x1 ≠ x2  =>  f(x1) ≠ f(x2). */
    printf("\n[3] f é injetora?\n");
    for (i = 0; i < A->tamanho && injetora; i++) {
        for (j = i + 1; j < A->tamanho && injetora; j++) {
            if (imagem[i] == imagem[j]) {
                printf("    - f(%d) = f(%d) = %d, embora %d ≠ %d.\n",
                       A->elementos[i], A->elementos[j], imagem[i],
                       A->elementos[i], A->elementos[j]);
                injetora = 0;
            }
        }
    }
    if (injetora)
        printf("  >> SIM: elementos distintos de A possuem imagens distintas.\n");
    else
        printf("  >> NÃO: dois elementos diferentes de A têm a mesma imagem.\n");

    /* ---------- SOBREJETORA ----------
     * Todo elemento de B é imagem de algum elemento de A: Im(f) = B. */
    printf("\n[4] f é sobrejetora?\n");
    for (j = 0; j < B->tamanho; j++) {
        if (buscaLinear(&conjuntoImagem, B->elementos[j]) == -1) {
            printf("    - %d ∈ B não é imagem de nenhum elemento de A.\n", B->elementos[j]);
            sobrejetora = 0;
        }
    }
    if (sobrejetora)
        printf("  >> SIM: todo elemento de B é imagem de algum elemento de A (Im(f) = B).\n");
    else
        printf("  >> NÃO: Im(f) ≠ B (o contradomínio tem elementos sem correspondente).\n");

    /* ---------- BIJETORA ----------
     * Injetora e sobrejetora ao mesmo tempo (correspondência um a um). */
    printf("\n[5] f é bijetora?\n");
    if (injetora && sobrejetora)
        printf("  >> SIM: f é injetora e sobrejetora (correspondência biunívoca; existe f⁻¹).\n");
    else
        printf("  >> NÃO: para ser bijetora, f precisa ser injetora E sobrejetora.\n");

    /* Observação ligada ao Princípio da Casa dos Pombos */
    if (A->tamanho > B->tamanho)
        printf("\n  Obs.: |A| > |B|; pelo Princípio da Casa dos Pombos, nenhuma f: A → B pode ser injetora.\n");
    else if (A->tamanho < B->tamanho)
        printf("\n  Obs.: |A| < |B|; logo nenhuma f: A → B pode ser sobrejetora.\n");
}

/* Lê a relação R informada pelo usuário e faz todas as verificações. */
void moduloRelacoes(const Conjunto *A, const Conjunto *B) {
    static ParOrdenado relacao[MAX_PARES];  /* static: evita ocupar a pilha */
    int qtd = 0, n, x, y, p, repetido;
    int okA, okB;

    printf("\n--- RELAÇÕES BINÁRIAS E FUNÇÕES (R ⊆ A × B) ---\n");
    okA = verificarCadastro(A, "A");
    okB = verificarCadastro(B, "B");
    if (!okA || !okB) {
        return;
    }

    exibirConjunto("A", A);
    exibirConjunto("B", B);
    exibirProdutoCartesiano(A, B);

    n = lerInteiroIntervalo("Quantos pares ordenados terá a relação R? ", 0, MAX_PARES);

    while (qtd < n) {
        printf("Par %d de %d:\n", qtd + 1, n);
        x = lerInteiro("   x (origem, deve estar em A) : ");
        y = lerInteiro("   y (destino, deve estar em B): ");

        /* Uma relação é um conjunto de pares: o mesmo par não pode se repetir */
        repetido = 0;
        for (p = 0; p < qtd; p++) {
            if (relacao[p].origem == x && relacao[p].destino == y) {
                repetido = 1;
            }
        }
        if (repetido) {
            printf("  [!] O par (%d, %d) já foi informado. Digite outro par.\n", x, y);
            continue;
        }
        relacao[qtd].origem = x;
        relacao[qtd].destino = y;
        qtd++;
    }

    printf("\nRelação informada:\n");
    exibirRelacao(relacao, qtd);

    if (verificarRelacao(relacao, qtd, A, B)) {
        classificarFuncao(relacao, qtd, A, B);
    }
}

/* =====================================================================
 * MENU PRINCIPAL
 * ===================================================================== */
void exibirMenu(void) {
    printf("\n========================================\n");
    printf("   SISTEMA DE OPERAÇÕES COM CONJUNTOS\n");
    printf("========================================\n");
    printf(" 1 - Cadastrar conjunto A\n");
    printf(" 2 - Cadastrar conjunto B\n");
    printf(" 3 - Exibir conjuntos\n");
    printf(" 4 - Realizar união (A ∪ B)\n");
    printf(" 5 - Realizar interseção (A ∩ B)\n");
    printf(" 6 - Realizar diferença (A - B)\n");
    printf(" 7 - Realizar diferença (B - A)\n");
    printf(" 8 - Definir conjunto universo (U)\n");
    printf(" 9 - Calcular complementares\n");
    printf("10 - Buscar elemento\n");
    printf("11 - Ordenar conjuntos\n");
    printf("12 - Relações binárias e funções\n");
    printf(" 0 - Sair\n");
    printf("========================================\n");
}

int main(void) {
    Conjunto A, B, U;
    int opcao;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   /* permite exibir acentos e símbolos (∪, ∩, ∈) no Windows */
#endif

    inicializarConjunto(&A);
    inicializarConjunto(&B);
    inicializarConjunto(&U);

    do {
        exibirMenu();
        opcao = lerInteiroIntervalo("Escolha uma opção: ", 0, 12);

        switch (opcao) {
            case 1:
                cadastrarConjunto(&A, "A", 0);
                break;
            case 2:
                cadastrarConjunto(&B, "B", 0);
                break;
            case 3:
                printf("\n--- CONJUNTOS CADASTRADOS ---\n");
                exibirConjunto("A", &A);
                exibirConjunto("B", &B);
                exibirConjunto("U", &U);
                break;
            case 4: mostrarOperacao(OP_UNIAO, &A, &B, &U);      break;
            case 5: mostrarOperacao(OP_INTERSECAO, &A, &B, &U); break;
            case 6: mostrarOperacao(OP_DIF_AB, &A, &B, &U);     break;
            case 7: mostrarOperacao(OP_DIF_BA, &A, &B, &U);     break;
            case 8:
                /* U não pode ser vazio: precisa conter ao menos 1 elemento */
                cadastrarConjunto(&U, "U", 1);
                printf("Validação do universo:\n");
                if (A.cadastrado) {
                    if (ehSubconjunto(&A, &U, "A")) printf("  A ⊆ U: OK\n");
                    else printf("  A ⊄ U: o complementar de A não poderá ser calculado.\n");
                }
                if (B.cadastrado) {
                    if (ehSubconjunto(&B, &U, "B")) printf("  B ⊆ U: OK\n");
                    else printf("  B ⊄ U: o complementar de B não poderá ser calculado.\n");
                }
                if (!A.cadastrado && !B.cadastrado) {
                    printf("  (A e B ainda não cadastrados; a validação será feita no cálculo.)\n");
                }
                break;
            case 9:
                mostrarOperacao(OP_COMP_A, &A, &B, &U);
                mostrarOperacao(OP_COMP_B, &A, &B, &U);
                break;
            case 10:
                buscarElemento(&A, &B);
                break;
            case 11:
                menuOrdenacao(&A, &B, &U);
                break;
            case 12:
                moduloRelacoes(&A, &B);
                break;
            case 0:
                printf("\nEncerrando o programa. Até logo!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
