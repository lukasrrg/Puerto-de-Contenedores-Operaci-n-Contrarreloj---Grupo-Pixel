#include "simulador.h"
#include "puerto.h"

// Pantallas del juego
void pantallaInicial(int *estadoDeJuego)
{
    int caracter;

    printf("Puerto de Contenedores - Operacion Contrarreloj\nGrupo Pixel\n");
    printf("\nIngrese...");
    printf("\n1 para JUGAR");
    printf("\n2 para ver ESTADISTICAS");
    printf("\n0 para SALIR");

    do
    {
        printf("\n...");
        scanf("%d", estadoDeJuego);

        while ((caracter = getchar()) != '\n' && caracter != EOF);

        if (*estadoDeJuego < SALIR || *estadoDeJuego > ESTADISTICAS)
            printf("Opcion no valida");
    }
    while (*estadoDeJuego < SALIR || *estadoDeJuego > ESTADISTICAS);
}

int ingresarNombreOperador(char *nombreDestino)
{
    char operador[100];
    int esValido = OPCION_NO_VALIDA;
    char *pSalto;

    while (esValido == OPCION_NO_VALIDA)
    {
        printf("\nIngrese su nombre (maximo %d caracteres): ", TAM_MAX_NOMBRE_OPERADOR - 1);

        if (fgets(operador, sizeof(operador), stdin) != NULL)
        {
            pSalto = strchr(operador, '\n');
            if (pSalto)
                *pSalto = '\0';

            if (strlen(operador) == 0)
                printf("[ERROR] No se ingreso nombre.\n");
            else if (strlen(operador) >= TAM_MAX_NOMBRE_OPERADOR)
                printf("[ERROR] El nombre excede el limite de %d caracteres.\n", TAM_MAX_NOMBRE_OPERADOR - 1);
            else
            {
                strcpy(nombreDestino, operador);
                esValido = OPCION_VALIDA;
            }
        }

        stringMayuscula(nombreDestino);
    }

    return TODO_OK;
}

// Avanza minuto a minuto procesando arribos intermedios sin saltearse ninguno.
// Si procesarUltimoMinuto == 0, detiene el procesamiento en T_fin - 1 para que
// en T_fin primero se apliquen las consecuencias de la operacion y luego los arribos de T_fin.
void avanzarRelojMinutoAMinuto(FILE *archEscenario, tPuerto *puerto, int minutosAAvanzar, int procesarUltimoMinuto)
{
    for (int step = 1; step <= minutosAAvanzar; step++)
    {
        puerto->tiempoActual++;
        if (step < minutosAAvanzar || procesarUltimoMinuto)
        {
            if (archEscenario != NULL)
            {
                procesarArribosDelMinuto(archEscenario, puerto, 1);
            }
            puerto->tiempoAnterior = puerto->tiempoActual;
        }
    }
}

void jornadaOperativa(tPuerto *puerto, tConfiguracion *configuracion, char *nombreOp, tArbol *arbolEstadisticas)
{
    char lineaComando[100];
    char comando[10];
    int jornadaActiva = JORNADA_ACTIVA;

    // 1. Generar escenario puerto.txt desde config.txt al iniciar nueva jornada
    generarEscenario(configuracion);

    // 2. Asegurar persistencia previa del ABB y alta inmediata del operador si no existe
    registrarOperadorAlInicio(arbolEstadisticas, nombreOp);

    FILE *archEscenario = fopen("puerto.txt", "rt");

    system("cls"); // Limpia la configuracion inicial al comenzar la jornada

    while (jornadaActiva && puerto->tiempoActual < configuracion->duracion_jornada_minutos)
    {
        // Procesar arribos del minuto actual SOLO si el reloj avanzo (evita duplicados en VER o comando invalido)
        if (puerto->tiempoActual != puerto->tiempoAnterior)
        {
            if (archEscenario != NULL)
            {
                procesarArribosDelMinuto(archEscenario, puerto, 1);
            }
            puerto->tiempoAnterior = puerto->tiempoActual;
        }

        int hayFuturos = quedanEventosFuturos(archEscenario, puerto->tiempoActual, configuracion->duracion_jornada_minutos);
        int hayPendientes = hayCargaOCamionesPendientes(puerto);

        // Evaluar finalizacion normal anticipada
        if (!hayFuturos && !hayPendientes)
        {
            printf("\n=== FINALIZACION NORMAL ANTICIPADA (T = %d min) ===\n", puerto->tiempoActual);
            printf("Todos los buques fueron descargados, todos los camiones atendidos y no quedan eventos futuros.\n");
            break;
        }

        // Evaluar si hay operaciones validas disponibles
        if (!hayOperacionesValidas(puerto, configuracion))
        {
            if (hayFuturos)
            {
                int Tsiguiente = proximoMinutoEvento(archEscenario, puerto->tiempoActual, configuracion->duracion_jornada_minutos);

                if (Tsiguiente == -1)
                {
                    printf("\n=== BLOQUEO OPERATIVO DETECTADO (T = %d min) ===\n", puerto->tiempoActual);
                    printf("No existen operaciones validas posibles ni eventos futuros.\n");
                    break;
                }

                printf("\n[AVANCE AUTOMATICO] Sin operaciones validas en T=%d. Saltando a T=%d...\n", puerto->tiempoActual, Tsiguiente);
                puerto->tiempoActual = Tsiguiente;

                if (archEscenario != NULL)
                {
                    procesarArribosDelMinuto(archEscenario, puerto, 1);
                }
                puerto->tiempoAnterior = puerto->tiempoActual;

                // Re-evaluar condiciones luego del avance automatico
                if (puerto->tiempoActual >= configuracion->duracion_jornada_minutos)
                    break;

                if (!hayOperacionesValidas(puerto, configuracion) &&
                    !quedanEventosFuturos(archEscenario, puerto->tiempoActual, configuracion->duracion_jornada_minutos))
                {
                    printf("\n=== BLOQUEO OPERATIVO DETECTADO (T = %d min) ===\n", puerto->tiempoActual);
                    printf("No existen operaciones validas posibles ni eventos futuros.\n");
                    break;
                }
            }
            else
            {
                // No hay operaciones validas ni eventos futuros -> Bloqueo operativo
                printf("\n=== BLOQUEO OPERATIVO DETECTADO (T = %d min) ===\n", puerto->tiempoActual);
                printf("No existen operaciones validas posibles ni eventos futuros.\n");
                break;
            }
        }

        printf("\n=== MINUTO ACTUAL T = %d / %d min | Puntos: %d ===\n",
               puerto->tiempoActual, configuracion->duracion_jornada_minutos, puerto->puntuacionProvisoria);

        // Informar proximo contenedor de cada buque atracado antes de pedir comandos
        tNodo *nodoM = puerto->listaMuelles;
        while (nodoM != NULL)
        {
            tMuelle *m = (tMuelle *)nodoM->dato;
            if (m->disponible == 0)
            {
                tContenedor prox;
                if (verPrimero(&m->buqueAtracado.sigContenedor, &prox, sizeof(tContenedor)) == TODO_OK)
                {
                    printf("  [Muelle %s] Buque %s -> Proximo contenedor a descargar: %s\n",
                           m->codigo, m->buqueAtracado.codigo, prox.codigo);
                }
            }
            nodoM = nodoM->sig;
        }

        printf("\nComandos: VER | DES <muelle> <zona> | REU <orig> <dest> | ENT | ESP | SALIR\n");
        printf("<%s> OPERADOR> ", nombreOp);

        if (fgets(lineaComando, sizeof(lineaComando), stdin) != NULL)
        {
            system("cls"); // Limpia la pantalla apenas se ingresa el comando (sin pedir otro Enter)

            if (sscanf(lineaComando, "%s", comando) == 1)
            {
                stringMayuscula(comando);

                // VER (no consume tiempo, no modifica estructuras)
                if (strcmp(comando, "VER") == 0)
                {
                    mostrarEstadoPuerto(puerto);
                }
                // DES
                else if (strcmp(comando, "DES") == 0)
                {
                    char codMuelle[TAM_COD_MUELLE];
                    char codZona[TAM_COD_ZONA];

                    if (sscanf(lineaComando, "%*s %s %s", codMuelle, codZona) == 2)
                    {
                        stringMayuscula(codMuelle);
                        stringMayuscula(codZona);

                        int duracion = configuracion->tiempo_descarga_contenedor;
                        int minInicio = puerto->tiempoActual;
                        int minFin = minInicio + duracion;

                        // Validar que no supere el limite (valido si termina exactamente en el limite: <=)
                        if (minFin > configuracion->duracion_jornada_minutos)
                        {
                            printf("\n[ERROR] Tiempo insuficiente para DES (terminaria en T=%d > %d min).\n",
                                   minFin, configuracion->duracion_jornada_minutos);
                        }
                        else
                        {
                            // Validar precondiciones antes de avanzar el reloj
                            tMuelle *m = localizarMuelle(&puerto->listaMuelles, codMuelle);
                            tNodo *nz = localizarZona(&puerto->listaZonas, codZona);
                            tZona *z = (nz != NULL) ? (tZona *)nz->dato : NULL;

                            if (m == NULL || m->disponible == 1 || colaVacia(&m->buqueAtracado.sigContenedor))
                            {
                                printf("\n[ERROR] El muelle %s no existe, esta libre o su buque no tiene contenedores.\n", codMuelle);
                            }
                            else if (z == NULL)
                            {
                                printf("\n[ERROR] La zona %s no existe.\n", codZona);
                            }
                            else if (z->cantContenedores >= z->capacidad)
                            {
                                printf("\n[ERROR] La zona %s alcanzo su capacidad maxima (%d).\n", codZona, configuracion->cap_max_pila);
                            }
                            else
                            {
                                // 1. Avanzar minutos intermedios procesando arribos sin interrumpir
                                avanzarRelojMinutoAMinuto(archEscenario, puerto, duracion, 0);

                                // 2. Aplicar consecuencias exactamente en T_fin (sin asignar buques en espera todavia)
                                descargar(puerto, configuracion, codMuelle, codZona, minInicio, minFin);

                                // 3. Procesar arribos exactamente en T_fin (sin atracar buques recien llegados antes de tiempo)
                                if (archEscenario != NULL)
                                {
                                    procesarArribosDelMinuto(archEscenario, puerto, 0);
                                }
                                puerto->tiempoAnterior = puerto->tiempoActual;

                                // 4. Asignar buques esperando a muelles libres
                                asignarBuquesEnEspera(puerto);
                            }
                        }
                    }
                    else
                    {
                        printf("\n[ERROR] Sintaxis incorrecta. Uso: DES <muelle> <zona> (Ej: DES M1 Z1)\n");
                    }
                }
                // REU
                else if (strcmp(comando, "REU") == 0)
                {
                    char codZonaOrig[TAM_COD_ZONA];
                    char codZonaDest[TAM_COD_ZONA];

                    if (sscanf(lineaComando, "%*s %s %s", codZonaOrig, codZonaDest) == 2)
                    {
                        stringMayuscula(codZonaOrig);
                        stringMayuscula(codZonaDest);

                        int duracion = configuracion->tiempo_reubicacion_contenedor;
                        int minInicio = puerto->tiempoActual;
                        int minFin = minInicio + duracion;

                        if (minFin > configuracion->duracion_jornada_minutos)
                        {
                            printf("\n[ERROR] Tiempo insuficiente para REU (terminaria en T=%d > %d min).\n",
                                   minFin, configuracion->duracion_jornada_minutos);
                        }
                        else if (strcmp(codZonaOrig, codZonaDest) == 0)
                        {
                            printf("\n[ERROR] No se puede reubicar un contenedor dentro de la misma zona (%s).\n", codZonaOrig);
                        }
                        else
                        {
                            tNodo *nOrig = localizarZona(&puerto->listaZonas, codZonaOrig);
                            tNodo *nDest = localizarZona(&puerto->listaZonas, codZonaDest);

                            if (nOrig == NULL || nDest == NULL)
                            {
                                printf("\n[ERROR] Una o ambas zonas (%s, %s) no existen.\n", codZonaOrig, codZonaDest);
                            }
                            else
                            {
                                tZona *zOrig = (tZona *)nOrig->dato;
                                tZona *zDest = (tZona *)nDest->dato;

                                if (pilaVacia(&zOrig->pila))
                                {
                                    printf("\n[ERROR] La zona de origen %s esta vacia.\n", codZonaOrig);
                                }
                                else if (zDest->cantContenedores >= zDest->capacidad)
                                {
                                    printf("\n[ERROR] La zona de destino %s esta llena (cap=%d).\n", codZonaDest, zDest->capacidad);
                                }
                                else
                                {
                                    // 1. Avanzar minutos intermedios
                                    avanzarRelojMinutoAMinuto(archEscenario, puerto, duracion, 0);

                                    // 2. Aplicar consecuencias en T_fin
                                    if (reubicar(puerto, codZonaOrig, codZonaDest, minInicio, minFin) == TODO_OK)
                                    {
                                        printf("\n -> [REUBICACION OK] Contenedor movido de %s a %s (T=%d -> T=%d min).\n",
                                               codZonaOrig, codZonaDest, minInicio, minFin);
                                    }

                                    // 3. Procesar arribos de T_fin
                                    if (archEscenario != NULL)
                                    {
                                        procesarArribosDelMinuto(archEscenario, puerto, 0);
                                    }
                                    puerto->tiempoAnterior = puerto->tiempoActual;

                                    // 4. Asignar buques esperando a muelles libres
                                    asignarBuquesEnEspera(puerto);
                                }
                            }
                        }
                    }
                    else
                    {
                        printf("\n[ERROR] Sintaxis incorrecta. Uso: REU <zonaOrigen> <zonaDestino> (Ej: REU Z1 Z2)\n");
                    }
                }
                // ENT
                else if (strcmp(comando, "ENT") == 0)
                {
                    int duracion = configuracion->tiempo_carga_camion;
                    int minInicio = puerto->tiempoActual;
                    int minFin = minInicio + duracion;

                    if (minFin > configuracion->duracion_jornada_minutos)
                    {
                        printf("\n[ERROR] Tiempo insuficiente para ENT (terminaria en T=%d > %d min).\n",
                               minFin, configuracion->duracion_jornada_minutos);
                    }
                    else if (colaVacia(&puerto->colaCamiones))
                    {
                        printf("\n[ERROR] No hay camiones esperando en la cola.\n");
                    }
                    else
                    {
                        // Verificar previamente si el contenedor buscado esta en el tope de alguna zona
                        tCamion frente;
                        verPrimero(&puerto->colaCamiones, &frente, sizeof(tCamion));
                        int disponibleEnTope = 0;

                        tNodo *nz = puerto->listaZonas;
                        while (nz != NULL)
                        {
                            tZona *z = (tZona *)nz->dato;
                            tContenedor tope;
                            if (!pilaVacia(&z->pila) && verTope(&z->pila, &tope, sizeof(tContenedor)) == TODO_OK)
                            {
                                if (strcmp(tope.codigo, frente.contenedorBuscado.codigo) == 0)
                                {
                                    disponibleEnTope = 1;
                                    break;
                                }
                            }
                            nz = nz->sig;
                        }

                        if (!disponibleEnTope)
                        {
                            printf("\n[ERROR] El contenedor %s solicitado por %s no esta en el tope de ninguna zona.\n",
                                   frente.contenedorBuscado.codigo, frente.codigo);
                        }
                        else
                        {
                            // 1. Avanzar minutos intermedios
                            avanzarRelojMinutoAMinuto(archEscenario, puerto, duracion, 0);

                            // 2. Aplicar consecuencias en T_fin (+10 pts una sola vez dentro de entregarContenedor)
                            if (entregarContenedor(puerto, minInicio, minFin) == TODO_OK)
                            {
                                printf("\n -> [ENTREGA OK] Contenedor %s entregado al camion %s (+10 pts | T=%d -> T=%d min).\n",
                                       frente.contenedorBuscado.codigo, frente.codigo, minInicio, minFin);
                            }

                            // 3. Procesar arribos de T_fin
                            if (archEscenario != NULL)
                            {
                                procesarArribosDelMinuto(archEscenario, puerto, 0);
                            }
                            puerto->tiempoAnterior = puerto->tiempoActual;

                            // 4. Asignar buques esperando a muelles libres
                            asignarBuquesEnEspera(puerto);
                        }
                    }
                }
                // ESP
                else if (strcmp(comando, "ESP") == 0)
                {
                    int minInicio = puerto->tiempoActual;
                    int minFin = minInicio + 1;
                    puerto->tiempoActual++;
                    puerto->operacionesRealizadas++;
                    registrarHistorial(puerto, minInicio, minFin, "ESP", "-", "-", "-");
                }
                // SALIR
                else if (strcmp(comando, "SALIR") == 0)
                {
                    jornadaActiva = FIN_DE_JORNADA;
                }
                else
                {
                    printf("\n[ERROR] Comando no reconocido. Intente VER, DES, REU, ENT, ESP o SALIR.\n");
                }
            }
        }
    }

    if (archEscenario != NULL)
    {
        fclose(archEscenario);
    }

    if (puerto->tiempoActual >= configuracion->duracion_jornada_minutos)
    {
        printf("\n=== TIEMPO LIMITE ALCANZADO: FIN DE LA JORNADA (T = %d min) ===\n", puerto->tiempoActual);
    }

    finalizarJornada(puerto, arbolEstadisticas, nombreOp);
}

// Auxiliar para ordenar ranking de operadores por puntajeAcumulado descendente
void recolectarOperadoresRec(tArbol pa, tOperador *vec, int *cant, int maxElems)
{
    if (pa == NULL || *cant >= maxElems)
        return;

    recolectarOperadoresRec(pa->izq, vec, cant, maxElems);
    if (*cant < maxElems)
    {
        vec[*cant] = *(tOperador *)(pa->dato);
        (*cant)++;
    }
    recolectarOperadoresRec(pa->der, vec, cant, maxElems);
}

int cmpRankingOperadores(const void *a, const void *b)
{
    const tOperador *op1 = (const tOperador *)a;
    const tOperador *op2 = (const tOperador *)b;
    if (op2->puntajeAcumulado != op1->puntajeAcumulado)
        return op2->puntajeAcumulado - op1->puntajeAcumulado;
    return op2->maxPuntaje - op1->maxPuntaje;
}

void mostrarPantallaEstadisticas(void)
{
    printf("\n=================== RANKING DE OPERADORES ===================\n");
    printf("  Pos | Operador        | Partidas | Acumulado | Maximo\n");
    printf("-------------------------------------------------------------\n");

    tArbol arbolOps;
    crearArbol(&arbolOps);
    cargarArbolDesdeArchivo(&arbolOps, "operadores.dat");

    tOperador ranking[200];
    int totalOps = 0;
    recolectarOperadoresRec(arbolOps, ranking, &totalOps, 200);

    if (totalOps == 0)
    {
        printf("  [INFO] No hay estadisticas registradas todavia.\n");
    }
    else
    {
        qsort(ranking, totalOps, sizeof(tOperador), cmpRankingOperadores);
        for (int i = 0; i < totalOps; i++)
        {
            printf("  %-3d | %-15s | %-8d | %-9d | %d pts\n",
                   i + 1,
                   ranking[i].nombre,
                   ranking[i].partidasJugadas,
                   ranking[i].puntajeAcumulado,
                   ranking[i].maxPuntaje);
        }
    }

    printf("=============================================================\n");
    printf("\nPresione Enter para volver al menu principal...");
    getchar();
}

void cargarArbolDesdeArchivo(tArbol *pa, const char *nombreArch)
{
    if (pa == NULL || nombreArch == NULL)
        return;

    FILE *arch = fopen(nombreArch, "rb");
    if (arch == NULL)
        return;

    tOperador opBuffer;
    while (fread(&opBuffer, sizeof(tOperador), 1, arch) == 1)
    {
        if (buscarClave(pa, &opBuffer, cmpOperadorNombre) == NULL)
        {
            insertarEnArbol(pa, &opBuffer, sizeof(tOperador), cmpOperadorNombre);
        }
    }

    fclose(arch);
}

void registrarOperadorAlInicio(tArbol *pa, const char *nombreOp)
{
    if (pa == NULL || nombreOp == NULL)
        return;

    tOperador claveBusqueda;
    memset(&claveBusqueda, 0, sizeof(tOperador));
    strncpy(claveBusqueda.nombre, nombreOp, sizeof(claveBusqueda.nombre) - 1);

    tNodoA **nodoEncontrado = buscarClave(pa, &claveBusqueda, cmpOperadorNombre);
    if (nodoEncontrado == NULL || *nodoEncontrado == NULL)
    {
        tOperador nuevoOp;
        memset(&nuevoOp, 0, sizeof(tOperador));
        strncpy(nuevoOp.nombre, nombreOp, sizeof(nuevoOp.nombre) - 1);
        nuevoOp.partidasJugadas = 0;
        nuevoOp.maxPuntaje = 0;
        nuevoOp.puntajeAcumulado = 0;

        insertarEnArbol(pa, &nuevoOp, sizeof(tOperador), cmpOperadorNombre);

        FILE *archBin = fopen("operadores.dat", "wb");
        if (archBin != NULL)
        {
            guardarArbolEnArchivoRec(*pa, archBin);
            fclose(archBin);
        }
    }
}

void actualizarEstadisticasOperador(tArbol *pa, const char *nombreOp, int puntajeObtenido)
{
    if (pa == NULL || nombreOp == NULL)
        return;

    tOperador claveBusqueda;
    memset(&claveBusqueda, 0, sizeof(tOperador));
    strncpy(claveBusqueda.nombre, nombreOp, sizeof(claveBusqueda.nombre) - 1);

    tNodoA **nodoEncontrado = buscarClave(pa, &claveBusqueda, cmpOperadorNombre);

    if (nodoEncontrado != NULL && *nodoEncontrado != NULL)
    {
        tOperador *opExistente = (tOperador *)((*nodoEncontrado)->dato);
        opExistente->partidasJugadas++;
        opExistente->puntajeAcumulado += puntajeObtenido;

        if (opExistente->partidasJugadas == 1 || puntajeObtenido > opExistente->maxPuntaje)
        {
            opExistente->maxPuntaje = puntajeObtenido;
        }
    }
    else
    {
        tOperador nuevoOp;
        memset(&nuevoOp, 0, sizeof(tOperador));
        strncpy(nuevoOp.nombre, nombreOp, sizeof(nuevoOp.nombre) - 1);
        nuevoOp.partidasJugadas = 1;
        nuevoOp.maxPuntaje = puntajeObtenido;
        nuevoOp.puntajeAcumulado = puntajeObtenido;

        insertarEnArbol(pa, &nuevoOp, sizeof(tOperador), cmpOperadorNombre);
    }
}

int leerArchivoConfiguracion(tConfiguracion *configuracion)
{
    FILE *archivo = fopen("config.txt", "rt");
    if (archivo == NULL)
        return ARCHIVO_NO_ENCONTRADO;

    char linea[128];
    char clave[60];
    int valor;

    while (fgets(linea, sizeof(linea), archivo) != NULL)
    {
        if (linea[0] == '\n' || linea[0] == '\r' || linea[0] == '#')
            continue;

        if (sscanf(linea, "%s %d", clave, &valor) == 2)
        {
            if (strcmp(clave, "cap_max_pila") == 0)
                configuracion->cap_max_pila = valor;
            else if (strcmp(clave, "tiempo_descarga_contenedor") == 0)
                configuracion->tiempo_descarga_contenedor = valor;
            else if (strcmp(clave, "tiempo_reubicacion_contenedor") == 0)
                configuracion->tiempo_reubicacion_contenedor = valor;
            else if (strcmp(clave, "tiempo_carga_camion") == 0)
                configuracion->tiempo_carga_camion = valor;
            else if (strcmp(clave, "duracion_jornada_minutos") == 0)
                configuracion->duracion_jornada_minutos = valor;
            else if (strcmp(clave, "cantidad_muelles") == 0)
                configuracion->cantidad_muelles = valor;
            else if (strcmp(clave, "cantidad_zonas") == 0 || strcmp(clave, "cantidad_zonas_almacenamiento") == 0)
                configuracion->cantidad_zonas = valor;
            else if (strcmp(clave, "maximo_buques") == 0)
                configuracion->maximo_buques = valor;
            else if (strcmp(clave, "maximo_camion") == 0 || strcmp(clave, "maximo_camiones") == 0)
                configuracion->maximo_camion = valor;
            else if (strcmp(clave, "maximo_contenedores_por_buque") == 0)
                configuracion->maximo_contenedores_por_buque = valor;
        }
    }

    fclose(archivo);
    return TODO_OK;
}

void configuracionMostrar(tConfiguracion *config)
{
    printf("cap_max_pila %d\n", config->cap_max_pila);
    printf("tiempo_descarga_contenedor %d\n", config->tiempo_descarga_contenedor);
    printf("tiempo_reubicacion_contenedor %d\n", config->tiempo_reubicacion_contenedor);
    printf("tiempo_carga_camion %d\n", config->tiempo_carga_camion);
    printf("duracion_jornada_minutos %d\n", config->duracion_jornada_minutos);
    printf("cantidad_muelles %d\n", config->cantidad_muelles);
    printf("cantidad_zonas_almacenamiento %d\n", config->cantidad_zonas);
    printf("maximo_buques %d\n", config->maximo_buques);
    printf("maximo_camiones %d\n", config->maximo_camion);
    printf("maximo_contenedores_por_buque %d\n", config->maximo_contenedores_por_buque);
}

int generarEscenario(const tConfiguracion *config)
{
    if (config == NULL)
        return OPCION_NO_VALIDA;

    FILE *arch = fopen("puerto.txt", "wt");
    if (arch == NULL)
        return ARCHIVO_NO_ENCONTRADO;

    srand((unsigned int)time(NULL));

    fprintf(arch, "JORNADA:%d\n", config->duracion_jornada_minutos);
    fprintf(arch, "MUELLES:%d\n", config->cantidad_muelles);
    fprintf(arch, "ZONAS:%d\n", config->cantidad_zonas);
    fprintf(arch, "CAPACIDAD_PILA:%d\n\n", config->cap_max_pila);

    // Registrar muelles
    fprintf(arch, "[MUELLES]\n");
    for (int i = 1; i <= config->cantidad_muelles; i++)
    {
        fprintf(arch, "M%d\n", i);
    }

    // Registrar zonas
    fprintf(arch, "\n[ZONAS]\n");
    for (int i = 1; i <= config->cantidad_zonas; i++)
    {
        fprintf(arch, "Z%d;CAP=%d\n", i, config->cap_max_pila);
    }

    // Generar buques respetando maximo_buques y maximo_contenedores_por_buque
    int cantBuques = (config->maximo_buques > 0) ? (1 + rand() % config->maximo_buques) : 0;
    int maxCont = (config->maximo_contenedores_por_buque > 0) ? config->maximo_contenedores_por_buque : 1;
    int maxTiempoArribo = (config->duracion_jornada_minutos > 4) ? (config->duracion_jornada_minutos / 2) : 1;

    char listaCodContenedores[200][TAM_COD_CONTENEDOR];
    int totalContenedoresGenerados = 0;
    int seqCont = 101;

    fprintf(arch, "\n[BUQUES]\n");
    for (int b = 1; b <= cantBuques; b++)
    {
        int tArribo = (b == 1) ? 0 : (rand() % maxTiempoArribo);
        int cantContBuque = 1 + (rand() % maxCont);

        fprintf(arch, "B%03d;T=%d;C=", b, tArribo);
        for (int c = 0; c < cantContBuque; c++)
        {
            char codC[TAM_COD_CONTENEDOR];
            snprintf(codC, sizeof(codC), "C%d", seqCont++);
            if (totalContenedoresGenerados < 200)
            {
                strcpy(listaCodContenedores[totalContenedoresGenerados++], codC);
            }
            fprintf(arch, "%s%s", codC, (c < cantContBuque - 1) ? "," : "");
        }
        fprintf(arch, "\n");
    }

    // Generar camiones respetando maximo_camiones
    int maxCam = (config->maximo_camion > 0) ? config->maximo_camion : 0;
    int cantCamiones = (maxCam > 0 && totalContenedoresGenerados > 0) ? (1 + rand() % maxCam) : 0;
    if (cantCamiones > totalContenedoresGenerados)
        cantCamiones = totalContenedoresGenerados;

    fprintf(arch, "\n[CAMIONES]\n");
    for (int k = 1; k <= cantCamiones; k++)
    {
        int tArribo = 1 + (rand() % maxTiempoArribo);
        int idxCont = (k - 1) % totalContenedoresGenerados;
        fprintf(arch, "K%03d;T=%d;C=%s\n", k, tArribo, listaCodContenedores[idxCont]);
    }

    fclose(arch);
    return TODO_OK;
}

void inicializarPuerto(tPuerto *puerto, const tConfiguracion *configuracion)
{
    memset(puerto, 0, sizeof(tPuerto));
    puerto->tiempoAnterior = -1;
    puerto->tiempoActual = 0;
    puerto->puntuacionProvisoria = 0;
    puerto->cantMuelles = configuracion->cantidad_muelles;
    puerto->operacionesRealizadas = 0;
    puerto->contenedoresEntregados = 0;
    puerto->buquesDescargados = 0;
    puerto->reorganizacionesRealizadas = 0;

    crearLista(&puerto->listaMuelles);
    inicializarMuelles(&puerto->listaMuelles, configuracion->cantidad_muelles);

    crearLista(&puerto->listaZonas);
    crearZonas(&puerto->listaZonas, configuracion->cantidad_zonas, configuracion->cap_max_pila);

    crearLista(&puerto->historialOperaciones);
    crearCola(&puerto->colaBuques);
    crearCola(&puerto->colaCamiones);
}

void inicializarMuelles(tLista *listaMuelles, int cantidad)
{
    tMuelle muelleActual;

    for (int i = 1; i <= cantidad; i++)
    {
        memset(&muelleActual, 0, sizeof(tMuelle));
        snprintf(muelleActual.codigo, sizeof(muelleActual.codigo), "M%d", i);
        muelleActual.disponible = 1;

        insertarAlFinal(listaMuelles, &muelleActual, sizeof(tMuelle));
    }
}

void crearZonas(tLista *listaZonas, int cantidadZonas, int capacidadZonas)
{
    tZona nuevaZona;

    for (int i = 1; i <= cantidadZonas; i++)
    {
        memset(&nuevaZona, 0, sizeof(tZona));
        crearPila(&nuevaZona.pila);
        nuevaZona.capacidad = capacidadZonas;
        nuevaZona.cantContenedores = 0;
        snprintf(nuevaZona.codigo, sizeof(nuevaZona.codigo), "Z%d", i);

        insertarAlFinal(listaZonas, &nuevaZona, sizeof(tZona));
    }
}

int verificarZonas(const char *codzona, tLista *listaZonas)
{
    return (localizarZona(listaZonas, codzona) != NULL) ? 1 : 0;
}

tNodo* localizarZona(tLista *listaZonas, const char *codZona)
{
    if (listaZonas == NULL || *listaZonas == NULL || codZona == NULL)
        return NULL;

    tNodo *nodoActual = *listaZonas;

    while (nodoActual != NULL)
    {
        tZona *zonaAux = (tZona *)nodoActual->dato;

        if (strcmp(codZona, zonaAux->codigo) == 0)
            return nodoActual;

        nodoActual = nodoActual->sig;
    }

    return NULL;
}

int quedanEventosFuturos(FILE *archEscenario, int tiempoActual, int duracionJornada)
{
    if (archEscenario == NULL)
        return 0;

    char linea[200];
    int tiempoArribo;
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
                    fseek(archEscenario, pos, SEEK_SET);
                    return 1;
                }
            }
        }
    }

    fseek(archEscenario, pos, SEEK_SET);
    return 0;
}

int procesarArribosDelMinuto(FILE *archEscenario, tPuerto *puerto, int asignarMuelles)
{
    if (!archEscenario || !puerto)
        return ARCHIVO_NO_ENCONTRADO;

    char linea[200];
    int tiempoArribo;

    rewind(archEscenario);

    while (fgets(linea, sizeof(linea), archEscenario) != NULL)
    {
        if (linea[0] == '[' || linea[0] == '\n' || linea[0] == '\r')
            continue;

        // 1. LLEGADA DE CAMIÓN
        if (linea[0] == 'K')
        {
            tCamion nuevoCamion;
            memset(&nuevoCamion, 0, sizeof(tCamion));

            if (sscanf(linea, "%[^;];T=%d;C=%s", nuevoCamion.codigo, &tiempoArribo, nuevoCamion.contenedorBuscado.codigo) == 3)
            {
                if (tiempoArribo == puerto->tiempoActual)
                {
                    ponerEnCola(&puerto->colaCamiones, &nuevoCamion, sizeof(tCamion));
                    printf(" -> [ARRIBO T=%d] Camion %s arribo buscando %s.\n",
                           puerto->tiempoActual, nuevoCamion.codigo, nuevoCamion.contenedorBuscado.codigo);
                }
            }
        }
        // 2. LLEGADA DE BUQUE
        else if (linea[0] == 'B')
        {
            tBuque nuevoBuque;
            char listaContenedores[150];
            memset(&nuevoBuque, 0, sizeof(tBuque));

            if (sscanf(linea, "%[^;];T=%d;C=%s", nuevoBuque.codigo, &tiempoArribo, listaContenedores) == 3)
            {
                if (tiempoArribo == puerto->tiempoActual)
                {
                    crearCola(&nuevoBuque.sigContenedor);

                    char *token = strtok(listaContenedores, ",\r\n");
                    while (token != NULL)
                    {
                        tContenedor cont;
                        memset(&cont, 0, sizeof(tContenedor));
                        snprintf(cont.codigo, sizeof(cont.codigo), "%s", token);

                        ponerEnCola(&nuevoBuque.sigContenedor, &cont, sizeof(tContenedor));
                        token = strtok(NULL, ",\r\n");
                    }

                    tMuelle *muelleLibre = asignarMuelles ? buscarMuelleLibre(&puerto->listaMuelles) : NULL;

                    if (muelleLibre != NULL)
                    {
                        muelleLibre->disponible = 0;
                        muelleLibre->buqueAtracado = nuevoBuque;

                        printf(" -> [ATRACO T=%d] Buque %s atraco directamente en Muelle %s.\n",
                               puerto->tiempoActual, nuevoBuque.codigo, muelleLibre->codigo);
                    }
                    else
                    {
                        ponerEnCola(&puerto->colaBuques, &nuevoBuque, sizeof(tBuque));
                        printf(" -> [ARRIBO T=%d] Buque %s ingreso a la cola de espera.\n",
                               puerto->tiempoActual, nuevoBuque.codigo);
                    }
                }
            }
        }
    }

    return TODO_OK;
}

void finalizarJornada(tPuerto *puerto, tArbol *arbolEstadisticas, const char *nombreOperador)
{
    printf("\n=========================================\n");
    printf("         FIN DE LA SIMULACION            \n");
    printf("=========================================\n");

    // 1. Contar camiones sin atender en la cola (permitiendo puntaje negativo sin forzar a 0)
    int camionesSinAtender = 0;
    tNodo *nodoCam = puerto->colaCamiones.pri;
    while (nodoCam != NULL)
    {
        camionesSinAtender++;
        nodoCam = nodoCam->sig;
    }

    int penalizacion = camionesSinAtender * 2;
    puerto->puntuacionProvisoria -= penalizacion;

    // 2. Resumen final completo con todas las metricas requeridas
    printf("Operador: %s\n", nombreOperador);
    printf("Tiempo utilizado: %d min\n", puerto->tiempoActual);
    printf("Contenedores entregados: %d\n", puerto->contenedoresEntregados);
    printf("Buques descargados: %d\n", puerto->buquesDescargados);
    printf("Camiones pendientes en cola: %d (-%d pts)\n", camionesSinAtender, penalizacion);
    printf("Movimientos de reorganizacion: %d\n", puerto->reorganizacionesRealizadas);
    printf("Operaciones validas totales: %d\n", puerto->operacionesRealizadas);
    printf("PUNTUACION FINAL DE LA JORNADA: %d pts\n", puerto->puntuacionProvisoria);

    // 3. Persistencia correcta en el ABB (operadores.dat) escribiendo *pa->dato (no &(pa->dato))
    actualizarEstadisticasOperador(arbolEstadisticas, nombreOperador, puerto->puntuacionProvisoria);

    FILE *archBin = fopen("operadores.dat", "wb");
    if (archBin != NULL)
    {
        guardarArbolEnArchivoRec(*arbolEstadisticas, archBin);
        fclose(archBin);
    }

    // 4. Archivo de jornadas realizadas (jornadas.txt)
    FILE *archJornadas = fopen("jornadas.txt", "at");
    if (archJornadas != NULL)
    {
        fprintf(archJornadas,
                "Operador: %-12s | Tiempo: %3d min | Entregados: %2d | BuquesDesc: %2d | CamPend: %2d | Reorg: %2d | Puntaje: %d pts\n",
                nombreOperador,
                puerto->tiempoActual,
                puerto->contenedoresEntregados,
                puerto->buquesDescargados,
                camionesSinAtender,
                puerto->reorganizacionesRealizadas,
                puerto->puntuacionProvisoria);
        fclose(archJornadas);
    }

    // 5. Guardar historial de operaciones de la jornada (historial.txt)
    FILE *archHist = fopen("historial.txt", "wt");
    if (archHist != NULL)
    {
        fprintf(archHist, "=== HISTORIAL DE OPERACIONES (%s) ===\n", nombreOperador);
        tNodo *nodoH = puerto->historialOperaciones;
        while (nodoH != NULL)
        {
            tRegistroOperacion *reg = (tRegistroOperacion *)nodoH->dato;
            fprintf(archHist, "[T=%d -> T=%d] %s | Contenedor: %s | Origen: %s -> Destino: %s\n",
                    reg->minutoInicio, reg->minutoFin, reg->codigoOp,
                    reg->codContenedor, reg->origen, reg->destino);
            nodoH = nodoH->sig;
        }
        fclose(archHist);
    }

    // 5b. Mostrar historial en pantalla
    printf("\n========== HISTORIAL DE OPERACIONES ==========\n");
    tNodo *nodoVer = puerto->historialOperaciones;
    if (nodoVer == NULL)
    {
        printf("  (Sin operaciones registradas)\n");
    }
    else
    {
        while (nodoVer != NULL)
        {
            tRegistroOperacion *reg = (tRegistroOperacion *)nodoVer->dato;
            printf("  [T=%2d -> T=%2d] %-3s | Contenedor: %-8s | Origen: %-8s -> Destino: %s\n",
                   reg->minutoInicio, reg->minutoFin, reg->codigoOp,
                   reg->codContenedor, reg->origen, reg->destino);
            nodoVer = nodoVer->sig;
        }
    }
    printf("=============================================\n");

    printf("\n[SISTEMA] Estadisticas, jornadas e historial guardados correctamente.\n");
    printf("\nPresione Enter para volver al menu principal...");
    getchar();

    // 6. Liberacion segura de memoria dinamica
    liberarMemoriaPuerto(puerto);
}

void guardarArbolEnArchivoRec(tArbol pa, FILE *arch)
{
    if (pa == NULL || arch == NULL)
        return;

    guardarArbolEnArchivoRec(pa->izq, arch);
    fwrite(pa->dato, sizeof(tOperador), 1, arch);
    guardarArbolEnArchivoRec(pa->der, arch);
}

// Funciones auxiliares
void stringMayuscula(char *str)
{
    while (*str != '\0')
    {
        *str = (char)toupper((unsigned char)*str);
        str++;
    }
}

int cmpCodZona(const void *c1, const void *c2)
{
    return strcmp((const char *)c1, (const char *)c2);
}

int cmpOperadorNombre(const void *e1, const void *e2)
{
    const tOperador *op1 = (const tOperador *)e1;
    const tOperador *op2 = (const tOperador *)e2;
    return strcmp(op1->nombre, op2->nombre);
}
