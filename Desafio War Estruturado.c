#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

char *missoes[5] = {
    "Conquistar 3 territorios",
    "Eliminar cor vermelha",
    "Dominar 5 territorios",
    "Ter 15 tropas", 
    "Pegar territorio central"
};

char *missoesJog[5] = {NULL};
int missComp[5] = {0};

void atribuirMissao(char** dest, char* miss[], int total) {
    int idx = rand() % total;
    *dest = malloc(strlen(miss[idx]) + 1);
    strcpy(*dest, miss[idx]);
}

int verificarMissao(char* missao, Territorio* map, int tam) {
    if (strstr(missao, "Conquistar 3 territorios")) {
        int count = 0;
        for (int i = 0; i < tam; i++) {
            if (strcmp(map[i].cor, "vermelho") == 0) count++;
        }
        return count >= 3;
    }
    else if (strstr(missao, "Eliminar cor vermelha")) {
        for (int i = 0; i < tam; i++) {
            if (strcmp(map[i].cor, "vermelho") == 0 && map[i].tropas > 0) return 0;
        }
        return 1;
    }
    else if (strstr(missao, "Dominar 5 territorios")) {
        int count = 0;
        for (int i = 0; i < tam; i++) {
            if (map[i].tropas > 0) count++;
        }
        return count >= 5;
    }
    else if (strstr(missao, "Pegar territorio central")) {
        return map[2].tropas > 10;
    }
    return 0;
}

void mostrarMissao(char* missao, char* cor) {
    if (missao) printf("%s: %s\n", cor, missao);
}

void atacar(Territorio* atk, Territorio* def) {
    int d1 = rand() % 6 + 1;
    int d2 = rand() % 6 + 1;
    
    printf("\n--- BATALHA ---\n");
    printf("%s: %d | %s: %d\n", atk->cor, d1, def->cor, d2);
    
    if (d1 > d2) {
        printf("VITORIA! %s conquista %s\n", atk->cor, def->nome);
        int tropas = def->tropas / 2;
        if (tropas == 0 && def->tropas > 0) tropas = 1;
        
        atk->tropas += tropas;
        def->tropas -= tropas;
        strcpy(def->cor, atk->cor);
    } else {
        printf("DERROTA! %s perde tropa\n", atk->cor);
        if (atk->tropas > 0) atk->tropas--;
    }
}

void mostrarMapa(Territorio* map, int tam) {
    printf("\n=== MAPA ===\n");
    for (int i = 0; i < tam; i++) {
        printf("%d. %s (%s, %d tropas)\n", i+1, map[i].nome, map[i].cor, map[i].tropas);
    }
}

void liberarMem(Territorio* map) {
    for (int i = 0; i < 5; i++) {
        if (missoesJog[i]) free(missoesJog[i]);
    }
    free(map);
}

void cadastrar(Territorio* map, int n) {
    printf("=== CADASTRO ===\n");
    for (int i = 0; i < n; i++) {
        printf("\nArea %d:\n", i + 1);
        printf("Nome: "); scanf("%29s", map[i].nome);
        printf("Cor: "); scanf("%9s", map[i].cor);
        printf("Tropas: "); scanf("%d", &map[i].tropas);
        int c; while ((c = getchar()) != '\n' && c != EOF);
    }
}

int validaAtaque(Territorio* atk, Territorio* def) {
    if (strcmp(atk->cor, def->cor) == 0) {
        printf("Erro: Aliado!\n"); return 0;
    }
    if (atk->tropas <= 0) {
        printf("Erro: Sem tropas!\n"); return 0;
    }
    return 1;
}

void verificarVitoria(Territorio* map, int tam) {
    for (int i = 0; i < 5; i++) {
        if (missoesJog[i] && !missComp[i]) {
            if (verificarMissao(missoesJog[i], map, tam)) {
                missComp[i] = 1;
                printf("\n🎉 VITORIA! %s venceu!\n", map[i].cor);
            }
        }
    }
}

void esperar() {
    printf("ENTER...\n");
    int c; while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}

void menu(Territorio* map, int tam) {
    int op, atk, def;
    
    printf("\n=== MISSOES ===\n");
    for (int i = 0; i < 5; i++) {
        if (missoesJog[i]) mostrarMissao(missoesJog[i], map[i].cor);
    }
    
    do {
        printf("\n=== MENU ===\n");
        printf("1 - Atacar\n");
        printf("2 - Mapa\n");
        printf("3 - Missoes\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);
        
        int c; while ((c = getchar()) != '\n' && c != EOF);
        
        switch (op) {
            case 1:
                mostrarMapa(map, tam);
                printf("Atacante (1-%d): ", tam); scanf("%d", &atk);
                printf("Defensor (1-%d): ", tam); scanf("%d", &def);
                while ((c = getchar()) != '\n' && c != EOF);
                
                if (atk < 1 || atk > tam || def < 1 || def > tam) {
                    printf("Invalido!\n"); break;
                }
                if (atk == def) {
                    printf("Mesmo territorio!\n"); break;
                }
                if (!validaAtaque(&map[atk-1], &map[def-1])) break;
                
                atacar(&map[atk-1], &map[def-1]);
                verificarVitoria(map, tam);
                esperar();
                break;
                
            case 2:
                mostrarMapa(map, tam);
                esperar();
                break;
                
            case 3:
                printf("\n=== MISSOES ===\n");
                for (int i = 0; i < 5; i++) {
                    if (missoesJog[i]) {
                        mostrarMissao(missoesJog[i], map[i].cor);
                        printf("%s\n\n", missComp[i] ? "✅ FEITO" : "🚧 ANDAMENTO");
                    }
                }
                esperar();
                break;
        }
    } while (op != 0);
}

int main() {
    srand(time(NULL));
    const int N = 5;
    
    Territorio* map = malloc(N * sizeof(Territorio));
    if (!map) return 1;
    
    for (int i = 0; i < 5; i++) missoesJog[i] = NULL;
    
    printf("=== WAR ===\n");
    cadastrar(map, N);
    
    printf("\nSorteando missoes...\n");
    for (int i = 0; i < 5; i++) {
        atribuirMissao(&missoesJog[i], missoes, 5);
    }
    
    menu(map, N);
    liberarMem(map);
    printf("Fim!\n");
    return 0;
}