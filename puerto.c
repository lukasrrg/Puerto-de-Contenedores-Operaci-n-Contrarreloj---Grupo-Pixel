#include "puerto.h"
#include "simulador.h"

tMuelle* localizarMuelle(tLista *listaMuelles, const char *codMuelle)
{
    if (listaMuelles == NULL || *listaMuelles == NULL || codMuelle == NULL)
        return NULL;

    tNodo *nodo = *listaMuelles;
    while (nodo != NULL)
    {
        tMuelle *m = (tMuelle *)nodo->dato;
        if (strcmp(m->codigo, codMuelle) == 0)
            return m;
        nodo = nodo->sig;
    }
    return NULL;
}

tMuelle* buscarMuelleLibre(tLista *listaMuelles)
{
    if (listaMuelles == NULL || *listaMuelles == NULL)
        return NULL;

    tNodo *nodo = *listaMuelles;
    while (nodo != NULL)
    {
        tMuelle *m = (tMuelle *)nodo->dato;
        if (m->disponible == 1)
            return m;
        nodo = nodo->sig;
    }
    return NULL;
}

void asignarBuquesEnEspera(tPuerto *puerto)
{
    while (!colaVacia(&puerto->colaBuques))
    {
        tMuelle *muelleLibre = buscarMuelleLibre(&puerto->listaMuelles);
        if (muelleLibre == NULL)
            break;

        tBuque buqueSiguiente;
        memset(&buqueSiguiente, 0, sizeof(tBuque));
        if (sacarDeCola(&puerto->colaBuques, &buqueSiguiente, sizeof(tBuque)) == TODO_OK)
        {
            muelleLibre->disponible = 0;
            muelleLibre->buqueAtracado = buqueSiguiente;
            printf(" -> [ATRACO] El Buque %s salio de la cola y atraco en Muelle %s.\n",
                   buqueSiguiente.codigo, muelleLibre->codigo);
        }
    }
}

void registrarHistorial(tPuerto *puerto, int minInicio, int minFin, const char *op, const char *cont, const char *orig, const char *dest)
{
    tRegistroOperacion reg;
    memset(&reg, 0, sizeof(tRegistroOperacion));
    reg.minutoInicio = minInicio;
    reg.minutoFin = minFin;
    strncpy(reg.codigoOp, op, sizeof(reg.codigoOp) - 1);
    strncpy(reg.codContenedor, cont, sizeof(reg.codContenedor) - 1);
    strncpy(reg.origen, orig, sizeof(reg.origen) - 1);
    strncpy(reg.destino, dest, sizeof(reg.destino) - 1);

    insertarAlFinal(&puerto->historialOperaciones, &reg, sizeof(tRegistroOperacion));
}

int hayOperacionesValidas(const tPuerto *puerto, const tConfiguracion *config)
{
    int tiempoRestante = config->duracion_jornada_minutos - puerto->tiempoActual;

    // 1. Verificar si es posible DES (hay al menos 1 buque atracado con carga, 1 zona con espacio y tiempo suficiente)
    if (tiempoRestante >= config->tiempo_descarga_contenedor)
    {
        int hayBuqueConCarga = 0;
        tNodo *nm = puerto->listaMuelles;
        while (nm != NULL)
        {
            tMuelle *m = (tMuelle *)nm->dato;
            if (m->disponible == 0 && !colaVacia(&m->buqueAtracado.sigContenedor))
            {
                hayBuqueConCarga = 1;
                break;
            }
            nm = nm->sig;
        }

        int hayZonaConEspacio = 0;
        tNodo *nz = puerto->listaZonas;
        while (nz != NULL)
        {
            tZona *z = (tZona *)nz->dato;
            if (z->cantContenedores < z->capacidad)
            {
                hayZonaConEspacio = 1;
                break;
            }
            nz = nz->sig;
        }

        if (hayBuqueConCarga && hayZonaConEspacio)
            return 1;
    }

    // 2. Verificar si es posible REU (al menos 1 zona no vacia y otra zona distinta con espacio y tiempo suficiente)
    if (tiempoRestante >= config->tiempo_reubicacion_contenedor)
    {
        tNodo *nzOrig = puerto->listaZonas;
        while (nzOrig != NULL)
        {
            tZona *zo = (tZona *)nzOrig->dato;
            if (!pilaVacia(&zo->pila))
            {
                tNodo *nzDest = puerto->listaZonas;
                while (nzDest != NULL)
                {
                    tZona *zd = (tZona *)nzDest->dato;
                    if (strcmp(zo->codigo, zd->codigo) != 0 && zd->cantContenedores < zd->capacidad)
                        return 1;
                    nzDest = nzDest->sig;
                }
            }
            nzOrig = nzOrig->sig;
        }
    }

    // 3. Verificar si es posible ENT (hay camion esperando, su contenedor en tope de alguna zona y tiempo suficiente)
    if (tiempoRestante >= config->tiempo_carga_camion && !colaVacia(&puerto->colaCamiones))
    {
        tCamion frente;
        if (verPrimero(&puerto->colaCamiones, &frente, sizeof(tCamion)) == TODO_OK)
        {
            tNodo *nz = puerto->listaZonas;
            while (nz != NULL)
            {
                tZona *z = (tZona *)nz->dato;
                tContenedor tope;
                if (!pilaVacia(&z->pila) && verTope(&z->pila, &tope, sizeof(tContenedor)) == TODO_OK)
                {
                    if (strcmp(tope.codigo, frente.contenedorBuscado.codigo) == 0)
                        return 1;
                }
                nz = nz->sig;
            }
        }
    }

    return 0;
}

int hayCargaOCamionesPendientes(const tPuerto *puerto)
{
    if (!colaVacia(&puerto->colaCamiones) || !colaVacia(&puerto->colaBuques))
        return 1;

    tNodo *nm = puerto->listaMuelles;
    while (nm != NULL)
    {
        tMuelle *m = (tMuelle *)nm->dato;
        if (m->disponible == 0 && !colaVacia(&m->buqueAtracado.sigContenedor))
            return 1;
        nm = nm->sig;
    }

    return 0;
}

// VER (No consume tiempo)
void mostrarEstadoPuerto(const tPuerto *puerto)
{
    printf("\n=================== ESTADO DEL PUERTO ===================\n");
    printf(" Tiempo Actual (T): %d min\n", puerto->tiempoActual);
    printf(" Puntuacion Provisoria: %d pts\n", puerto->puntuacionProvisoria);
    printf("---------------------------------------------------------\n");

    // 1. Mostrar Muelles y proximo contenedor de cada buque atracado
    printf(" MUELLES\n");
    tNodo *nodoMuelle = puerto->listaMuelles;
    while (nodoMuelle != NULL)
    {
        tMuelle *m = (tMuelle *)nodoMuelle->dato;
        printf("  - Muelle %s: ", m->codigo);
        if (m->disponible == 1)
        {
            printf("Disponible\n");
        }
        else
        {
            tContenedor proxCont;
            if (verPrimero(&m->buqueAtracado.sigContenedor, &proxCont, sizeof(tContenedor)) == TODO_OK)
                printf("Ocupado por Buque %s (Proximo contenedor: %s)\n", m->buqueAtracado.codigo, proxCont.codigo);
            else
                printf("Ocupado por Buque %s (Sin contenedores)\n", m->buqueAtracado.codigo);
        }
        nodoMuelle = nodoMuelle->sig;
    }

    // Mostrar cantidad y codigos de buques esperando en cola
    int cantBuquesEspera = 0;
    tNodo *nodoB = puerto->colaBuques.pri;
    while (nodoB != NULL)
    {
        cantBuquesEspera++;
        nodoB = nodoB->sig;
    }
    printf("  Buques esperando en cola (%d): ", cantBuquesEspera);
    if (cantBuquesEspera == 0)
    {
        printf("Ninguno\n");
    }
    else
    {
        nodoB = puerto->colaBuques.pri;
        while (nodoB != NULL)
        {
            tBuque *b = (tBuque *)nodoB->dato;
            printf("%s%s", b->codigo, (nodoB->sig != NULL) ? ", " : "\n");
            nodoB = nodoB->sig;
        }
    }

    // 2. Mostrar TODO el contenido de las pilas de cada zona de almacenamiento
    printf("\n ZONAS DE ALMACENAMIENTO\n");
    tNodo *nodoZonaActual = puerto->listaZonas;

    if (nodoZonaActual == NULL)
    {
        printf("  No hay zonas configuradas.\n");
    }
    else
    {
        while (nodoZonaActual != NULL)
        {
            tZona *zona = (tZona *)nodoZonaActual->dato;
            printf("  - Zona %s (%d/%d): ", zona->codigo, zona->cantContenedores, zona->capacidad);

            if (pilaVacia(&zona->pila))
            {
                printf("[Vacia]\n");
            }
            else
            {
                tPila pilaAux;
                crearPila(&pilaAux);
                tContenedor contAux;

                printf("Tope -> ");
                while (!pilaVacia(&zona->pila))
                {
                    sacarDePila(&zona->pila, &contAux, sizeof(tContenedor));
                    printf("[%s] ", contAux.codigo);
                    ponerEnPila(&pilaAux, &contAux, sizeof(tContenedor));
                }
                while (!pilaVacia(&pilaAux))
                {
                    sacarDePila(&pilaAux, &contAux, sizeof(tContenedor));
                    ponerEnPila(&zona->pila, &contAux, sizeof(tContenedor));
                }
                printf("\n");
            }

            nodoZonaActual = nodoZonaActual->sig;
        }
    }

    // 3. Ventana de Planificacion (Hasta 3 camiones sin alterar la Cola)
    printf("\n VENTANA DE PLANIFICACION - CAMIONES EN ESPERA\n");
    if (colaVacia(&puerto->colaCamiones))
    {
        printf("  No hay camiones esperando.\n");
    }
    else
    {
        tNodo *nodoCamion = puerto->colaCamiones.pri;
        int contador = 1;

        while (nodoCamion != NULL && contador <= 3)
        {
            tCamion *camion = (tCamion *)nodoCamion->dato;
            printf("  %d) Camion %s -> Solicita Contenedor %s %s\n",
                   contador,
                   camion->codigo,
                   camion->contenedorBuscado.codigo,
                   (contador == 1) ? "<- FRENTE A ATENDER" : "");

            nodoCamion = nodoCamion->sig;
            contador++;
        }
    }
    printf("=========================================================\n\n");
}

// ENT (Se ejecuta en T_fin)
int entregarContenedor(tPuerto *puerto, int minInicio, int minFin)
{
    tCamion camion;
    tNodo *nodoZonaActual = puerto->listaZonas;
    tZona *zonaActual;
    tContenedor contenedorActual;

    if (colaVacia(&puerto->colaCamiones))
        return CONTENEDOR_NO_ENCONTRADO;

    verPrimero(&puerto->colaCamiones, &camion, sizeof(tCamion));

    while (nodoZonaActual != NULL)
    {
        zonaActual = (tZona *)nodoZonaActual->dato;

        if (!pilaVacia(&zonaActual->pila))
        {
            if (verTope(&zonaActual->pila, &contenedorActual, sizeof(tContenedor)) == TODO_OK)
            {
                if (strcmp(contenedorActual.codigo, camion.contenedorBuscado.codigo) == 0)
                {
                    sacarDePila(&zonaActual->pila, &contenedorActual, sizeof(tContenedor));
                    zonaActual->cantContenedores--;
                    sacarDeCola(&puerto->colaCamiones, &camion, sizeof(tCamion));

                    puerto->puntuacionProvisoria += 10;
                    puerto->operacionesRealizadas++;
                    puerto->contenedoresEntregados++;

                    registrarHistorial(puerto, minInicio, minFin, "ENT", contenedorActual.codigo, zonaActual->codigo, camion.codigo);
                    return TODO_OK;
                }
            }
        }
        nodoZonaActual = nodoZonaActual->sig;
    }

    return CONTENEDOR_NO_ENCONTRADO;
}

// DES (Se ejecuta en T_fin, aplica consecuencias primero sin atracar buques nuevos aun)
int descargar(tPuerto *puerto, const tConfiguracion *config, const char *codMuelle, const char *codZona, int minInicio, int minFin)
{
    tMuelle *muelle = localizarMuelle(&puerto->listaMuelles, codMuelle);
    if (muelle == NULL || muelle->disponible == 1)
    {
        printf("\n[ERROR] El muelle %s esta libre o no existe.\n", codMuelle);
        return OPCION_NO_VALIDA;
    }

    tNodo *nodoZona = localizarZona(&puerto->listaZonas, codZona);
    if (nodoZona == NULL)
    {
        printf("\n[ERROR] La zona %s no existe.\n", codZona);
        return OPCION_NO_VALIDA;
    }

    tZona *zonaDestino = (tZona *)nodoZona->dato;

    // Validar capacidad real configurada de la zona
    if (zonaDestino->cantContenedores >= zonaDestino->capacidad)
    {
        printf("\n[ERROR] La Zona %s esta llena (cap=%d).\n", codZona, zonaDestino->capacidad);
        return OPCION_NO_VALIDA;
    }

    // Verificar primero sin extraer por si fallara ponerEnPila
    tContenedor contenedorExtraido;
    memset(&contenedorExtraido, 0, sizeof(tContenedor));
    if (verPrimero(&muelle->buqueAtracado.sigContenedor, &contenedorExtraido, sizeof(tContenedor)) != TODO_OK)
    {
        printf("\n[ERROR] El buque en %s no tiene mas contenedores para descargar.\n", codMuelle);
        return OPCION_NO_VALIDA;
    }

    if (ponerEnPila(&zonaDestino->pila, &contenedorExtraido, sizeof(tContenedor)) != TODO_OK)
    {
        printf("\n[ERROR] No se pudo apilar el contenedor en la Zona %s.\n", codZona);
        return OPCION_NO_VALIDA;
    }

    // Extraer definitivamente de la cola del buque
    sacarDeCola(&muelle->buqueAtracado.sigContenedor, &contenedorExtraido, sizeof(tContenedor));
    zonaDestino->cantContenedores++;
    puerto->operacionesRealizadas++;

    registrarHistorial(puerto, minInicio, minFin, "DES", contenedorExtraido.codigo, muelle->buqueAtracado.codigo, codZona);

    printf("\n -> [DESCARGA OK] Contenedor %s descargado de %s (%s) a Zona %s (T=%d -> T=%d min).\n",
           contenedorExtraido.codigo, codMuelle, muelle->buqueAtracado.codigo, codZona, minInicio, minFin);

    // Chequeo de zarpe automatico al vaciar buque (+5 puntos)
    if (colaVacia(&muelle->buqueAtracado.sigContenedor))
    {
        puerto->puntuacionProvisoria += 5;
        puerto->buquesDescargados++;
        printf(" -> [ZARPE] El Buque %s completo su descarga y zarpo del Muelle %s (+5 pts).\n", muelle->buqueAtracado.codigo, codMuelle);

        muelle->disponible = 1;
        memset(&muelle->buqueAtracado, 0, sizeof(tBuque));
    }

    return TODO_OK;
}

// REU (Se ejecuta en T_fin)
int reubicar(tPuerto *puerto, const char *codZonaOrigen, const char *codZonaDestino, int minInicio, int minFin)
{
    if (strcmp(codZonaOrigen, codZonaDestino) == 0)
    {
        printf("\n[ERROR] No se puede reubicar en la misma zona (%s).\n", codZonaOrigen);
        return OPCION_NO_VALIDA;
    }

    tNodo *nodoRetirar = localizarZona(&puerto->listaZonas, codZonaOrigen);
    tNodo *nodoInsertar = localizarZona(&puerto->listaZonas, codZonaDestino);

    if (nodoRetirar == NULL || nodoInsertar == NULL)
    {
        printf("\n[ERROR] Una o ambas zonas (%s, %s) no existen.\n", codZonaOrigen, codZonaDestino);
        return OPCION_NO_VALIDA;
    }

    tZona *zRetirar = (tZona *)nodoRetirar->dato;
    tZona *zInsertar = (tZona *)nodoInsertar->dato;

    if (pilaVacia(&zRetirar->pila))
    {
        printf("\n[ERROR] La zona de origen %s esta vacia.\n", codZonaOrigen);
        return OPCION_NO_VALIDA;
    }

    if (zInsertar->cantContenedores >= zInsertar->capacidad)
    {
        printf("\n[ERROR] La zona de destino %s esta llena (cap=%d).\n", codZonaDestino, zInsertar->capacidad);
        return OPCION_NO_VALIDA;
    }

    tContenedor container;
    memset(&container, 0, sizeof(tContenedor));

    if (sacarDePila(&zRetirar->pila, &container, sizeof(tContenedor)) == TODO_OK)
    {
        if (ponerEnPila(&zInsertar->pila, &container, sizeof(tContenedor)) != TODO_OK)
        {
            // Rollback: devolver el contenedor a la zona origen si falla apilar
            ponerEnPila(&zRetirar->pila, &container, sizeof(tContenedor));
            printf("\n[ERROR] Fallo al apilar en %s. Operacion cancelada sin cambios.\n", codZonaDestino);
            return OPCION_NO_VALIDA;
        }

        zRetirar->cantContenedores--;
        zInsertar->cantContenedores++;
        puerto->operacionesRealizadas++;
        puerto->reorganizacionesRealizadas++;

        registrarHistorial(puerto, minInicio, minFin, "REU", container.codigo, codZonaOrigen, codZonaDestino);

        return TODO_OK;
    }

    return OPCION_NO_VALIDA;
}

void liberarMemoriaPuerto(tPuerto *puerto)
{
    if (puerto == NULL)
        return;

    // 1. Liberar pilas de contenedores de cada zona y la lista de zonas
    tNodo *nodoZona = puerto->listaZonas;
    while (nodoZona != NULL)
    {
        tZona *z = (tZona *)nodoZona->dato;
        vaciarPila(&z->pila);
        nodoZona = nodoZona->sig;
    }
    vaciarLista(&puerto->listaZonas);

    // 2. Liberar colas de contenedores de buques atracados y la lista de muelles
    tNodo *nodoMuelle = puerto->listaMuelles;
    while (nodoMuelle != NULL)
    {
        tMuelle *m = (tMuelle *)nodoMuelle->dato;
        if (m->disponible == 0)
        {
            vaciarCola(&m->buqueAtracado.sigContenedor);
        }
        nodoMuelle = nodoMuelle->sig;
    }
    vaciarLista(&puerto->listaMuelles);

    // 3. Liberar contenedores pendientes dentro de los buques en cola
    while (!colaVacia(&puerto->colaBuques))
    {
        tBuque b;
        sacarDeCola(&puerto->colaBuques, &b, sizeof(tBuque));
        vaciarCola(&b.sigContenedor);
    }
    vaciarCola(&puerto->colaBuques);

    // 4. Liberar cola de camiones e historial de operaciones
    vaciarCola(&puerto->colaCamiones);
    vaciarLista(&puerto->historialOperaciones);
}

int proximoMinutoEvento(FILE *archEscenario, int tiempoActual, int duracionJornada)
{
    if (archEscenario == NULL)
        return -1;

    char linea[200];
    int tiempoArribo;
    int minT = -1;
    long pos = ftell(archEscenario);

    rewind(archEscenario);
    while (fgets(linea, sizeof(linea), archEscenario) != NULL)
    {
        if (linea[0] == 'B' || linea[0] == 'K')
        {
            if (sscanf(linea, "%*[^;];T=%d;", &tiempoArribo) == 1)
            {
                if (tiempoArribo > tiempoActual && tiempoArribo <= duracionJornada)
                {
                    if (minT == -1 || tiempoArribo < minT)
                        minT = tiempoArribo;
                }
            }
        }
    }

    fseek(archEscenario, pos, SEEK_SET);
    return minT;
}
