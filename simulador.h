#ifndef SIMULADOR_H_INCLUDED
#define SIMULADOR_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "estructurasDeDatos.h"

// Estados de juego
#define PANTALLA_INICIAL -1
#define SALIR 0
#define JUGAR 1
#define ESTADISTICAS 2

#define OPCION_VALIDA 1
#define OPCION_NO_VALIDA 0

#define LONG_VALOR_CONFIG 4
#define ARCHIVO_NO_ENCONTRADO 789

typedef struct tConfiguracion
{
    int cap_max_pila,
        tiempo_descarga_contenedor,
        tiempo_reubicacion_contenedor,
        tiempo_carga_camion,
        duracion_jornada_minutos,
        cantidad_muelles,
        cantidad_zonas,
        maximo_buques,
        maximo_camion,
        maximo_contenedores_por_buque;
} tConfiguracion;

#include "puerto.h"

// Pantallas de juego
void pantallaInicial(int *estadoDeJuego);
int ingresarNombreOperador(char *nombreDestino);
void jornadaOperativa(tPuerto *puerto, tConfiguracion *configuracion, char *nombreOp, tArbol *arbolEstadisticas);
void mostrarPantallaEstadisticas(void);

// Persistencia y Estadísticas
void cargarArbolDesdeArchivo(tArbol *pa, const char *nombreArch);
void registrarOperadorAlInicio(tArbol *pa, const char *nombreOp);
void actualizarEstadisticasOperador(tArbol *pa, const char *nombreOp, int puntajeObtenido);
void guardarArbolEnArchivoRec(tArbol pa, FILE *arch);
void recolectarOperadoresRec(tArbol pa, tOperador *vec, int *cant, int maxElems);

// Funciones configuracion y escenario
int leerArchivoConfiguracion(tConfiguracion *configuracion);
void configuracionMostrar(tConfiguracion *config);
int generarEscenario(const tConfiguracion *config);
void inicializarPuerto(tPuerto *puerto, const tConfiguracion *configuracion);
void inicializarMuelles(tLista *listaMuelles, int cantidad);
void crearZonas(tLista *listaZonas, int cantidadZonas, int capacidadZonas);

// Juego
int verificarZonas(const char *codzona, tLista *listaZonas);
int procesarArribosDelMinuto(FILE *archEscenario, tPuerto *puerto, int asignarMuelles);
int quedanEventosFuturos(FILE *archEscenario, int tiempoActual, int duracionJornada);
void avanzarRelojMinutoAMinuto(FILE *archEscenario, tPuerto *puerto, int minutosAAvanzar, int procesarUltimoMinuto);
void finalizarJornada(tPuerto *puerto, tArbol *arbolEstadisticas, const char *nombreOperador);

// Funciones auxiliares
void stringMayuscula(char *str);
int cmpCodZona(const void *c1, const void *c2);
int cmpOperadorNombre(const void *e1, const void *e2);
int cmpRankingOperadores(const void *a, const void *b);

#endif // SIMULADOR_H_INCLUDED
