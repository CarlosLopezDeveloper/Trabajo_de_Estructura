#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#ifdef _MSC_VER
#include <crtdbg.h>
#endif

#include "ui/MenuConsola.h"

int main() {
    #ifdef _MSC_VER
    // Activa el reporte automático de fugas de memoria al terminar main()
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    #endif

    MenuConsola app;
    app.iniciar();

    return 0;
}