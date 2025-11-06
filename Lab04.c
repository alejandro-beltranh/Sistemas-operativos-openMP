//*********************************************************
//Alejandro Beltrán Huertas
//Sistemas operativos
//Laboratorio open MP
//05/11/2025
//Lab04
//Declaración de variables privadas en OpenMP
//Paraleliza un ciclo for haciendo privadas todas las variables dentro de la región.
//Se observa cómo el uso de variables privadas evita conflictos de acceso compartido.
//*********************************************************



#include <omp.h>     // Interfaz de OpenMP esta permite usar directivas y funciones para paralelizar código.
#include <stdio.h>   
#include <stdlib.h> 

int main() {  
    int i;                 // Variable de control para el bucle for.
    const int N = 1000;    // Constante que indica la cantidad de iteraciones del bucle.
    int a = 50;            // Variable entera inicializada con valor 50.
    int b = 0;             // Variable entera inicializada en 0.

    // Directiva de OpenMP que paraleliza el bucle for.
    // Cada hilo va a ejecutar un subconjunto de las iteraciones.
    // 'private(i)', 'private(a)' y 'private(b)' indican que cada hilo tiene su propia copia
    #pragma omp parallel for private(i) private(a) private(b)
    for (i = 0; i < N; i++) {   // Bucle que se repite N veces 
        b = a + i;              // Cada hilo calcula el valor de b usando su copia privada de a y i.
    }

    // Imprime los valores finales de las variables a y b.
    // 'a' mantiene su valor original, mientras que 'b' no cambia globalmente
    // ya que su copia fue privada en cada hilo (por eso puede quedar en 0 o sin cambio).
    printf("a = %d b = %d (Se espera a=50 b=1049)\n", a, b);

    // Fin del programa.
    return 0;
}
