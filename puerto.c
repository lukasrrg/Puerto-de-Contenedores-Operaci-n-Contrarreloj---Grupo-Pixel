#include "puerto.h"
#include "simulador.h"

///COMANDOS


//int comandosDisponibles(const tPuerto *puerto, tLista *listaComandos)
//{
//    criterios para saber si un comando esta disponible:
//        SALIR, VER y ESP: SIEMPRE
//        REU --> si existe al menos una zona de almacenamiento con al menos 1 espacio libre
//        DES --> si existe buque en algun muelle y espacio en la zona de almacenamiento
//        ENT --> si el contenedor que pide el primer camion de la cola esta en el tope de alguna zona de almacenamiento
//}

//VER
void mostrarEstadoPuerto(const tPuerto *puerto)
{
    tNodo *nodoZonaActual;
    tZona *zona;
    tNodo *nodoCamion;
    tCamion *camion;
    tNodo *nodoCont;
    tContenedor *cont;

    printf("\n=================== ESTADO DEL PUERTO ===================\n");
    printf(" Tiempo Actual (T): %d min\n", puerto->tiempoActual);
    printf(" Puntuacion Provisoria: %d pts\n", puerto->puntuacionProvisoria);
    printf("---------------------------------------------------------\n");

    /* 1. Mostrar Muelles */
    printf(" MUELLES\n");
<<<<<<< Updated upstream
    //Mostrar lista de muelles
    mostrarLista(&puerto->listaMuelles, mostrarMuelle);
    printf("  Buques esperando en cola: %s\n", colaVacia(&puerto->colaBuques) ? "Ninguno" : "Si");
=======
    for (int i = 0; i < puerto->cantMuelles; i++)
    {
        printf("  - Muelle %s: ", puerto->muelles[i].codigo);
        if (puerto->muelles[i].disponible == 1)
        {
            printf("Disponible\n");
        }
        else
        {
            printf("Ocupado por Buque %s\n", puerto->muelles[i].buqueAtracado.codigo);

            /* Contenedores pendientes del buque atracado (solo lectura) */
            nodoCont = puerto->muelles[i].buqueAtracado.sigContenedor.pri;
            if (nodoCont == NULL)
            {
                printf("      Proximo contenedor: [Sin carga pendiente]\n");
            }
            else
            {
                int primero = 1;

                printf("      Contenedor pendiente: ");
                while (nodoCont != NULL)
                {
                    cont = (tContenedor *)nodoCont->dato;
                    if (primero)
                    {
                        printf("[%s] <- proximo a descargar", cont->codigo);
                        primero = 0;
                    }
                    else
                    {
                        printf(", %s", cont->codigo);
                    }
                    nodoCont = nodoCont->sig;
                }
                printf("\n");
            }
        }
    }
    printf("  Buques esperando en cola: %s\n",
           colaVacia(&puerto->colaBuques) ? "Ninguno" : "Si");
>>>>>>> Stashed changes

    /* 2. Mostrar Zonas de Almacenamiento */
    printf("\n ZONAS DE ALMACENAMIENTO\n");
    nodoZonaActual = puerto->listaZonas;

    if (nodoZonaActual == NULL)
    {
        printf("  No hay zonas configuradas.\n");
    }
    else
    {
        while (nodoZonaActual != NULL)
        {
            zona = (tZona *)nodoZonaActual->dato;

<<<<<<< Updated upstream
            // Como tZona no tiene una Pila en el .h, solo imprimimos su c�digo.
            printf("  - Zona %s\n", zona->codigo);
=======
            printf("  - Zona %s: ", zona->codigo);

            if (pilaVacia(&zona->pila))
            {
                printf("[Vacia]\n");
            }
            else if (verTope(&zona->pila, &topeCont, sizeof(tContenedor)) == TODO_OK)
            {
                printf("Tope -> [%s]\n", topeCont.codigo);
            }
            else
            {
                printf("[Vacia]\n");
            }
>>>>>>> Stashed changes

            nodoZonaActual = nodoZonaActual->sig;
        }
    }

<<<<<<< Updated upstream
    // 3. Ventana de Planificacion (Hasta 3 camiones sin alterar la Cola)
=======
    /* 3. Ventana de Planificacion (Hasta 3 camiones sin alterar la Cola) */
>>>>>>> Stashed changes
    printf("\n VENTANA DE PLANIFICACION - CAMIONES EN ESPERA\n");
    if (colaVacia(&puerto->colaCamiones))
    {
        printf("No hay camiones esperando.\n");
    }
    else
    {
        nodoCamion = puerto->colaCamiones.pri;
        int contador = 1;

        while (nodoCamion != NULL && contador <= 3)
        {
            camion = (tCamion *)nodoCamion->dato;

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

// ENT
int entregarContenedor(tPuerto *puerto)
{
    tCamion camion;
    tNodo *listaZonas = puerto->listaZonas;
    tZona *zonaActual;
    tContenedor contenedorActual;

    verPrimero(&puerto->colaCamiones, &camion, sizeof(tCamion));

    while(listaZonas != NULL)
    {
        zonaActual = (tZona*)listaZonas->dato;
        verTope(&zonaActual->pilaContenedores, &contenedorActual, sizeof(tContenedor));
        if(strcmp(contenedorActual.codigo, camion.contenedorBuscado.codigo) == 0) // Ver si luego se cambia a cami�n.s�loC�digoBuscado
        {
<<<<<<< Updated upstream
            sacarDePila(&zonaActual->pilaContenedores, &contenedorActual, sizeof(tContenedor));
            sacarDeCola(&puerto->colaCamiones, &camion, sizeof(tCamion));
            return TODO_OK;
        }
        else
        {
            listaZonas = listaZonas->sig;
=======
            if (verTope(&zonaActual->pila, &contenedorActual, sizeof(tContenedor)) == TODO_OK)
            {
                if(strcmp(contenedorActual.codigo, camion.contenedorBuscado.codigo) == 0) // Ver si luego se cambia a cami�n.s�loC�digoBuscado
                {
                    sacarDePila(&zonaActual->pila, &contenedorActual, sizeof(tContenedor));
                    sacarDeCola(&puerto->colaCamiones, &camion, sizeof(tCamion));
                    zonaActual->capacidad++;
                    return TODO_OK;
                }
            }
>>>>>>> Stashed changes
        }
    }
    return CONTENEDOR_NO_ENCONTRADO;
}

//DES
int descargar(tPuerto *puerto, const tConfiguracion *config, const char *codMuelle, const char *codZona)
{
    // 1. Buscar el muelle ingresado
    int idxMuelle = -1;
    for (int i = 0; i < puerto->cantMuelles; i++)
    {
        if (strcmp(puerto->muelles[i].codigo, codMuelle) == 0)
        {
            idxMuelle = i;
            break;
        }
    }

    if (idxMuelle == -1 || puerto->muelles[idxMuelle].disponible == 1)
    {
        printf("\n[ERROR] El muelle %s esta libre o no existe.\n", codMuelle);
        return OPCION_NO_VALIDA;
    }

    // 2. Localizar la zona destino
    tNodo *nodoZona = localizarZona(&puerto->listaZonas, codZona);
    if (nodoZona == NULL)
    {
        printf("\n[ERROR] La zona %s no existe.\n", codZona);
        return OPCION_NO_VALIDA;
    }

    tZona *zonaDestino = (tZona *)nodoZona->dato;

    // 3. Validar capacidad de la pila de la zona
       if (zonaDestino->capacidad <= 0)
    {
        printf("\n[ERROR] La Zona %s esta llena (capacidad maxima alcanzada).\n", codZona);
        return OPCION_NO_VALIDA;
    }

    // 4. Extraer el contenedor de la cola del buque
    tContenedor contenedorExtraido;
    memset(&contenedorExtraido, 0, sizeof(tContenedor));

    if (sacarDeCola(&puerto->muelles[idxMuelle].buqueAtracado.sigContenedor, &contenedorExtraido, sizeof(tContenedor)) != TODO_OK)
    {
        printf("\n[ERROR] El buque en %s no tiene mas contenedores para descargar.\n", codMuelle);
        return OPCION_NO_VALIDA;
    }

    // 5. Apilar en la zona destino
    ponerEnPila(&zonaDestino->pila, &contenedorExtraido, sizeof(tContenedor));
    zonaDestino->capacidad--;

    // 6. Avanzar reloj T
    puerto->tiempoActual += config->tiempo_descarga_contenedor;

    printf("\n -> [DESCARGA OK] Contenedor %s descargado de %s a Zona %s (+%d min -> T=%d min).\n",
           contenedorExtraido.codigo, codMuelle, codZona,
           config->tiempo_descarga_contenedor, puerto->tiempoActual);

    return TODO_OK;
}

//REU
int reubicar(tLista *listaZonas, const char codZona)
{
    tNodo* zonaInsertar, *zonaRetirar;
    char container[4];
    zonaRetirar=localizarZona(listaZonas,codZona+4);//recibe "Zx Zy", pero compara solamente los promeros 2 caracteres
    zonaInsertar=localizarZona(listaZonas,codZona+7); //recibe "Zy" y lo compara con las zonas de la lista para posicionar a zonaRetirar
    if (((*tZona)zonaInsertar->dato->capacidad>0)&& pilaVacia(&(*tZona)zonaRetirar->dato->pila)==0)//verifica si hay espacio en una pila y si hay elementos en la otra
    {
        sacarDePila(&((*tZona)zonaRetirar->dato)->pila,container,sizeof(container));
        ponerEnPila(&((*tZona)zonaInsertar->dato)->pila,container,sizeof(container));
        ((*tZona)zonaRetirar->dato)->capacidad++;
        ((*tZona)zonaInsertar->dato)->capacidad--;
        return 1;
    }
<<<<<<< Updated upstream
    return 0;
=======

    if (pilaVacia(&zRetirar->pila))
    {
        printf("\n[ERROR] La zona de origen %s esta vacia.\n", codZonaOrigen);
        return OPCION_NO_VALIDA;
    }

    if (zInsertar->capacidad <= 0)
    {
        printf("\n[ERROR] La zona de destino %s esta llena (capacidad maxima alcanzada).\n", codZonaDestino);
        return OPCION_NO_VALIDA;
    }

    if (sacarDePila(&zRetirar->pila, &container, sizeof(tContenedor)) == TODO_OK)
    {
        ponerEnPila(&zInsertar->pila, &container, sizeof(tContenedor));
        zRetirar->capacidad++;
        zInsertar->capacidad--;
        return TODO_OK;
    }
    return OPCION_NO_VALIDA;
>>>>>>> Stashed changes
}
*/

void mostrarMuelle(const void *muelleDato)
{
    const tMuelle *muelle = muelleDato;

    printf("  - Muelle %s: ", muelle->codigo);
    if (muelle->disponible)
        printf("Disponible\n");
    else
        printf("No disponible\n");
}

<<<<<<< Updated upstream
//actualizarBuques(puerto, archivo)
//{
//    leer archivo y comparar con el tiempo actual a ver si llega algun buque
//      if (hay buque)
    //      if (no hay muelle disponible)
//          {
//            insertar buque en cola de espera del puerto
//          }
//          else
//          {
//            asignar a muelle
//          }
//}
//
////actualizarCamiones(puerto, archivo)
//{
//    leer archivo y comprar con el tiempo actual a ver si llega algun camion
//        if (hay camion)
//            insertar en cola de espera
//}
=======
void mostrarBuque(const void *buqueDato)
{
    const tBuque *buque = (tBuque*)buqueDato;

    tContenedor contenedor;
    verPrimero(&buque->sigContenedor, &contenedor, sizeof(tContenedor));
    printf("Buque %s: %s\n", buque->codigo, contenedor.codigo);

}

int actualizarBuquesCamiones(tPuerto *puerto)
{
    int eventoFuturo = NO_HAY_EVENTO_FUTURO;

    FILE *archivo = fopen("puerto.txt", "r");
    if (archivo == NULL)
        return ARCHIVO_NO_ENCONTRADO;

    char linea[MAX_LARGO_LINEA];

    while(fgets(linea, sizeof(linea), archivo) != NULL)
    {
        linea[strcspn(linea, "\n")] = '\0';     // Sacamos el '\n'

        if(linea[0] == 'B' || linea[0] == 'K')  //Se trabaja directamente sobre las lineas que empiezan por B o K
        {
            procesarLineaPuerto(linea, puerto);
        }
    }

    fclose(archivo);

    return eventoFuturo;
}

int procesarLineaPuerto(char *linea, tPuerto *puerto)
{
    char *token;
    char *codigo;
    char *codigoContenedor;
    char *valorT;
    char *contenedores;
    int tiempo;
    int eventoFuturo = NO_HAY_EVENTO_FUTURO;

    tMuelle *muelle = NULL;
    tBuque *buque;
    tCamion *camion;
    tContenedor *contenedor = (tContenedor*)malloc(sizeof(tContenedor));
    if (contenedor == NULL)
        return ERROR_SIN_MEM;

    token = strtok(linea, ";");     //Busco el primer campo B00X o K00X
    if(token == NULL)
        return eventoFuturo;

    codigo = token;                 //Guardo el codigo

    token = strtok(NULL, ";");      //Busco el segundo campo: T=X
    if(token == NULL)
        return eventoFuturo;

    valorT = token + 2;             //Salteamos "T="
    tiempo = atoi(valorT);

    token = strtok(NULL, ";");      //Busco el tercer campo: C=C10X,C10X,C10X...
    if(token == NULL)
        return eventoFuturo;

    contenedores = token + 2;       //Salteamos "C="

    if(tiempo > puerto->tiempoAnterior)
    {
        if(tiempo <= puerto->tiempoActual)
        {
            if(codigo[0] == 'B')
            {
                buque = (tBuque*)malloc(sizeof(tBuque));
                if (buque == NULL)
                    return ERROR_SIN_MEM;

                strcpy(buque->codigo, codigo);
                crearCola(&buque->sigContenedor);

                codigoContenedor = strtok(contenedores, ",");   //Saco el codigo del contenedor

                while(codigoContenedor != NULL)
                {
                    strcpy(contenedor->codigo, codigoContenedor);        //Guardo en la estructura tContenedor

                    ponerEnCola(&buque->sigContenedor, contenedor, sizeof(tContenedor));

                    codigoContenedor = strtok(NULL, ",");
                }

                if(buscarEnLista(&puerto->listaMuelles, NULL, &muelle, muelleDisponible, devolverMuelle))    //Busco si hay muelle disponible
                {
                    atracarBuque(muelle, buque);        //Si hay, atraco
                }
                else
                    ponerEnCola(&puerto->colaBuques, buque, sizeof(tBuque));    //Si no hay, a la cola de espera
            }
            else if(codigo[0] == 'K')
            {
                camion = (tCamion*)malloc(sizeof(tCamion));

                strcpy(camion->codigo, codigo);

                codigoContenedor = strtok(contenedores, ",");

                if(codigoContenedor != NULL)
                {
                    strcpy(camion->contenedorBuscado.codigo, codigoContenedor);
                }

                ponerEnCola(&puerto->colaCamiones, camion, sizeof(tCamion));   //Guardo el camion en la cola
            }
        }
        else
            eventoFuturo = HAY_EVENTO_FUTURO;
    }

    return eventoFuturo;
}

int muelleDisponible(const void *muelleDato, const void *nulo)
{
    const tMuelle *muelle = (const tMuelle*)muelleDato;

    return (muelle->disponible == 1);
}

void devolverMuelle(void *dato, void *destino)
{
    *(tMuelle **)destino = dato;
}

void atracarBuque(tMuelle *muelle, tBuque *buque)
{
    muelle->disponible = 0;
    muelle->buqueAtracado = *buque;
}

void liberarMemoriaPuerto(tPuerto *puerto)
{
    // 1. Liberar pilas de contenedores de cada zona y la lista de zonas
    tNodo *nodoZona = puerto->listaZonas;
    while (nodoZona != NULL)
    {
        tZona *z = (tZona *)nodoZona->dato;
        vaciarPila(&z->pila); // Vacía los contenedores apilados
        nodoZona = nodoZona->sig;
    }
    vaciarLista(&puerto->listaZonas);

    // 2. Liberar contenedores pendientes dentro de los buques en cola
    while (!colaVacia(&puerto->colaBuques))
    {
        tBuque b;
        sacarDeCola(&puerto->colaBuques, &b, sizeof(tBuque));
        vaciarCola(&b.sigContenedor); // Vacía la cola interna de contenedores del buque
    }
    vaciarCola(&puerto->colaBuques);

    // 3. Liberar cola de camiones
    vaciarCola(&puerto->colaCamiones);

    printf("\n[INFO] Memoria del puerto liberada correctamente en su totalidad.\n");
}


int hayEventosFuturos(const tPuerto *puerto, FILE *archEscenario, int duracionJornada)
{
    if (puerto == NULL || archEscenario == NULL)
        return 0;

    char linea[200];
    int  tiempo;

    rewind(archEscenario);
    while (fgets(linea, sizeof(linea), archEscenario) != NULL)
    {
        if (linea[0] != 'B' && linea[0] != 'K')
            continue;

        if (sscanf(linea, "%*[^;];T=%d", &tiempo) == 1 &&
            tiempo > puerto->tiempoActual &&
            tiempo <= duracionJornada)
            return 1;
    }
    return 0;
}

int hayBuquesPendientes(const tPuerto *puerto)
{
    if (puerto == NULL)
        return 0;

    /* Buques en cola de espera de muelle */
    if (!colaVacia(&puerto->colaBuques))
        return 1;

    /* Buques atracados con contenedores por descargar */
    for (int i = 0; i < puerto->cantMuelles; i++)
    {
        if (puerto->muelles[i].disponible == 0 &&
            !colaVacia(&puerto->muelles[i].buqueAtracado.sigContenedor))
            return 1;
    }
    return 0;
}

int hayCamionesPendientes(const tPuerto *puerto)
{
    return (puerto != NULL && !colaVacia(&puerto->colaCamiones));
}

int hayOperacionValida(const tPuerto *puerto, const tConfiguracion *config)
{
    if (puerto == NULL || config == NULL)
        return 0;

    tNodo *nodoZona;

    //DES: muelle con carga + al menos una zona con capacidad
    int hayZonaConCapacidad = 0;
    nodoZona = puerto->listaZonas;
    while (nodoZona != NULL)
    {
        tZona *z = (tZona *)nodoZona->dato;
        if (z->capacidad > 0)
        {
            hayZonaConCapacidad = 1;
            break;
        }
        nodoZona = nodoZona->sig;
    }

    if (hayZonaConCapacidad)
    {
        for (int i = 0; i < puerto->cantMuelles; i++)
        {
            if (puerto->muelles[i].disponible == 0 &&
                !colaVacia(&puerto->muelles[i].buqueAtracado.sigContenedor))
                return 1;
        }
    }

    //REU: zona origen con elementos + OTRA zona con capacidad
    nodoZona = puerto->listaZonas;
    while (nodoZona != NULL)
    {
        tZona *zOrigen = (tZona *)nodoZona->dato;
        if (!pilaVacia(&zOrigen->pila))
        {
            tNodo *nodoDest = puerto->listaZonas;
            while (nodoDest != NULL)
            {
                tZona *zDest = (tZona *)nodoDest->dato;
                if (zDest != zOrigen && zDest->capacidad > 0)
                    return 1;
                nodoDest = nodoDest->sig;
            }
        }
        nodoZona = nodoZona->sig;
    }

    //ENT: contenedor del frente al tope de alguna zona
    if (!colaVacia(&puerto->colaCamiones))
    {
        tCamion camionFrente;
        if (verPrimero(&puerto->colaCamiones, &camionFrente, sizeof(tCamion)) == TODO_OK)
        {
            nodoZona = puerto->listaZonas;
            while (nodoZona != NULL)
            {
                tZona *z = (tZona *)nodoZona->dato;
                if (!pilaVacia(&z->pila))
                {
                    tContenedor tope;
                    if (verTope(&z->pila, &tope, sizeof(tContenedor)) == TODO_OK &&
                        strcmp(tope.codigo, camionFrente.contenedorBuscado.codigo) == 0)
                        return 1;
                }
                nodoZona = nodoZona->sig;
            }
        }
    }

    return 0;
}

int obtenerProximoEvento(const tPuerto *puerto, FILE *archEscenario, int duracionJornada)
{
    if (puerto == NULL || archEscenario == NULL)
        return -1;

    char linea[200];
    int  tiempo;
    int  minimo = -1;

    rewind(archEscenario);
    while (fgets(linea, sizeof(linea), archEscenario) != NULL)
    {
        if (linea[0] != 'B' && linea[0] != 'K')
            continue;

        if (sscanf(linea, "%*[^;];T=%d", &tiempo) == 1 &&
            tiempo > puerto->tiempoActual &&
            tiempo <= duracionJornada)
        {
            if (minimo == -1 || tiempo < minimo)
                minimo = tiempo;
        }
    }
    return minimo;
}

int puedeFinalizarNormalmente(const tPuerto *puerto, FILE *archEscenario, int duracionJornada)
{
    return !hayEventosFuturos(puerto, archEscenario, duracionJornada) &&
           !hayBuquesPendientes(puerto) &&
           !hayCamionesPendientes(puerto);
}

int hayBloqueoOperativo(const tPuerto *puerto, FILE *archEscenario,
                        int duracionJornada, const tConfiguracion *config)
{
    if (puedeFinalizarNormalmente(puerto, archEscenario, duracionJornada))
        return 0;

    if (hayEventosFuturos(puerto, archEscenario, duracionJornada))
        return 0;

    if (hayOperacionValida(puerto, config))
        return 0;

    return 1;
}
>>>>>>> Stashed changes
