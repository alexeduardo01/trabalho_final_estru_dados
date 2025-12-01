#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct no {
    int id;
    char nome[50];
    struct no *prox;
} No;

int contadorID = 1;

No* inserir(No *inicio, char nome[]) {
    No *novo = malloc(sizeof(No));
    if (!novo) return inicio;
    novo->id = contadorID++;
    strcpy(novo->nome, nome);
    novo->prox = inicio;
    return novo;
}

void imprimir(No *inicio) {
    No *p = inicio;
    while (p) {
        printf("ID: %d - Nome: %s\n", p->id, p->nome);
        p = p->prox;
    }
}

No* buscar(No *inicio, char nome[]) {
    No *p = inicio;
    while (p) {
        if (strcmp(p->nome, nome) == 0) return p;
        p = p->prox;
    }
    return NULL;
}

void ordenarLista(No *inicio) {
    if (!inicio) return;
    int trocou;
    No *atual;
    No *ultimo = NULL;
    do {
        trocou = 0;
        atual = inicio;
        while (atual->prox != ultimo) {
            if (strcmp(atual->nome, atual->prox->nome) > 0) {
                int idTemp = atual->id;
                char nomeTemp[50];
                strcpy(nomeTemp, atual->nome);
                atual->id = atual->prox->id;
                strcpy(atual->nome, atual->prox->nome);
                atual->prox->id = idTemp;
                strcpy(atual->prox->nome, nomeTemp);
                trocou = 1;
            }
            atual = atual->prox;
        }
        ultimo = atual;
    } while (trocou);
}

No* deletar(No *inicio, int idDel) {
    if (idDel == -1) {
        if (!inicio) return inicio;
        No *p = inicio, *menor = inicio;
        while (p) {
            if (p->id < menor->id) menor = p;
            p = p->prox;
        }
        return deletar(inicio, menor->id);
    }

    No *atual = inicio, *ant = NULL;
    while (atual) {
        if (atual->id == idDel) {
            if (!ant) inicio = atual->prox;
            else ant->prox = atual->prox;
            free(atual);
            return inicio;
        }
        ant = atual;
        atual = atual->prox;
    }
    return inicio;
}

typedef struct operacao {
    char texto[100];
    struct operacao *prox;
} Operacao;

Operacao *topo = NULL;

void push(char op[]) {
    Operacao *novo = malloc(sizeof(Operacao));
    if (!novo) return;
    strcpy(novo->texto, op);
    novo->prox = topo;
    topo = novo;
}

void imprimirOperacoes() {
    Operacao *p = topo;
    while (p) {
        printf("%s\n", p->texto);
        p = p->prox;
    }
}

void str_trim(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || isspace((unsigned char)s[len-1]))) {
        s[len-1] = '\0';
        len--;
    }
    char *start = s;
    while (*start && isspace((unsigned char)*start)) start++;
    if (start != s) memmove(s, start, strlen(start) + 1);
}

int main() {
    No *lista = NULL;
    int opcao;
    char nome[50];
    char buffer[128];
    int idRemove;

    do {
        printf("\n1-Adicionar\n2-Listar\n3-Ordenar\n4-Deletar\n5-Buscar\n6-Operacoes\n0-Sair\nEscolha: ");
        if (!fgets(buffer, sizeof(buffer), stdin)) break;
        str_trim(buffer);
        if (!strlen(buffer)) continue;
        opcao = atoi(buffer);

        switch (opcao) {
            case 1:
                printf("Nome: ");
                if (!fgets(nome, sizeof(nome), stdin)) break;
                nome[strcspn(nome, "\n")] = '\0';
                lista = inserir(lista, nome);
                push("ADD");
                break;

            case 2:
                imprimir(lista);
                push("PRINT");
                break;

            case 3:
                ordenarLista(lista);
                push("SORT");
                break;

            case 4:
                printf("ID (ou Enter): ");
                if (!fgets(buffer, sizeof(buffer), stdin)) break;
                str_trim(buffer);
                if (!strlen(buffer)) idRemove = -1;
                else {
                    char *end;
                    long v = strtol(buffer, &end, 10);
                    if (end == buffer || *end != '\0') break;
                    idRemove = (int)v;
                }
                lista = deletar(lista, idRemove);
                push("DEL");
                break;

            case 5:
                printf("Nome: ");
                if (!fgets(nome, sizeof(nome), stdin)) break;
                nome[strcspn(nome, "\n")] = '\0';
                buscar(lista, nome) ? printf("Encontrado\n") : printf("Nao encontrado\n");
                push("SEARCH");
                break;

            case 6:
                imprimirOperacoes();
                break;
        }
    } while (opcao != 0);

    No *p = lista;
    while (p) {
        No *t = p->prox;
        free(p);
        p = t;
    }

    Operacao *q = topo;
    while (q) {
        Operacao *t = q->prox;
        free(q);
        q = t;
    }

    return 0;
}