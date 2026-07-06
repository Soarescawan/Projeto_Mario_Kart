# Mario Kart: Grande Premio do Reino Cogumelo

Sistema em C para o trabalho final de Algoritmos e Estruturas de Dados I.

## Como compilar e executar

```bash
make
make run
```

## Estruturas usadas

- `pilotos.h/.c`: TAD de pilotos usando arvore AVL.
- `corridas.h/.c`: TAD de corridas usando heap maximo.
- `itens.h/.c`: TAD de arsenal usando lista encadeada.
- `oficina.h/.c`: TAD de oficina usando fila.
- `historico.h/.c`: TAD de historico usando pilha.
- `sistema.h/.c`: integra os TADs e mostra os menus.

Cada `.h` declara a estrutura de dados e as operacoes publicas do TAD. Cada `.c`
guarda a implementacao das operacoes.

## Modulos implementados

- Central de Corridas
- Registro de Pilotos
- Arsenal de Itens
- Historico do Grande Premio
- Oficina do Professor E. Gadd
- Campeonato e Pontuacao

Use a opcao `7 - Carregar dados de exemplo` no menu principal para testar o sistema rapidamente.
