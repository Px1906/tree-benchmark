CC = gcc
CFLAGS = -Wall -Wextra -O2

main: main.c avl.c avl.h rb.c rb.h
	$(CC) $(CFLAGS) main.c avl.c rb.c -o main

run: main
	./main

relatorio:
	python3 docs/gerar_apendice_ia.py
	cd docs && latexmk -pdf relatorio.tex

clean:
	rm -f main

.PHONY: run relatorio clean
