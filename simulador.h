#ifndef SIMULADOR_H_INCLUDED
#define SIMULADOR_H_INCLUDED

#include "estructurasDeDatos.h"

//typedef struct tPuerto tPuerto;

//Estados de juego
#define PANTALLA_INICIAL -1
#define SALIR 0
#define JUGAR 1
#define ESTADISTICAS 2

#define OPCION_VALIDA 1
#define OPCION_NO_VALIDA 0

#define LONG_VALOR_CONFIG 4
#define ARCHIVO_NO_ENCONTRADO 789


typedef struct
{
    int     cap_max_pila,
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

#include "puerto.h" //Este include es para que tome tConfiguracion en puerto (No mover)

//typedef int (Cmp*)(const void*, const void*);    pensé en usarlo para cmpCodZona, pero por ahora no lo veo necesario

//Pantallas de juego
void pantallaInicial(int *estadoDeJuego);
int ingresarNombreOperador(char *nombreDestino);
<<<<<<< Updated upstream
void jornadaOperativa(tPuerto *puerto, tConfiguracion *configuracion, char *nombreOp);
=======
void jornadaOperativa(tPuerto *puerto, tConfiguracion *configuracion, char *nombreOp, tArbol *arbolEstadisticas);
void mostrarPantallaEstadisticas(void);
void actualizarEstadisticasOperador(tArbol *pa, const char *nombreOp, int puntaje, int operaciones);
>>>>>>> Stashed changes

//Funciones configuracion
int obtenerValorConfiguracion(char *cadena, FILE *archivo);
int leerArchivoConfiguracion(tConfiguracion *configuracion);
void configuracionMostrar(tConfiguracion *config);
void inicializarPuerto(tPuerto *puerto, tConfiguracion *configuracion);
void inicializarMuelles(tLista *listaMuelles, int cantidad);
void crearZonas(tLista *listaZonas, int cantidadZonas, int capacidadZonas);

//Juego
void ejecutarJornada(tPuerto *puerto, const tConfiguracion *config, FILE *archEscenario);
tNodo* localizarZona(tLista *listaZonas, const char *codZona);
int verificarZonas(const char *codzona, tLista *listaZonas);
int procesarArribosDelMinuto(FILE *archEscenario, tPuerto *puerto);

//Funciones para el archivo
void guardarArbolEnArchivoRec(tArbol pa, FILE *arch);
void cargarOperadoresEnBalanceado(tArbol *pa, FILE *arch, int ini, int fin);
int  indexarOperadores(tArbol *pa, FILE *arch);
void mostrarRankingDesdeArbol(tArbol arbol);
int  contarNodos(tArbol arbol);
void liberarArbol(tArbol *pa);
int  cmpRanking(const void *e1, const void *e2);

//Funciones auxiliares
void stringMayuscula(char *str);
int cmpCodZona(const void* c1, const void* c2);
<<<<<<< Updated upstream
=======
int cmpOperadorNombre(const void *e1, const void *e2);
void mostrarOperador(const void *dato);
>>>>>>> Stashed changes

#endif // SIMULADOR_H_INCLUDED
