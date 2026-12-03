#ifndef PUERTO_H_INCLUDED
#define PUERTO_H_INCLUDED

#include "estructurasDeDatos.h"

// Declaración previa para evitar inclusión circular con simulador.h
typedef struct tConfiguracion tConfiguracion;

// Definiciones de tamaños
#define TAM_COD_CONTENEDOR 10
#define TAM_COD_MUELLE 15
#define TAM_COD_BUQUE 10
#define TAM_COD_CAMION 10
#define TAM_COD_ZONA 15
#define TAM_MAX_NOMBRE_OPERADOR 60
#define MAX_LARGO_LINEA 200

#define TODO_OK 0

#define HAY_EVENTO_FUTURO 1
#define NO_HAY_EVENTO_FUTURO 0
#define CONTENEDOR_NO_ENCONTRADO 51

#define FIN_DE_JORNADA 0
#define JORNADA_ACTIVA 1

#define ARCHIVO_NO_ENCONTRADO 789

typedef struct
{
    char codigo[TAM_COD_CONTENEDOR];
} tContenedor;

typedef struct
{
    char codigo[TAM_COD_BUQUE];
    tCola sigContenedor;
} tBuque;

typedef struct
{
    char codigo[TAM_COD_MUELLE];
    int disponible; // 1 = Disponible, 0 = Ocupado
    tBuque buqueAtracado;
} tMuelle;

typedef struct
{
    char codigo[TAM_COD_CAMION];
    tContenedor contenedorBuscado;
} tCamion;

typedef struct
{
    tPila pila;
    int capacidad;          // Capacidad máxima configurada (cap_max_pila)
    int cantContenedores;   // Cantidad actual de contenedores apilados
    char codigo[TAM_COD_ZONA];
} tZona;

typedef struct
{
    char nombre[TAM_MAX_NOMBRE_OPERADOR];
    int partidasJugadas;
    int maxPuntaje;
    int puntajeAcumulado;
} tOperador;

typedef struct
{
    int minutoInicio;
    int minutoFin;
    char codigoOp[5];
    char codContenedor[TAM_COD_CONTENEDOR];
    char origen[TAM_COD_ZONA];
    char destino[TAM_COD_ZONA];
} tRegistroOperacion;

typedef struct tPuerto
{
    int tiempoAnterior;
    int tiempoActual;
    int puntuacionProvisoria;
    tLista listaMuelles;
    int cantMuelles;
    tCola colaBuques;
    tLista listaZonas;
    tCola colaCamiones;
    tLista historialOperaciones;
    int operacionesRealizadas;
    int contenedoresEntregados;
    int buquesDescargados;
    int reorganizacionesRealizadas;
} tPuerto;

#include "simulador.h"

// COMANDOS
void mostrarEstadoPuerto(const tPuerto *puerto);
int entregarContenedor(tPuerto *puerto, int minInicio, int minFin);
int descargar(tPuerto *puerto, const tConfiguracion *config, const char *codMuelle, const char *codZona, int minInicio, int minFin);
int reubicar(tPuerto *puerto, const char *codZonaOrigen, const char *codZonaDestino, int minInicio, int minFin);

// Auxiliares y soporte
tNodo* localizarZona(tLista *listaZonas, const char *codZona);
tMuelle* localizarMuelle(tLista *listaMuelles, const char *codMuelle);
tMuelle* buscarMuelleLibre(tLista *listaMuelles);
void asignarBuquesEnEspera(tPuerto *puerto);
void registrarHistorial(tPuerto *puerto, int minInicio, int minFin, const char *op, const char *cont, const char *orig, const char *dest);
int hayOperacionesValidas(const tPuerto *puerto, const tConfiguracion *config);
int hayCargaOCamionesPendientes(const tPuerto *puerto);
void liberarMemoriaPuerto(tPuerto *puerto);
int proximoMinutoEvento(FILE *archEscenario, int tiempoActual, int duracionJornada);

#endif // PUERTO_H_INCLUDED
