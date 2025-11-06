//*********************************************************
//Alejandro Beltrán Huertas
//Sistemas operativos
//Laboratorio open MP
//05/11/2025
//Lab02
//Configuración de hilos con OpenMP
//Permite establecer el número de hilos desde la terminal y muestra un mensaje por hilo.
//Con el objetivo de entender cómo pasar parámetros al programa y controlar la cantidad de hilos usados.
//*********************************************************



#include <stdio.h>   
#include <stdlib.h>  
#include <time.h>    
#include <omp.h>     // Interfaz principal de OpenMP esta habilita el uso de funciones y directivas de paralelismo.

int main(int argc, char *argv[]) {  

    
    // verifica que el programa reciba exactamente un parametro
    if (argc != 2) {
        // Si no se pasa el parametro correcto, se muestra un mensaje de error y se termina el programa
        printf("Error\n\tUso correcto: ./ejecutable numHilos\n");
        return -1;  // Devuelve un valor negativo indicando error
    }

    int numHilos = atoi(argv[1]);  // Convierte el aparametro recibido en un número entero
    omp_set_num_threads(numHilos); // Fija la cantidad de hilos que OpenMP usa en la región paralela

    int maxHilos = omp_get_max_threads(); // Obtiene el número máximo de hilos disponibles

    // Muestra un mensaje indicando cuántos hilos se ejecutarán en paralelo
    printf("OpenMP ejecutando en Cores (HiperThreading) con %d hilos\n", maxHilos);

    
    // Todo el código dentro del bloque se ejecutará simultáneamente por cada hilo creado
    #pragma omp parallel
    {
        int id = omp_get_thread_num(); // Obtiene el identificador único del hilo actual 
        // Cada hilo imprime su mensaje indicando cuál es su ID
        printf("Hola desde el hilo %d de %d\n", id, numHilos);
    }

    // Finaliza la ejecución del programa 
    return 0;
}
