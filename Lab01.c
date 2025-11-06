//*********************************************************
//Alejandro Beltrán Huertas
//Sistemas operativos
//Laboratorio openMP
//05/11/2025
//Lab01
//Introduccion openMP 
//Programa básico que imprime un mensaje "Hello World" desde varios hilos.
//con el Objetivo de verificar el funcionamiento de la librería OpenMP y la creación de hilos paralelos.
//*********************************************************

#include <omp.h>     // Interfaz principal de OpenMP esta permite usar funciones y directivas de paralelismo.
#include <stdio.h>   
#include <stdlib.h>  

int main(int argc, char *argv[]) {  // Función principal del programa
    // Imprime el número máximo de hilos disponibles que OpenMP puede usar
    printf("OpenMP ejecutando con %d hilos\n", omp_get_max_threads());

    // Es la directiva que indica al compilador que ejecute el siguiente bloque en paralelo
    #pragma omp parallel
    {
        // Cada hilo que se crea ejecuta este bloque de código de manera concurrente
        // omp_get_thread_num() devuelve el ID único del hilo actual iniciando en 0
        printf("Hello World desde el thread %d\n", omp_get_thread_num());
    }

    // Finaliza la ejecución del programa
    return 0;
}