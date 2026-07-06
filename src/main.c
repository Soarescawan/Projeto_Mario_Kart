#include "sistema.h"

/* Cria o sistema, abre o menu principal e libera a memoria antes de sair. */
int main(void)
{
    Sistema sistema;

    inicializarSistema(&sistema);
    menuPrincipal(&sistema);
    liberarSistema(&sistema);

    return 0;
}
