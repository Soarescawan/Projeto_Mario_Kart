#include "sistema.h"

#include <stdio.h>
#include <string.h>

/* Le uma linha de texto e remove o enter final. */
static void lerTexto(const char *mensagem, char *destino, int tamanho)
{
    printf("%s", mensagem);
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\n")] = '\0';
}

/* Le um numero inteiro de forma simples para os menus. */
static int lerInteiro(const char *mensagem)
{
    int valor;
    printf("%s", mensagem);
    scanf("%d", &valor);
    getchar();
    return valor;
}

/* Limita um valor dentro de um intervalo minimo e maximo. */
static int limitar(int valor, int minimo, int maximo)
{
    if (valor < minimo) {
        return minimo;
    }
    if (valor > maximo) {
        return maximo;
    }
    return valor;
}

/* Prepara todos os TADs vazios antes do uso. */
void inicializarSistema(Sistema *s)
{
    inicializarHeapCorridas(&s->corridas);
    inicializarFilaOficina(&s->oficina);
    s->pilotos = NULL;
    s->itens = NULL;
    s->historico = NULL;
}

/* Cadastra alguns dados iniciais para facilitar a demonstracao do trabalho. */
static void carregarDadosExemplo(Sistema *s)
{
    Piloto mario = {"Mario", "Medio", 82, 5, "Disponivel", 0, 0, 0};
    Piloto luigi = {"Luigi", "Medio", 78, 3, "Disponivel", 0, 0, 0};
    Piloto peach = {"Peach", "Leve", 86, 4, "Disponivel", 0, 0, 0};
    Corrida rainbow = {"Rainbow Road", 3, 95, "Espaco", 0, ""};
    Corrida bowser = {"Bowser Castle", 4, 90, "Lava", 0, ""};

    s->pilotos = inserirPiloto(s->pilotos, mario);
    s->pilotos = inserirPiloto(s->pilotos, luigi);
    s->pilotos = inserirPiloto(s->pilotos, peach);
    inserirCorrida(&s->corridas, rainbow);
    inserirCorrida(&s->corridas, bowser);
    s->itens = adicionarItem(s->itens, "Casco Verde", "Comum", 10, 5);
}

/* Menu do modulo de corridas. */
static void menuCorridas(Sistema *s)
{
    int opcao;
    do {
        printf("\n=== Central de Corridas ===\n");
        printf("1 - Cadastrar corrida\n");
        printf("2 - Visualizar proximas corridas\n");
        printf("3 - Iniciar corrida prioritaria\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ");

        if (opcao == 1) {
            Corrida c;
            lerTexto("Pista: ", c.pista, MAX_TEXTO);
            c.voltas = limitar(lerInteiro("Voltas: "), 1, 20);
            c.perigo = limitar(lerInteiro("Nivel de perigo (1-100): "), 1, 100);
            lerTexto("Clima: ", c.clima, MAX_TEXTO);
            inserirCorrida(&s->corridas, c);
        } else if (opcao == 2) {
            listarCorridas(&s->corridas);
        } else if (opcao == 3) {
            if (heapCorridasVazio(&s->corridas)) {
                printf("Nao ha corridas para iniciar.\n");
            } else {
                Corrida c = removerCorridaPrioritaria(&s->corridas);
                printf("Corrida iniciada: %s (perigo %d).\n", c.pista, c.perigo);
            }
        }
    } while (opcao != 0);
}

/* Menu do modulo de pilotos. */
static void menuPilotos(Sistema *s)
{
    int opcao;
    do {
        printf("\n=== Registro de Pilotos ===\n");
        printf("1 - Cadastrar piloto\n");
        printf("2 - Atualizar piloto\n");
        printf("3 - Remover piloto suspenso\n");
        printf("4 - Consultar piloto\n");
        printf("5 - Listar suspensos\n");
        printf("6 - Listar por categoria\n");
        printf("7 - Listar todos\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ");

        if (opcao == 1 || opcao == 2) {
            Piloto p;
            Piloto *existente;
            lerTexto("Nome: ", p.nome, MAX_TEXTO);
            existente = buscarPiloto(s->pilotos, p.nome);
            if (opcao == 2 && existente == NULL) {
                printf("Piloto nao encontrado.\n");
                continue;
            }
            lerTexto("Categoria (Leve/Medio/Pesado): ", p.categoria, sizeof(p.categoria));
            p.velocidade = limitar(lerInteiro("Velocidade base (1-100): "), 1, 100);
            p.trofeus = limitar(lerInteiro("Trofeus: "), 0, 999);
            lerTexto("Status (Disponivel/Suspenso/Acidentado): ", p.status, sizeof(p.status));
            p.pontos = existente != NULL ? existente->pontos : 0;
            p.participacoes = existente != NULL ? existente->participacoes : 0;
            p.vitorias = existente != NULL ? existente->vitorias : 0;
            s->pilotos = inserirPiloto(s->pilotos, p);
            printf("Piloto salvo.\n");
        } else if (opcao == 3) {
            char nome[MAX_TEXTO];
            Piloto *p;
            lerTexto("Nome do piloto: ", nome, MAX_TEXTO);
            p = buscarPiloto(s->pilotos, nome);
            if (p == NULL) {
                printf("Piloto nao encontrado.\n");
            } else if (strcmp(p->status, "Suspenso") != 0) {
                printf("So pilotos suspensos podem ser removidos permanentemente.\n");
            } else {
                s->pilotos = removerPiloto(s->pilotos, nome);
                printf("Piloto removido.\n");
            }
        } else if (opcao == 4) {
            char nome[MAX_TEXTO];
            Piloto *p;
            lerTexto("Nome do piloto: ", nome, MAX_TEXTO);
            p = buscarPiloto(s->pilotos, nome);
            if (p == NULL) {
                printf("Piloto nao encontrado.\n");
            } else {
                printf("%s | %s | vel %d | trofeus %d | %s | %d pontos\n",
                       p->nome, p->categoria, p->velocidade, p->trofeus, p->status, p->pontos);
            }
        } else if (opcao == 5) {
            listarSuspensos(s->pilotos);
        } else if (opcao == 6) {
            char categoria[20];
            lerTexto("Categoria: ", categoria, sizeof(categoria));
            listarPorCategoria(s->pilotos, categoria);
        } else if (opcao == 7) {
            listarPilotos(s->pilotos);
        }
    } while (opcao != 0);
}

/* Menu do arsenal de itens baseado no TAD lista encadeada. */
static void menuItens(Sistema *s)
{
    int opcao;
    do {
        printf("\n=== Arsenal de Itens ===\n");
        printf("1 - Adicionar item ao estoque\n");
        printf("2 - Distribuir item para corrida\n");
        printf("3 - Receber item devolvido\n");
        printf("4 - Remover item consumido\n");
        printf("5 - Visualizar itens\n");
        printf("6 - Identificar corrida de um item\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ");

        if (opcao == 1) {
            char nome[MAX_TEXTO];
            char raridade[20];
            int poder;
            int quantidade;
            lerTexto("Nome do item: ", nome, MAX_TEXTO);
            lerTexto("Raridade: ", raridade, sizeof(raridade));
            poder = limitar(lerInteiro("Poder: "), 1, 100);
            quantidade = limitar(lerInteiro("Quantidade a adicionar: "), 1, 999);
            s->itens = adicionarItem(s->itens, nome, raridade, poder, quantidade);
        } else if (opcao == 2) {
            char nome[MAX_TEXTO];
            char corrida[MAX_TEXTO];
            lerTexto("Nome do item: ", nome, MAX_TEXTO);
            lerTexto("Corrida que usara o item: ", corrida, MAX_TEXTO);
            if (!distribuirItem(s->itens, nome, corrida)) {
                printf("Item inexistente ou sem estoque.\n");
            }
        } else if (opcao == 3) {
            char nome[MAX_TEXTO];
            lerTexto("Nome do item devolvido: ", nome, MAX_TEXTO);
            if (!devolverItem(s->itens, nome)) {
                printf("Nao ha esse item em uso.\n");
            }
        } else if (opcao == 4) {
            char nome[MAX_TEXTO];
            lerTexto("Nome do item consumido: ", nome, MAX_TEXTO);
            if (!consumirItem(s->itens, nome)) {
                printf("Nao ha esse item reservado.\n");
            }
        } else if (opcao == 5) {
            listarItens(s->itens);
        } else if (opcao == 6) {
            char nome[MAX_TEXTO];
            Item *item;
            lerTexto("Nome do item: ", nome, MAX_TEXTO);
            item = buscarItem(s->itens, nome);
            if (item == NULL || item->quantidadeEmUso == 0) {
                printf("Item nao esta em uso.\n");
            } else {
                printf("Item em uso na corrida: %s\n", item->corridaEmUso);
            }
        }
    } while (opcao != 0);
}

/* Menu da oficina usando o TAD fila. */
static void menuOficina(Sistema *s)
{
    int opcao;
    do {
        printf("\n=== Oficina do Professor E. Gadd ===\n");
        printf("1 - Registrar kart para manutencao\n");
        printf("2 - Iniciar/liberar proximo reparo\n");
        printf("3 - Consultar fila\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ");

        if (opcao == 1) {
            Kart kart;
            lerTexto("Nome do kart: ", kart.nome, MAX_TEXTO);
            lerTexto("Tipo: ", kart.tipo, sizeof(kart.tipo));
            kart.durabilidade = limitar(lerInteiro("Durabilidade (1-100): "), 1, 100);
            lerTexto("Status (Danificado/Destruido): ", kart.status, sizeof(kart.status));
            enfileirarKart(&s->oficina, kart);
        } else if (opcao == 2) {
            Kart kart;
            if (desenfileirarKart(&s->oficina, &kart)) {
                strcpy(kart.status, "Operacional");
                kart.durabilidade = 100;
                printf("Kart reparado e liberado: %s.\n", kart.nome);
            } else {
                printf("Fila vazia.\n");
            }
        } else if (opcao == 3) {
            listarFilaOficina(&s->oficina);
        }
    } while (opcao != 0);
}

/* Menu do historico, armazenado pelo TAD pilha. */
static void menuHistorico(Sistema *s)
{
    int opcao;
    do {
        printf("\n=== Historico do Grande Premio ===\n");
        printf("1 - Registrar corrida concluida\n");
        printf("2 - Navegar historico recente\n");
        printf("3 - Ranking historico de vitorias\n");
        printf("4 - Pilotos com participacoes\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ");

        if (opcao == 1) {
            ResultadoCorrida r;
            Piloto *vencedor;
            lerTexto("Pista: ", r.pista, MAX_TEXTO);
            lerTexto("Vencedor: ", r.vencedor, MAX_TEXTO);
            lerTexto("Item mais usado: ", r.itemMaisUsado, MAX_TEXTO);
            r.acidentes = limitar(lerInteiro("Numero de acidentes: "), 0, 99);
            empilharHistorico(&s->historico, r);
            vencedor = buscarPiloto(s->pilotos, r.vencedor);
            if (vencedor != NULL) {
                vencedor->trofeus++;
                vencedor->pontos += 15;
                vencedor->participacoes++;
                vencedor->vitorias++;
            }
        } else if (opcao == 2) {
            listarHistorico(s->historico);
        } else if (opcao == 3) {
            rankingVitorias(s->pilotos);
        } else if (opcao == 4) {
            listarClassificacao(s->pilotos);
        }
    } while (opcao != 0);
}

/* Menu de campeonato e pontuacao. */
static void menuCampeonato(Sistema *s)
{
    int opcao;
    do {
        printf("\n=== Campeonato e Pontuacao ===\n");
        printf("1 - Atualizar pontuacao de piloto\n");
        printf("2 - Consultar classificacao\n");
        printf("3 - Consultar pontuacao individual\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ");

        if (opcao == 1) {
            char nome[MAX_TEXTO];
            Piloto *p;
            lerTexto("Piloto: ", nome, MAX_TEXTO);
            p = buscarPiloto(s->pilotos, nome);
            if (p == NULL) {
                printf("Piloto nao encontrado.\n");
            } else {
                p->pontos += limitar(lerInteiro("Pontos a somar: "), 0, 1000);
                p->participacoes++;
            }
        } else if (opcao == 2) {
            listarClassificacao(s->pilotos);
        } else if (opcao == 3) {
            char nome[MAX_TEXTO];
            Piloto *p;
            lerTexto("Piloto: ", nome, MAX_TEXTO);
            p = buscarPiloto(s->pilotos, nome);
            if (p == NULL) {
                printf("Piloto nao encontrado.\n");
            } else {
                printf("%s tem %d pontos.\n", p->nome, p->pontos);
            }
        }
    } while (opcao != 0);
}

/* Mostra o menu principal e chama cada modulo do sistema. */
void menuPrincipal(Sistema *s)
{
    int opcao;

    do {
        printf("\n=========================================\n");
        printf("      GRANDE PREMIO DO REINO COGUMELO\n");
        printf("=========================================\n");
        printf("1 - Central de Corridas\n");
        printf("2 - Registro de Pilotos\n");
        printf("3 - Arsenal de Itens\n");
        printf("4 - Historico do Grande Premio\n");
        printf("5 - Oficina do Professor E. Gadd\n");
        printf("6 - Campeonato e Pontuacao\n");
        printf("7 - Carregar dados de exemplo\n");
        printf("0 - Sair\n");
        opcao = lerInteiro("Opcao: ");

        if (opcao == 1) {
            menuCorridas(s);
        } else if (opcao == 2) {
            menuPilotos(s);
        } else if (opcao == 3) {
            menuItens(s);
        } else if (opcao == 4) {
            menuHistorico(s);
        } else if (opcao == 5) {
            menuOficina(s);
        } else if (opcao == 6) {
            menuCampeonato(s);
        } else if (opcao == 7) {
            carregarDadosExemplo(s);
            printf("Dados de exemplo carregados.\n");
        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}

/* Libera toda memoria dinamica usada pelos TADs. */
void liberarSistema(Sistema *s)
{
    liberarPilotos(s->pilotos);
    liberarItens(s->itens);
    liberarFilaOficina(&s->oficina);
    liberarHistorico(s->historico);
    s->pilotos = NULL;
    s->itens = NULL;
    s->historico = NULL;
}
