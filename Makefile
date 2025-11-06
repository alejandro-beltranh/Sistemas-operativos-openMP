GCC = gcc #el compilador
FLAGS = -fopenmp -lm # Bandera de paralelismo y librería matemática.

PROGRAMAS = lab01 lab02 lab03 lab04 lab05 lab06  # Lista de ejecutables.

all: $(PROGRAMAS)   # Regla que compila todos los laboratorios.

lab01:
	$(GCC) Lab01.c -o lab01 $(FLAGS)

lab02:
	$(GCC) Lab02.c -o lab02 $(FLAGS)

lab03:
	$(GCC) Lab03.c -o lab03 $(FLAGS)

lab04:
	$(GCC) Lab04.c -o lab04 $(FLAGS)

lab05:
	$(GCC) Lab05.c -o lab05 $(FLAGS)

lab06:
	$(GCC) Lab06.c -o lab06 $(FLAGS)

clean:
	rm -f $(PROGRAMAS)
