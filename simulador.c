#include "simulador.h"
#include "puerto.h"

//Pantallas del juego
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

        // LIMPIEZA CLAVE DEL BUFFER: Limpia todo caracter sobrante incluido el '\n'
        while ((caracter = getchar()) != '\n' && caracter != EOF);

        if(*estadoDeJuego < SALIR || *estadoDeJuego > ESTADISTICAS)
            printf("Opcion no valida");
    }
    while(*estadoDeJuego < SALIR || *estadoDeJuego > ESTADISTICAS);
}

int ingresarNombreOperador(char *nombreDestino)
{
    char operador[100]; // Buffer local para almacenar la entrada cruda del usuario por teclado
    int esValido = OPCION_NO_VALIDA; // Flag de control del ciclo de validaci�n
    char *pSalto;


    while (esValido == OPCION_NO_VALIDA) // Bucle de lectura: permanece solicitando el dato hasta que se cumplan las precondiciones
    {
        printf("\nIngrese su nombre (maximo %d caracteres): ", TAM_MAX_NOMBRE_OPERADOR - 1);

        // Se utiliza fgets para evitar desbordamientos de buffer por consola
        if (fgets(operador, sizeof(operador), stdin) != NULL)
        {
            // Se busca el salto de l�nea '\n' que genera la tecla Enter
            pSalto = strchr(operador, '\n');
            if (pSalto)
                *pSalto = '\0'; // Se reemplaza por terminador nulo para limpiar la cadena

            // Validaci�n 1: Verificar si el operador ingres� un string vac�o (s�lo presion� Enter)
            if (strlen(operador) == 0)
                printf("[ERROR] No se ingreso nombre.\n");

            // Validaci�n 2: Verificar si la longitud supera el l�mite permitido por la estructura tOperador
            else if (strlen(operador) >= TAM_MAX_NOMBRE_OPERADOR)
                printf("[ERROR] El nombre excede el limite de %d caracteres.\n", TAM_MAX_NOMBRE_OPERADOR - 1);

            // Entrada v�lida: Se copia al par�metro de salida y se habilita el fin del ciclo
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

<<<<<<< Updated upstream
=======
void jornadaOperativa(tPuerto *puerto, tConfiguracion *configuracion, char *nombreOp, tArbol *arbolEstadisticas)
{
    char lineaComando[100];
    char comando[10];
    int  jornadaActiva = JORNADA_ACTIVA;
    int  duracion      = configuracion->duracion_jornada_minutos;

    FILE *archEscenario = fopen("puerto.txt", "rt");

    while (jornadaActiva && puerto->tiempoActual < duracion)
    {
        system("cls");
        printf("=== MINUTO ACTUAL T = %d min ===\n", puerto->tiempoActual);

        /* 1. Procesar arribos del minuto T actual */
        if (archEscenario != NULL)
            procesarArribosDelMinuto(archEscenario, puerto);

        /* 2. FINALIZACION NORMAL (pag. 2 y 6) */
        if (puedeFinalizarNormalmente(puerto, archEscenario, duracion))
        {
            printf("\n=== FINALIZACION NORMAL (T = %d) ===\n", puerto->tiempoActual);
            printf("No quedan eventos futuros, ni buques con carga pendiente, ni camiones esperando.\n");
            jornadaActiva = FIN_DE_JORNADA;
            break;
        }

        /* 3. BLOQUEO OPERATIVO (pag. 6) */
        if (hayBloqueoOperativo(puerto, archEscenario, duracion, configuracion))
        {
            printf("\n=== BLOQUEO OPERATIVO (T = %d) ===\n", puerto->tiempoActual);
            printf("No hay operaciones validas y no quedan eventos futuros.\n");
            jornadaActiva = FIN_DE_JORNADA;
            break;
        }

        /* 4. AUTO-AVANCE (pag. 3): sin operacion valida pero con eventos futuros */
        if (!hayOperacionValida(puerto, configuracion))
        {
            int proximoT = obtenerProximoEvento(puerto, archEscenario, duracion);
            if (proximoT > puerto->tiempoActual)
            {
                printf("\n -> [AUTO-AVANCE] Sin operaciones validas. T=%d -> T=%d\n",
                       puerto->tiempoActual, proximoT);
                puerto->tiempoActual = proximoT;
                continue;
            }
        }

        /* 5. Prompt al operador */
        printf("\n<%s> OPERADOR> ", nombreOp);

        if (fgets(lineaComando, sizeof(lineaComando), stdin) != NULL &&
            sscanf(lineaComando, "%s", comando) == 1)
        {
            stringMayuscula(comando);

            if (strcmp(comando, "VER") == 0)
            {
                mostrarEstadoPuerto(puerto);
                printf("\nPresione Enter para continuar...");
                fflush(stdin);
                getchar();
            }
            else if (strcmp(comando, "DES") == 0)
            {
                char codMuelle[TAM_COD_MUELLE];
                char codZona[TAM_COD_ZONA];

                if (sscanf(lineaComando, "%*s %s %s", codMuelle, codZona) == 2)
                {
                    stringMayuscula(codMuelle);
                    stringMayuscula(codZona);
                    descargar(puerto, configuracion, codMuelle, codZona);
                }
                else
                    printf("\n[ERROR] Sintaxis incorrecta. Uso: DES <muelle> <zona> (Ej: DES M1 Z1)\n");

                printf("\nPresione Enter para continuar...");
                fflush(stdin);
                getchar();
            }
            else if (strcmp(comando, "REU") == 0)
            {
                char codZonaOrig[TAM_COD_ZONA];
                char codZonaDest[TAM_COD_ZONA];

                if (sscanf(lineaComando, "%*s %s %s", codZonaOrig, codZonaDest) == 2)
                {
                    stringMayuscula(codZonaOrig);
                    stringMayuscula(codZonaDest);
                    if (reubicar(&puerto->listaZonas, codZonaOrig, codZonaDest) == TODO_OK)
                    {
                        puerto->tiempoActual += configuracion->tiempo_reubicacion_contenedor;
                        printf("\n -> [REUBICACION OK] Contenedor movido de %s a %s (+%d min -> T=%d min).\n",
                               codZonaOrig, codZonaDest,
                               configuracion->tiempo_reubicacion_contenedor,
                               puerto->tiempoActual);
                    }
                }
                else
                    printf("\n[ERROR] Sintaxis incorrecta. Uso: REU <zonaOrigen> <zonaDestino> (Ej: REU Z1 Z2)\n");

                printf("\nPresione Enter para continuar...");
                fflush(stdin);
                getchar();
            }
            else if (strcmp(comando, "ENT") == 0)
            {
                if (entregarContenedor(puerto) == TODO_OK)
                {
                    puerto->tiempoActual += configuracion->tiempo_carga_camion;
                    puerto->puntuacionProvisoria += 10;
                    printf("\n -> [ENTREGA OK] Contenedor entregado al camion (+10 pts | T=%d min).\n",
                           puerto->tiempoActual);
                }
                else
                    printf("\n[ERROR] No se pudo entregar el contenedor.\n");

                printf("\nPresione Enter para continuar...");
                fflush(stdin);
                getchar();
            }
            else if (strcmp(comando, "ESP") == 0)
            {
                puerto->tiempoActual++;
            }
            else if (strcmp(comando, "SALIR") == 0)
            {
                jornadaActiva = FIN_DE_JORNADA;
            }
            else
            {
                printf("\n[ERROR] Comando no reconocido. Intente VER, DES, REU, ENT, ESP o SALIR.\n");
                printf("\nPresione Enter para continuar...");
                fflush(stdin);
                getchar();
            }
        }
    }

    if (archEscenario != NULL)
        fclose(archEscenario);

    if (puerto->tiempoActual >= duracion && jornadaActiva != FIN_DE_JORNADA)
        printf("\n=== TIEMPO LIMITE ALCANZADO: FIN DE LA JORNADA (T = %d min) ===\n", puerto->tiempoActual);

    finalizarJornada(puerto, arbolEstadisticas, nombreOp);
}

void mostrarPantallaEstadisticas(void)
{
    system("cls");
    printf("=================== RANKING DE OPERADORES ===================\n\n");

    FILE *arch = fopen("operadores.bin", "rb");
    if (arch == NULL)
    {
        printf("  [INFO] No hay estadisticas registradas todavia.\n");
    }
    else
    {
        tArbol arbolOps;
        crearArbol(&arbolOps);
        indexarOperadores(&arbolOps, arch);
        fclose(arch);

        mostrarRankingDesdeArbol(arbolOps);
        liberarArbol(&arbolOps);
    }

    printf("\n=============================================================\n");
    printf("\nPresione Enter para volver al menu principal...");
    fflush(stdin);
    getchar();
}

void actualizarEstadisticasOperador(tArbol *pa, const char *nombreOp, int puntaje, int operaciones)
{
    if (pa == NULL || nombreOp == NULL)
        return;

    tOperador clave;
    memset(&clave, 0, sizeof(tOperador));
    strncpy(clave.nombre, nombreOp, sizeof(clave.nombre) - 1);

    tNodoA **nodo = buscarClave(pa, &clave, cmpOperadorNombre);

    if (nodo != NULL && *nodo != NULL)
    {
        tOperador *op = (tOperador *)((*nodo)->dato);
        op->puntuacionTotal  += puntaje;
        op->operacionesTotales += operaciones;
    }
    else
    {
        tOperador nuevo;
        memset(&nuevo, 0, sizeof(tOperador));
        strncpy(nuevo.nombre, nombreOp, sizeof(nuevo.nombre) - 1);
        nuevo.puntuacionTotal   = puntaje;
        nuevo.operacionesTotales = operaciones;
        insertarEnArbol(pa, &nuevo, sizeof(tOperador), cmpOperadorNombre);
    }
}
>>>>>>> Stashed changes

//Funciones configuracion
int obtenerValorConfiguracion(char *cadena, FILE *archivo)
{
    int valor;

    fseek(archivo, strlen(cadena), SEEK_CUR);   //Avanzo en la cantidad de caracteres de la cadena
    fscanf(archivo, "%d", &valor);              //Guardo el int
    fseek(archivo, 1, SEEK_CUR);                //Avanzo para saltarme el \n

    return valor;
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
        // Ignorar l�neas vac�as o comentarios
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
            else if (strcmp(clave, "cantidad_zonas") == 0)
                configuracion->cantidad_zonas = valor;
            else if (strcmp(clave, "maximo_buques") == 0)
                configuracion->maximo_buques = valor;
            else if (strcmp(clave, "maximo_camion") == 0)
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
    printf("cantidad_zonas %d\n", config->cantidad_zonas);
    printf("maximo_buques %d\n", config->maximo_buques);
    printf("maximo_camion %d\n", config->maximo_camion);
    printf("maximo_contenedores_por_buque %d\n", config->maximo_contenedores_por_buque);
}

void inicializarPuerto(tPuerto *puerto, tConfiguracion *configuracion)
{
    puerto->tiempoActual = 0;
    puerto->puntuacionProvisoria = 0;
//    puerto->cantMuelles = configuracion->cantidad_muelles;
    crearLista(&puerto->listaMuelles);
    inicializarMuelles(&puerto->listaMuelles, configuracion->cantidad_muelles);
    crearLista(&puerto->listaZonas);
    crearCola(&puerto->colaBuques);
    crearCola(&puerto->colaCamiones);
    crearZonas(&puerto->listaZonas, configuracion->cantidad_zonas, configuracion->cap_max_pila);
    // (Ac� deber�a inicializar los muelles seg�n configuracion)
}

void inicializarMuelles(tLista *listaMuelles, int cantidad)
{
    int i;
    tMuelle muelleActual;
    char buffer[4];

    for (i = 1; i <= cantidad; i++)
    {
        strcpy(muelleActual.codigo, "M");
        itoa(i, buffer, 10);
        strcat(muelleActual.codigo, buffer);

        muelleActual.disponible = MUELLE_DISPONIBLE;

        insertarAlFinal(listaMuelles, &muelleActual, sizeof(tMuelle));
    }
}

void crearZonas(tLista *listaZonas, int cantidadZonas, int capacidadZonas)
{
    for (int i = 1; i <= cantidadZonas; i++)
    {
        tZona nuevaZona;
        memset(&nuevaZona, 0, sizeof(tZona));

        crearPila(&nuevaZona.pila);
        nuevaZona.capacidad = capacidadZonas;
        snprintf(nuevaZona.codigo, sizeof(nuevaZona.codigo), "Z%d", i);

        // Copia los bytes de nuevaZona dentro de la memoria del nodo de la lista
        insertarAlFinal(listaZonas, &nuevaZona, sizeof(tZona));
    }
}

//Juego

tNodo* localizarZona(tLista *listaZonas, const char *codZona)
{
    if (listaZonas == NULL || *listaZonas == NULL || codZona == NULL)
    {
        return NULL;
    }

    tNodo *nodoActual = *listaZonas;

    while (nodoActual != NULL)
    {
        tZona *zonaAux = (tZona *)nodoActual->dato;

        if (strcmp(codZona, zonaAux->codigo) == 0)
        {
            return nodoActual; // Retorna el nodo de la zona encontrada
        }

        nodoActual = nodoActual->sig; // Avanza al siguiente nodo
    }

    return NULL; // Recorri� toda la lista y la zona no existe
}


int verificarZonas(const char *codzona, tLista *listaZonas)
{
    // Si localizarZona encuentra la zona (devuelve un puntero != NULL), la zona existe (devuelve 1)
    // Si devuelve NULL, la zona no existe (devuelve 0)
    if (localizarZona(listaZonas, codzona) != NULL)
    {
        return 1; // Zona existente / v�lida
    }

    return 0; // Zona inexistente
}

void ejecutarJornada(tPuerto *puerto, const tConfiguracion *config, FILE *archEscenario)
{
    char lineaComando[100];
    char comando[10];
    int continuarJornada = 1;

    while (continuarJornada && puerto->tiempoActual < config->duracion_jornada_minutos)
    {
        //system("cls"); // Limpia la pantalla al iniciar cada turno de la consola

        printf("=== MINUTO ACTUAL T = %d min ===\n", puerto->tiempoActual);

        // 1. Procesar los arribos del minuto T actual desde puerto.txt
        if (archEscenario != NULL)
        {
            procesarArribosDelMinuto(archEscenario, puerto);
        }

        printf("\nOPERADOR> ");

        if (fgets(lineaComando, sizeof(lineaComando), stdin) != NULL)
        {
            if (sscanf(lineaComando, "%s", comando) == 1)
            {
                stringMayuscula(comando);

                // ==========================================
                // COMANDO VER
                // ==========================================
                if (strcmp(comando, "VER") == 0)
                {
                    system("cls");
                    mostrarEstadoPuerto(puerto);
                    printf("\nPresione Enter para continuar...");
                    fflush(stdin);
                    getchar(); // PAUSA CLAVE para leer el estado antes de limpiar
                }
                // ==========================================
                // COMANDO DES (DES <muelle> <zona>)
                // ==========================================
                else if (strcmp(comando, "DES") == 0)
                {
                    system("cls");
                    char codMuelle[TAM_COD_MUELLE];
                    char codZona[TAM_COD_ZONA];

                    if (sscanf(lineaComando, "%*s %s %s", codMuelle, codZona) == 2)
                    {
                        stringMayuscula(codMuelle);
                        stringMayuscula(codZona);
                        descargar(puerto, config, codMuelle, codZona);
                    }
                    else
                    {
                        printf("\n[ERROR] Sintaxis incorrecta. Uso: DES <muelle> <zona> (Ej: DES M1 Z1)\n");
                    }

                    printf("\nPresione Enter para continuar...");
                    fflush(stdin);
                    getchar();
                }
                // ==========================================
                // COMANDO ESP (Avanzar 1 minuto voluntariamente)
                // ==========================================
                else if (strcmp(comando, "ESP") == 0)
                {
                    system("cls");
                    puerto->tiempoActual++;
                    printf(" -> [TIEMPO AVANZADO] Reloj actual T = %d min.\n", puerto->tiempoActual);
                }
                // ==========================================
                // COMANDO SALIR
                // ==========================================
                else if (strcmp(comando, "SALIR") == 0)
                {
                    continuarJornada = 0;
                    printf("\nJornada operativa finalizada por el operador.\n");
                    printf("\nPresione Enter para salir al menu...");
                    fflush(stdin);
                    getchar();
                }
                else
                {
                    printf("\n[ERROR] Comando no reconocido. Intente VER, DES, ESP o SALIR.\n");
                    printf("\nPresione Enter para continuar...");
                    fflush(stdin);
                    getchar();
                }
            }
        }
    }

    if (puerto->tiempoActual >= config->duracion_jornada_minutos)
    {
        printf("\n=== TIEMPO LIMITE ALCANZADO: FIN DE LA JORNADA (T = %d min) ===\n", puerto->tiempoActual);
        printf("\nPresione Enter para volver al menu principal...");
        fflush(stdin);
        getchar();
    }
}


int procesarArribosDelMinuto(FILE *archEscenario, tPuerto *puerto)
{
    if (archEscenario == NULL || puerto == NULL)
        return ARCHIVO_NO_ENCONTRADO;

    /* Si ya procesamos los arribos de este mismo minuto, no repetir */
    if (puerto->tiempoActual <= puerto->tiempoUltimoArriboProcesado)
        return TODO_OK;

    char linea[200];
    int tiempoArribo;

<<<<<<< Updated upstream
    // Reposicionamos al inicio del archivo para escanear los arribos del minuto T actual
=======
>>>>>>> Stashed changes
    rewind(archEscenario);

    while (fgets(linea, sizeof(linea), archEscenario) != NULL)
    {
        if (linea[0] == '[' || linea[0] == '\n' || linea[0] == '\r')
            continue;

<<<<<<< Updated upstream
        // 1. CAMIONES (L�neas que empiezan con 'K')
=======
        /* CAMION */
>>>>>>> Stashed changes
        if (linea[0] == 'K')
        {
            tCamion nuevoCamion;
            memset(&nuevoCamion, 0, sizeof(tCamion));

            if (sscanf(linea, "%[^;];T=%d;C=%s",
                       nuevoCamion.codigo, &tiempoArribo,
                       nuevoCamion.contenedorBuscado.codigo) == 3)
            {
                /* Procesar solo arribos NUEVOS (entre el ultimo procesado y el actual) */
                if (tiempoArribo > puerto->tiempoUltimoArriboProcesado &&
                    tiempoArribo <= puerto->tiempoActual)
                {
                    ponerEnCola(&puerto->colaCamiones, &nuevoCamion, sizeof(tCamion));
                    printf(" -> [ARRIBO T=%d] Camion %s arribo buscando %s.\n",
                           tiempoArribo, nuevoCamion.codigo,
                           nuevoCamion.contenedorBuscado.codigo);
                }
            }
        }
<<<<<<< Updated upstream
        // 2. BUQUES (L�neas que empiezan con 'B')
=======
        /* BUQUE */
>>>>>>> Stashed changes
        else if (linea[0] == 'B')
        {
            tBuque nuevoBuque;
            char listaContenedores[100];
            memset(&nuevoBuque, 0, sizeof(tBuque));

            if (sscanf(linea, "%[^;];T=%d;C=%s",
                       nuevoBuque.codigo, &tiempoArribo, listaContenedores) == 3)
            {
                if (tiempoArribo > puerto->tiempoUltimoArriboProcesado &&
                    tiempoArribo <= puerto->tiempoActual)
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

<<<<<<< Updated upstream
                    // Buscamos un muelle disponible para atracarlo
                    int idxMuelle = -1;
=======
                    int idxMuelleLibre = -1;
>>>>>>> Stashed changes
                    for (int i = 0; i < puerto->cantMuelles; i++)
                    {
                        if (puerto->muelles[i].disponible == 1)
                        {
                            idxMuelle = i;
                            break;
                        }
                    }

                    if (idxMuelle != -1)
                    {
<<<<<<< Updated upstream
                        puerto->muelles[idxMuelle].disponible = 0; // Ocupado
                        puerto->muelles[idxMuelle].buqueAtracado = nuevoBuque;

                        printf(" -> [ATRACO T=%d] Buque %s atraco directamente en Muelle %s.\n",
                               puerto->tiempoActual, nuevoBuque.codigo, puerto->muelles[idxMuelle].codigo);
=======
                        puerto->muelles[idxMuelleLibre].disponible = 0;
                        puerto->muelles[idxMuelleLibre].buqueAtracado = nuevoBuque;
                        printf(" -> [ATRACO T=%d] Buque %s atraco directamente en Muelle %s.\n",
                               tiempoArribo, nuevoBuque.codigo,
                               puerto->muelles[idxMuelleLibre].codigo);
>>>>>>> Stashed changes
                    }
                    else
                    {
                        ponerEnCola(&puerto->colaBuques, &nuevoBuque, sizeof(tBuque));
<<<<<<< Updated upstream
                        printf(" -> [ARRIBO T=%d] Buque %s encolado (Muelles ocupados).\n",
                               puerto->tiempoActual, nuevoBuque.codigo);
=======
                        printf(" -> [ARRIBO T=%d] Buque %s ingreso a la cola de espera (Muelles ocupados).\n",
                               tiempoArribo, nuevoBuque.codigo);
>>>>>>> Stashed changes
                    }
                }
            }
        }
    }

    /* Marcar este minuto como procesado */
    puerto->tiempoUltimoArriboProcesado = puerto->tiempoActual;
    return TODO_OK;
}

<<<<<<< Updated upstream
=======
//Registrar una operación válida incrementando el contador
void registrarOperacionOperador(tPuerto *puerto)
{
    puerto->operacionesRealizadas++;
}

void finalizarJornada(tPuerto *puerto, tArbol *arbolEstadisticas, const char *nombreOperador)
{
    printf("\n=========================================\n");
    printf("         FIN DE LA SIMULACION            \n");
    printf("=========================================\n");

    int camionesSinAtender = 0;
    tNodo *nodoCam = puerto->colaCamiones.pri;
    while (nodoCam != NULL)
    {
        camionesSinAtender++;
        nodoCam = nodoCam->sig;
    }

    int penalizacion = camionesSinAtender * 2;
    int puntajeAntes = puerto->puntuacionProvisoria;
    puerto->puntuacionProvisoria -= penalizacion;
    if (puerto->puntuacionProvisoria < 0)
        puerto->puntuacionProvisoria = 0;

    printf("Operador: %s\n", nombreOperador);
    printf("Operaciones validas realizadas: %d\n", puerto->operacionesRealizadas);
    printf("Puntaje antes de penalizacion: %d pts\n", puntajeAntes);
    printf("Camiones sin atender en cola: %d (-%d pts)\n", camionesSinAtender, penalizacion);
    printf("PUNTAJE FINAL DE LA JORNADA: %d pts\n", puerto->puntuacionProvisoria);

    /* Actualizar ABB en RAM */
    actualizarEstadisticasOperador(arbolEstadisticas, nombreOperador,
                                   puerto->puntuacionProvisoria,
                                   puerto->operacionesRealizadas);

    /* Persistir ABB en operadores.bin (in-order => ordenado por nombre) */
    FILE *archBin = fopen("operadores.bin", "wb");
    if (archBin != NULL)
    {
        guardarArbolEnArchivoRec(*arbolEstadisticas, archBin);
        fclose(archBin);
        printf("\n[SISTEMA] Ranking guardado en 'operadores.bin'.\n");
    }
    else
    {
        printf("\n[ERROR] No se pudo abrir 'operadores.bin' para guardar.\n");
    }

    printf("\nPresione Enter para volver al menu principal...");
    fflush(stdin);
    getchar();

    vaciarLista(&puerto->listaZonas);
    vaciarCola(&puerto->colaBuques);
    vaciarCola(&puerto->colaCamiones);
}

void guardarArbolEnArchivoRec(tArbol pa, FILE *arch)
{
    if (pa == NULL || arch == NULL)
        return;
    guardarArbolEnArchivoRec(pa->izq, arch);
    fwrite(pa->dato, sizeof(tOperador), 1, arch);   // <-- antes era &(pa->dato) (BUG)
    guardarArbolEnArchivoRec(pa->der, arch);
}

>>>>>>> Stashed changes
//Funciones auxiliares
void stringMayuscula(char *str)
{
    while(*str != '\0')
    {
        *str = toupper(*str);
        str++;
    }
}

int cmpCodZona(const void* c1, const void* c2)
{
    const char *cod1, *cod2;
    cod1= (const char *) c1;
    cod2= (const char *) c2;
    return strcmp(cod1,cod2);
}
<<<<<<< Updated upstream
=======

// Función de comparación para ordenar los operadores por nombre en el ABB
int cmpOperadorNombre(const void *e1, const void *e2)
{
    const tOperador *op1 = (const tOperador *)e1;
    const tOperador *op2 = (const tOperador *)e2;
    return strcmp(op1->nombre, op2->nombre);
}

// Función de acción para imprimir cada operador en el recorrido In-Order
void mostrarOperador(const void *dato)
{
    const tOperador *op = (const tOperador *)dato;
    printf("  %-10s | Puntaje: %-6d | Operaciones: %d\n",
           op->nombre, op->puntuacionTotal, op->operacionesTotales);
}


//Funciones de archivo

/* ---- Cargar archivo ordenado por nombre en ABB balanceado ---- */
void cargarOperadoresEnBalanceado(tArbol *pa, FILE *arch, int ini, int fin)
{
    if (ini > fin)
        return;

    int med = (ini + fin) / 2;
    tOperador op;

    fseek(arch, med * (long)sizeof(tOperador), SEEK_SET);
    if (fread(&op, sizeof(tOperador), 1, arch) != 1)
        return;

    insertarEnArbol(pa, &op, sizeof(tOperador), cmpOperadorNombre);
    cargarOperadoresEnBalanceado(pa, arch, ini, med - 1);
    cargarOperadoresEnBalanceado(pa, arch, med + 1, fin);
}

int indexarOperadores(tArbol *pa, FILE *arch)
{
    fseek(arch, 0, SEEK_END);
    long bytes = ftell(arch);
    int cant = (int)(bytes / (long)sizeof(tOperador));
    if (cant == 0)
        return 0;
    cargarOperadoresEnBalanceado(pa, arch, 0, cant - 1);
    return cant;
}

/* ---- Comparador de ranking: puntaje DESC, operaciones DESC, nombre ASC ---- */
int cmpRanking(const void *e1, const void *e2)
{
    const tOperador *a = (const tOperador *)e1;
    const tOperador *b = (const tOperador *)e2;

    if (a->puntuacionTotal != b->puntuacionTotal)
        return b->puntuacionTotal - a->puntuacionTotal;
    if (a->operacionesTotales != b->operacionesTotales)
        return b->operacionesTotales - a->operacionesTotales;
    return strcmp(a->nombre, b->nombre);
}

/* ---- Copia in-order del ABB a un arreglo ---- */
static void copiarInOrder(tArbol pa, tOperador *arr, int *idx)
{
    if (pa == NULL)
        return;
    copiarInOrder(pa->izq, arr, idx);
    arr[*idx] = *(tOperador *)pa->dato;
    (*idx)++;
    copiarInOrder(pa->der, arr, idx);
}

int contarNodos(tArbol arbol)
{
    if (arbol == NULL) return 0;
    return 1 + contarNodos(arbol->izq) + contarNodos(arbol->der);
}

/* ---- Mostrar ranking (copia + qsort, sin tocar el ABB) ---- */
void mostrarRankingDesdeArbol(tArbol arbol)
{
    if (arbol == NULL)
    {
        printf("  [INFO] No hay operadores registrados todavia.\n");
        return;
    }

    int cant = contarNodos(arbol);
    tOperador *arr = (tOperador *)malloc(sizeof(tOperador) * cant);
    if (arr == NULL)
        return;

    int idx = 0;
    copiarInOrder(arbol, arr, &idx);
    qsort(arr, cant, sizeof(tOperador), cmpRanking);

    printf("  %-4s | %-10s | %-9s | %s\n", "Pos", "Operador", "Puntaje", "Operaciones");
    printf("  -------------------------------------------\n");
    for (int i = 0; i < cant; i++)
        printf("  %-4d | %-10s | %-9d | %d\n",
               i + 1, arr[i].nombre,
               arr[i].puntuacionTotal, arr[i].operacionesTotales);

    free(arr);
}

void liberarArbol(tArbol *pa)
{
    if (*pa == NULL) return;
    liberarArbol(&(*pa)->izq);
    liberarArbol(&(*pa)->der);
    free((*pa)->dato);
    free(*pa);
    *pa = NULL;
}
>>>>>>> Stashed changes
