#include "simulador.h"

int main()
{
    int estadoActualDeJuego = PANTALLA_INICIAL;
    tConfiguracion configuracion;
    char nombreOp[TAM_MAX_NOMBRE_OPERADOR];
    tPuerto miPuerto;
    tArbol arbolEstadisticas;

    crearArbol(&arbolEstadisticas);
    cargarArbolDesdeArchivo(&arbolEstadisticas, "operadores.dat");

    while (estadoActualDeJuego != SALIR)
    {
        system("cls");

        switch (estadoActualDeJuego)
        {
        case PANTALLA_INICIAL:
            pantallaInicial(&estadoActualDeJuego);
            break;

        case JUGAR:
            system("cls");

            // 1. Pedir nombre del operador activo
            ingresarNombreOperador(nombreOp);
            printf("\n -> Operador activo registrado: %s\n\n", nombreOp);

            // 2. Leer configuracion desde config.txt
            if (leerArchivoConfiguracion(&configuracion) == TODO_OK)
            {
                printf("--- CONFIGURACION CARGADA ---\n");
                configuracionMostrar(&configuracion);
            }
            else
            {
                printf("[ERROR] No se pudo leer config.txt\n");
                estadoActualDeJuego = PANTALLA_INICIAL;
                break;
            }

            // 3. Inicializar puerto (muelles dinamicos, zonas con capacidad, colas e historial)
            inicializarPuerto(&miPuerto, &configuracion);

            // 4. Iniciar la jornada operativa (finalizarJornada ya guarda estadisticas y libera memoria)
            jornadaOperativa(&miPuerto, &configuracion, nombreOp, &arbolEstadisticas);

            // 5. Volver a la pantalla inicial del menu principal
            estadoActualDeJuego = PANTALLA_INICIAL;
            break;

        case ESTADISTICAS:
            system("cls");
            mostrarPantallaEstadisticas();
            estadoActualDeJuego = PANTALLA_INICIAL;
            break;

        case SALIR:
            printf("\n¡Gracias por utilizar el simulador de puerto!\n");
            break;
        }
    }
    liberarArbol(&arbolEstadisticas);

    return TODO_OK;
}
