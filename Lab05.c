//*********************************************************
//Alejandro Beltrán Huertas
//Sistemas operativos
//Laboratorio open MP
//05/11/2025
//Lab05
//Paralelización con reducción
//Calcula una sumatoria usando OpenMP y aplica la cláusula reduction(+:sum) para combinar resultados.
//Con el objetivo de implementar paralelismo eficiente en una operación acumulativa y evitar condiciones de carrera.
//*********************************************************

#include <stdio.h>   
#include <stdlib.h>  
#include <time.h>    // interfaz para el manejo del tiempo 
#include <omp.h>     // interfaz de OpenMP
#include <math.h>    // interfaz matemática

#define MIN(x, y) (((x) < (y)) ? (x) : (y))  //compara y devuelve el mínimo entre dos valores .

// Función que calcula una parte de la sumatoria.
// Recibe un entero i y realiza un cálculo acumulativo de senos.
double f(int i) {
    int j, start = i * (i + 1) / 2, finish = start + i;  // Calcula los límites del ciclo interno.
    double return_val = 0;   // Es una variable para acumular la suma parcial.

    // Ciclo que suma los valores del seno entre 'start' y 'finish'.
    for (j = start; j < finish; j++)
        return_val += sin(j);

    return return_val;  // Devuelve la suma calculada para ese valor de i.
}

int main(int argc, char *argv[]) {  

    // verifica que al compilarlo se pase un parametro 
    if (argc != 2) {
        printf("Error\n\tUso correcto: ./ejecutable numHilos\n");
        return -1;  // retorna error si no se pasa el parametro correcto.
    }

    
    int numHilos = atoi(argv[1]);     // Convierte el parametro recibido en número entero.
    omp_set_num_threads(numHilos);    // Fija el número de hilos que va a usar OpenMP.

    double sum = 0.0;  // Variable acumuladora donde se guardará el resultado total.
    int i, n = 30000;  // 'n' define el número total de iteraciones del ciclo.

    // Imprime la cantidad de hilos que se va a usar para el procesamiento paralelo.
    printf("OpenMP ejecutando con %d hilos\n", numHilos);

    // Región paralela, todos los hilos ejecutan el siguiente bloque de código.
    #pragma omp parallel
    {
        int threads = omp_get_num_threads();  // Obtiene cuántos hilos están activos en esta región.

        // La sección master es ejecutada solo por el hilo principal.
        #pragma omp master
        printf("Número de hilos detectados: %d\n", threads);

        // Reducción: cada hilo calcula una parte de la sumatoria y OpenMP combina los resultados.
        #pragma omp for reduction(+:sum)
        for (i = 0; i <= n; i++) {
            sum += f(i);  // Cada hilo ejecuta la función f(i) y acumula su resultado en 'sum'.
        }
    }

    // Imprime la sumatoria final calculada por todos los hilos.
    printf("La sumatoria es: %.2f\n", sum);

    // Fin del programa principal.
    return 0;
}
