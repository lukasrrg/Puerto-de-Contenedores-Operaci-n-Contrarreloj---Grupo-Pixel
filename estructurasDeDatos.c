#include "estructurasDeDatos.h"

//Funciones pila
void crearPila(tPila *pl)
{
    pl->tope = TAM_PILA;
}

void vaciarPila(tPila *pl)
{
    pl->tope = TAM_PILA;
}

int pilaVacia(const tPila *pl)
{
    return (pl->tope == TAM_PILA);
}

int pilaLlena(const tPila *pl, unsigned cantBytes)
{
    return (pl->tope < cantBytes + sizeof(cantBytes));
}

int ponerEnPila(tPila *pl, const void *dato, unsigned cantBytes)
{
    if (pl->tope < cantBytes + sizeof(cantBytes))        //Verifico que todavia quede espacio en la pila
        return ERROR_PILA_LLENA;

    pl->tope -= cantBytes;                         //Guardo el tamaño del dato
    memcpy(pl->pila + pl->tope, dato, cantBytes);
    pl->tope -= sizeof(unsigned);            //Guardo el dato
    memcpy(pl->pila + pl->tope, &cantBytes, sizeof(unsigned));

    return TODO_OK;
}

int sacarDePila(tPila *pl, void *buffer, unsigned cantBytes)
{
    if (pl->tope == TAM_PILA)        //Verifico que la pila no este vacia
        return ERROR_PILA_VACIA;

    unsigned tamDato;

    memcpy(&tamDato, pl->pila + pl->tope, sizeof(unsigned));      //Recupero el tamaño del dato
    pl->tope += sizeof(unsigned);

    memcpy(buffer, pl->pila + pl->tope, MINIMO(tamDato, cantBytes));             //Recupero el dato
    pl->tope += tamDato;

    return TODO_OK;
}

int verTope(const tPila *pl, void *buffer, unsigned cantBytes)
{
    if (pl->tope == TAM_PILA)        //Verifico que la pila no este vacia
        return ERROR_PILA_VACIA;

    unsigned tamDato;

    memcpy(&tamDato, pl->pila + pl->tope, sizeof(unsigned));      //Recupero el tamaño del dato

    memcpy(buffer, pl->pila + pl->tope + sizeof(unsigned), MINIMO(tamDato, cantBytes));             //Recupero el dato

    return TODO_OK;
}


//Funciones cola
void crearCola(tCola *pc)
{
    pc->pri = NULL;
    pc->ult = NULL;     //no es necesario
}

int colaLlena(const tCola *pc, unsigned cantBytes) //NO tiene mucho sentido, hagamos que devuelva que nunca esta llena
{
    return TODO_OK;
}

int ponerEnCola(tCola *pc, const void *dato, unsigned cantBytes)
{
//  Verifico que haya memoria --> reservo memoria para nodo + dato
    tNodo *nodoActual;
    nodoActual = malloc(sizeof(tNodo));
    if (nodoActual == NULL)
        return ERROR_SIN_MEM;

    nodoActual->dato = malloc(cantBytes);
    if (nodoActual->dato == NULL)
    {
        free(nodoActual);
        return ERROR_SIN_MEM;
    }


//  Pude reservar memoria. Copio dato (parametro) en nodo.dato
    memcpy(nodoActual->dato, dato,cantBytes);
//  Copio cantBytes en nodo.dato
    nodoActual->tam = cantBytes;
//  El nodo actual que se agrega siempre va a ser el ultimo de la cola, osea, no hay siguiente
    nodoActual->sig = NULL;
//  Si es el primer elemento (pri == NULL) ---> pri <- dir del nodo actual
    if (pc->pri == NULL)
        pc->pri = nodoActual;
    else    //Si no es el primero tengo que ir al ultimo y cambiarle el sig (ult.sig = direccion nodo actual)
        pc->ult->sig = nodoActual;
//  Actualizo ult
    pc->ult = nodoActual;

    return TODO_OK;
}

int verPrimero(const tCola *pc, void *buffer, unsigned cantBytes)
{
//  Verifico si la cola esta vacia
    if (pc->pri == NULL)
        return ERROR_COLA_VACIA;

    tNodo *nodoActual = pc->pri;
//  Copio el dato --> min(cantBytes, pri.tam)
    memcpy(buffer, nodoActual->dato, MINIMO(cantBytes, nodoActual->tam));

    return TODO_OK;
}

int colaVacia(const tCola *pc)
{
    return (pc->pri == NULL);
}

int sacarDeCola(tCola *pc, void *buffer, unsigned cantBytes)
{
//  Verifico si la cola esta vacia
    if (pc->pri == NULL)
        return ERROR_COLA_VACIA;

    tNodo *nodoActual = pc->pri;
//  Copio el dato --> min(cantBytes, pri.tam)
    memcpy(buffer, nodoActual->dato, MINIMO(cantBytes, nodoActual->tam));
//  Actualizo pri (pri = pri.sig o elim.sig)
    pc->pri = nodoActual->sig;
//  Libero al dato
    free(nodoActual->dato);
//  Libero al nodo
    free(nodoActual);

    return TODO_OK;
}

void vaciarCola(tCola *pc)
{
    tNodo *nodoActual = pc->pri;

    while (nodoActual != NULL)  //Mientras nodoActual siga señalando a algo...
    {
        pc->pri = nodoActual->sig;  //Guardo el siguiente elemento en pri
        free(nodoActual->dato);     //Libero el dato
        free(nodoActual);           //Libero el nodo
        nodoActual = pc->pri;       //Ahora nodoActual apunta al nuevo nodo
    }
}


//Funciones lista
void crearLista(tLista *pl)
{
    *pl = NULL;
}

void vaciarLista(tLista *pl)
{
    tNodo* elim;

    while(*pl != NULL)
    {
        elim = *pl; // Guardamos la referencia al nodo actual
        *pl = elim->sig; // Avanzamos el puntero de la lista al siguiente
        free(elim->dato); // Liberamos el dato reservado dinámicamente
        free(elim); // Liberamos el nodo

    }
}

int listaLlena(tLista *pl)
{
    return TODO_OK;         //Siempre retorno que hay lugar
}

int listaVacia(tLista *pl)
{
    return (*pl == NULL);
}

int insertarAlFinal(tLista *pl, void *dato, unsigned tam)
{
//  Avanzo hasta que no haya nada, cuando avanzo, avanzo hacia LA DIRECCION DEL SIG DEL NODO ACTUAL (pl = &(*pl)->sig )
    while(*pl != NULL)
        pl = &(*pl)->sig;


//  Si no hay nada---> Reservo memoria para el nodo
    tNodo *nuevoNodo = (tNodo *)malloc(sizeof(tNodo));
    if (nuevoNodo == NULL)      //Si no hay memoria retorno ERROR_SIN_MEM
        return ERROR_SIN_MEM;

    nuevoNodo->dato = malloc(tam);
    if (nuevoNodo->dato == NULL)
    {
        free(nuevoNodo);
        return ERROR_SIN_MEM;
    }

    *pl = nuevoNodo;
//  Copio el dato en nodo.dato
    memcpy(nuevoNodo->dato, dato, tam);
//  Copio el tam en nodo.tam
    nuevoNodo->tam = tam;
//  Seteo nodo.sig en NULL
    nuevoNodo->sig = NULL;


    return TODO_OK;
}

int insertarSinDuplicados(tLista *pl, void *dato, unsigned tam, int (*cmp)(const void *elem1, const void *elem2), void (*accion)(void *elemEnLista, void *datoAccion))
{
    //  Avanzo hasta que no haya nada, cuando avanzo, avanzo hacia LA DIRECCION DEL SIG DEL NODO ACTUAL (pl = &(*pl)->sig )
    while(*pl != NULL)
    {
        if (cmp(dato, (*pl)->dato) == 0)
        {
            if (accion != NULL)
                accion((*pl)->dato, dato);
            return ERROR_ELEM_DUP;
        }
        pl = &(*pl)->sig;
    }

//  Si no hay nada---> Reservo memoria para el nodo
    tNodo *nuevoNodo = (tNodo *)malloc(sizeof(tNodo));
    if (nuevoNodo == NULL)      //Si no hay memoria retorno ERROR_SIN_MEM
        return ERROR_SIN_MEM;

    nuevoNodo->dato = malloc(tam);
    if (nuevoNodo->dato == NULL)
    {
        free(nuevoNodo);
        return ERROR_SIN_MEM;
    }

    *pl = nuevoNodo;
//  Copio el dato en nodo.dato
    memcpy(nuevoNodo->dato, dato, tam);
//  Copio el tam en nodo.tam
    nuevoNodo->tam = tam;
//  Seteo nodo.sig en NULL
    nuevoNodo->sig = NULL;


    return TODO_OK;
}

int insertarEnOrden(tLista *pl, void *dato, unsigned tam, int (*cmp)(const void *elem1, const void *elem2), int aceptaDuplicados, void (*accion)(void *elemEnLista, void *datoAccion))
{
    //Me muevo hasta la ultima posicion
    while(*pl != NULL && cmp(dato, (*pl)->dato) >= 0)
    {
        if (aceptaDuplicados == NO_ACEPTA_DUP && cmp(dato, (*pl)->dato) == 0)
        {
            if (accion != NULL)
                accion((*pl)->dato, dato);
            return ERROR_ELEM_DUP;
        }

        pl = &(*pl)->sig;
    }

//  Si no hay nada---> Reservo memoria para el nodo
    tNodo *nuevoNodo = (tNodo *)malloc(sizeof(tNodo));
    if (nuevoNodo == NULL)      //Si no hay memoria retorno ERROR_SIN_MEM
        return ERROR_SIN_MEM;

    nuevoNodo->dato = malloc(tam);
    if (nuevoNodo->dato == NULL)
    {
        free(nuevoNodo);
        return ERROR_SIN_MEM;
    }


//  Copio el dato en nodo.dato
    memcpy(nuevoNodo->dato, dato, tam);
//  Copio el tam en nodo.tam
    nuevoNodo->tam = tam;
//  Seteo nodo.sig en NULL
    nuevoNodo->sig = *pl;


    *pl = nuevoNodo;

    return TODO_OK;
}

int mostrarLista(const tLista *pl, void (*muestra)(const void *dato))
{
    if (*pl == NULL)
        return ERROR_LISTA_VACIA;
    else
        do
        {
            muestra((*pl)->dato);

            pl = &(*pl)->sig;
        } while(*pl != NULL);

    return TODO_OK;
}

int buscarEnLista(const tLista *pl, const void *buscado, void *devolver, int (*cmp)(const void *elem1, const void *elem2), void (*accion)(void *dato, void *devolucion))
{
    while (*pl != NULL)
    {
        if (cmp((*pl)->dato, buscado) == HAY_OCURRENCIA)
        {
            accion((*pl)->dato, devolver);

            return ELEM_ENCONTRADO;
        }

        pl = &(*pl)->sig;
    }

    return ELEM_NO_ENCONTRADO;
}


//Funciones Arbol

void crearArbol(tArbol* pa)
{
    *pa=NULL;
}

void recorrerInorden(tArbol* pa, Mostrar mostrar)
{
    if(*pa==NULL)
    {
        return;
    }
    recorrerInorden(&(*pa)->izq,mostrar);
    mostrar((*pa)->dato);
    recorrerInorden(&(*pa)->der,mostrar);
}

int insertarEnArbol(tArbol* pa, void* dato, unsigned tam, Cmp cmp)
{
    tNodoA* nue;
    if (*pa==NULL)
    {
        nue=(tNodoA*)malloc(sizeof(tNodoA));
        nue->dato=malloc(tam);
        if(nue==NULL || nue->dato==NULL)
        {
            free(nue);
            return SIN_MEMORIA;
        }
        memcpy(nue->dato,dato,tam);
        nue->tam=tam;
        nue->der=NULL;
        nue->izq=NULL;
        *pa=nue;

        return INSERTADO;
    }
    if(cmp((*pa)->dato,dato)>0)
    {
        return insertarEnArbol(&(*pa)->izq, dato, tam, cmp);
    }
    if(cmp((*pa)->dato,dato)<0)
    {
        return insertarEnArbol(&(*pa)->der, dato, tam, cmp);
    }
    return DUPLICADO;
}

int altura (tArbol* pa)
{
    int hi, hd;
    if(!*pa)
    {
        return 0;
    }
    hi = altura(&(*pa)->izq);
    hd = altura(&(*pa)->der);
    return (hi>hd? hi:hd) +1;
}

tNodoA** buscarClave(tArbol* pa,const void* clave, Cmp cmp)
{
    int comp;

    while ((*pa) && (comp=cmp(clave,(*pa)->dato)))
    {
        if (comp>0)
        {
            pa = &(*pa)->der;
        }
        else
        {
            pa = &(*pa)->izq;
        }
    }
    if(!*pa)
    {
        return NULL;
    }

    return (tNodoA**)pa;
}

tNodoA** buscarMenor(tArbol* pa)
{
    if(*pa==NULL)
    {
        return NULL;
    }
    while((*pa)->izq!=NULL)
    {
        pa=&(*pa)->izq;
    }
    return (tNodoA**)pa;
}

tNodoA** buscarMayor(tArbol* pa)
{
    if(*pa==NULL)
    {
        return NULL;
    }
    while((*pa)->der!=NULL)
    {
        pa=&(*pa)->der;
    }
    return (tNodoA**)pa;
}

int eliminarRaiz(tArbol* pa)
{
    tNodoA **remp, *elim;
    if(!*pa)
    {
        return 0;
    }

    free((*pa)->dato);
    if(!(*pa)->izq && !(*pa)->der)
    {
        free(*pa);
        *pa=NULL;
        return 1;
    }

    remp = altura(&(*pa)->izq) > altura(&(*pa)->der) ? buscarMayor(&(*pa)->izq) : buscarMenor(&(*pa)->der);
    elim = *remp;
    (*pa)->dato = elim->dato;
    (*pa)->tam = elim->tam;
    *remp = elim->izq ? elim->izq : elim->der;
    free(elim);

    return 1;
}

int eliminarPorClave(tArbol* pa,void* clave, unsigned tam, Cmp cmp)
{
    if(!(pa=buscarClave(pa,clave,cmp)))
    {
        return 0;
    }
    memcpy(clave,(*pa)->dato,MINIMO((*pa)->tam,tam));
    return eliminarRaiz(pa);
}

void liberarArbol(tArbol *pa)
{
    if (pa == NULL || *pa == NULL)
        return;
    liberarArbol(&(*pa)->izq);
    liberarArbol(&(*pa)->der);
    free((*pa)->dato);
    free(*pa);
    *pa = NULL;
}

/*void cargarOrdEnBalanceado(tArbol* pa, FILE* arch, int ini, int fin)
{
    size_t med = (ini+fin)/2;
    tIndice ind;
    tAlumno alum;
    if(ini>fin)
    {
        return;
    }
    fseek(arch,med*sizeof(tAlumno),SEEK_SET);
    fread(&alum,sizeof(tAlumno),1,arch);
    ind.clave=alum.codAlum;
    ind.indiceReg=med;

    insertarEnArbol(pa,&ind,sizeof(tIndice),cmpIndDNI);

    cargarOrdEnBalanceado(pa,arch,ini,med-1);
    cargarOrdEnBalanceado(pa,arch,med+1,fin);
}

int indexarOrdenado(tArbol* pa, FILE* arch)
{
    size_t cantreg;
    fseek(arch,0,SEEK_END);
    cantreg=ftell(arch)/sizeof(tAlumno);
    cargarOrdEnBalanceado(pa,arch,0,cantreg-1);
    return 1;
}*/
