#ifndef ESTRUCTURASDEDATOS_H_INCLUDED
#define ESTRUCTURASDEDATOS_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//Defines pila
#define TAM_PILA 50
#define ERROR_PILA_LLENA 500
#define ERROR_PILA_VACIA -500
//Defines cola
#define ERROR_SIN_MEM 123
#define ERROR_COLA_VACIA 456
//Defines lista
#define ERROR_LISTA_VACIA -888
#define ERROR_ELEM_DUP -999
#define ACEPTA_DUP 1
#define NO_ACEPTA_DUP 0
#define ELEM_ENCONTRADO 1
#define ELEM_NO_ENCONTRADO 0
#define HAY_OCURRENCIA 0
//#Defines Arbol
#define SIN_MEMORIA -900
#define INSERTADO 345
#define DUPLICADO 348

#define TODO_OK 0
#define MINIMO(X,Y) ((X) < (Y)) ? (X) : (Y)

typedef struct sNodo
{
    void *dato;
    unsigned tam;
    struct sNodo *sig;
} tNodo;

typedef struct sNodoA
{
    void* dato;
    unsigned tam;
    struct sNodoA* izq;
    struct sNodoA* der;
}tNodoA; //Estructura de arbol;


typedef struct
{
    char pila[TAM_PILA];
    unsigned tope;
} tPila;

typedef struct
{
    tNodo *pri, *ult;
} tCola;

typedef tNodo *tLista;
typedef tNodoA* tArbol;

typedef void (*Mostrar)(const void* dato);
typedef int (*Cmp)(const void* e1, const void* e2);

//Funciones Pila
void crearPila(tPila *pl);
void vaciarPila(tPila *pl);
int ponerEnPila(tPila *pl, const void *dato, unsigned cantBytes);
int sacarDePila(tPila *pl, void *buffer, unsigned cantBytes);
int pilaLlena(const tPila *pl, unsigned cantBytes);
int pilaVacia(const tPila *pl);
int verTope(const tPila *pl, void *buffer, unsigned cantBytes);

//Funciones Cola
void crearCola(tCola *pc);
int colaLlena(const tCola *pc, unsigned cantBytes);
int ponerEnCola(tCola *pc, const void *dato, unsigned cantBytes);
int verPrimero(const tCola *pc, void *buffer, unsigned cantBytes);
int colaVacia(const tCola *pc);
int sacarDeCola(tCola *pc, void *buffer, unsigned cantBytes);
void vaciarCola(tCola *pc);

//Funciones Lista
void crearLista(tLista *pl);
void vaciarLista(tLista *pl);
int listaLlena(tLista *pl);
int listaVacia(tLista *pl);
int insertarAlFinal(tLista *pl, void *dato, unsigned tam);
int insertarSinDuplicados(tLista *pl, void *dato, unsigned tam, int (*cmp)(const void *elem1, const void *elem2), void (*accion)(void *elemEnLista, void *datoAccion)); //Agregar parametro de una funcion de accion
int insertarEnOrden(tLista *pl, void *dato, unsigned tam, int (*cmp)(const void *elem1, const void *elem2), int aceptaDuplicados, void (*accion)(void *elemEnLista, void *datoAccion)); //Agregar parametro de si acepta dup. Si no acepta, puede que no haga nada, o que haga una accion
int mostrarLista(const tLista *pl, void (*muestra)(const void *dato));
int buscarEnLista(const tLista *pl, const void *buscado, void *devolver, int (*cmp)(const void *elem1, const void *elem2), void (*accion)(void *dato, void *devolucion));

//Funciones Arbol
void crearArbol(tArbol* pa);
void recorrerInorden(tArbol* pa, Mostrar mostrar);
int insertarEnArbol(tArbol* pa, void* dato, unsigned tam, Cmp cmp);
int altura (tArbol* pa);
int eliminarRaiz(tArbol* pa);
int eliminarPorClave(tArbol* pa,void* clave, unsigned tam, Cmp cmp);
tNodoA** buscarMayor(tArbol* pa);
tNodoA** buscarMenor(tArbol* pa);
tNodoA** buscarClave(tArbol* pa,const void* clave, Cmp cmp);
void liberarArbol(tArbol *pa);
void cargarOrdEnBalanceado(tArbol* pa, FILE* arch, int ini, int fin);
int indexarOrdenado(tArbol* pa, FILE* arch);

#endif // ESTRUCTURASDEDATOS_H_INCLUDED
