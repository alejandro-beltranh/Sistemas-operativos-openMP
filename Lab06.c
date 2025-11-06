//*********************************************************
//Alejandro Beltrán Huertas
//Sistemas operativos
//Laboratorio open MP
//05/11/2025
//Lab06
//Medición de tiempo en OpenMP
//Es una version extendida del Lab05 añadiendo medición del tiempo total de ejecución con omp_get_wtime().
//Para evaluar el rendimiento y el speedup del código al variar el número de hilos.
//*********************************************************



#include <stdio.h>   
#include <stdlib.h>  
#include <time.h>    
#include <omp.h>     // Librería principal de OpenMP
#include <math.h>    // Librería matemática

#define MIN(x, y) (((x) < (y)) ? (x) : (y))  // comapra dos variables para obtener el mínimo entre dos valores.

// Función que calcula una parte de la sumatoria.
// Para un valor dado de i, acumula el resultado de aplicar sin() en un rango de valores.
double f(int i) {
    int j, start = i * (i + 1) / 2, finish = start + i;  // Calcula los límites del bucle interno.
    double return_val = 0;  // Variable para acumular la suma parcial.

    // Ciclo que acumula los valores del seno desde 'start' hasta 'finish'.
    for (j = start; j < finish; j++)
        return_val += sin(j);

    return return_val;  // retorna la suma parcial.
}

int main(int argc, char *argv[]) {  

    // Verificación los parametros que solo sea uno
    if (argc != 2) {
        printf("Error\n\tUso correcto: ./ejecutable numHilos\n");
        return -1;  // Si no se pasa el parametro, se muestra un error y el programa termina.
    }

    
    int numHilos = atoi(argv[1]);  // Convierte el parametro a número entero.
    omp_set_num_threads(numHilos); // Establece cuántos hilos usará OpenMP en las regiones paralelas.

    double sum = 0.0;  // Se declara una variable acumuladora que guarda la suma total.
    int i, n = 30000;  // 'n' define cuántas veces se repetirá el ciclo for.

    // imprime cuántos hilos se usarán.
    printf("OpenMP ejecutando con %d hilos\n", numHilos);

    // Inicio del cronómetro
    double t_inicio = omp_get_wtime();

    // Región paralela: todos los hilos ejecutan este bloque de código.
    #pragma omp parallel
    {
        int threads = omp_get_num_threads();  // Obtiene cuántos hilos están activos en esta región.

        // La sección master solo la ejecuta el hilo principal.
        #pragma omp master
        printf("Número de hilos detectados: %d\n", threads);

        // cada hilo realiza una parte de la sumatoria y OpenMP combina los resultados automáticamente.
        #pragma omp for reduction(+:sum)
        for (i = 0; i <= n; i++) {
            sum += f(i);  // Cada hilo calcula f(i) para sus iteraciones y acumula en su copia local de 'sum'.
        }
    }

    //  Se obtiene el tiempo actual después de finalizar el cálculo.
    double t_fin = omp_get_wtime();

    // Calcula el tiempo total restando inicio y fin.
    double tiempo_total = t_fin - t_inicio;

    // Imprime el resultado final de la suma calculada.
    printf("La sumatoria es: %.2f\n", sum);

    // Imprime el tiempo total que tardó el programa en ejecutarse.
    printf("Tiempo total de ejecución: %.6f segundos\n", tiempo_total);

    // Finaliza
    return 0;
}
