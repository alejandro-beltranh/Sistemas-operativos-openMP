//*********************************************************
//Alejandro Beltrán Huertas
//Sistemas operativos
//Laboratorio open MP
//05/11/2025
//Lab03
//Variables privadas y compartidas en OpenMP
//Paraleliza un ciclo for con variables privadas, dejando una variable compartida.
//Para analizar el comportamiento de las variables compartidas y las condiciones de carrera.
//*********************************************************

#include <omp.h>     // Interfez de OpenMP para permitir el uso de directivas y funciones de programación paralela.
#include <stdio.h>   
#include <stdlib.h>  

int main() {  
    int i;                 //  se declara la variable de control para el bucle 'for'
    const int N = 1000;    // se declara la constante que define el número de iteraciones del ciclo
    int a = 50;            // se declara la variable 'a' inicializada con valor 50
    int b = 0;             // se declara la variable 'b' inicializada en 0

    // Directiva de OpenMP que paraleliza el bucle 'for'
    //la parte  private(i) y private(a) indican que cada hilo tendrá su propia copia de estas variables
    #pragma omp parallel for private(i) private(a)
    for (i = 0; i < N; i++) {   // Es el bucle que se ejecuta N veces en paralelo
        b = a + i;              // En cada iteración, cada hilo calcula un valor diferente de 'b'
    }  // Fin de la parte paralela

    // muestra en pantalla los valores finales de la variables
    printf("a = %d b = %d (Se espera a=50 b=1049)\n", a, b);

    return 0;   // Fin del programa
}
