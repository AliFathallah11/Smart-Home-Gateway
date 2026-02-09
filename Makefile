# Variables
CC = gcc
CFLAGS = -Wall 

# Cible par défaut (all)
all: 
    echo "bonjour" 

# Règle pour nettoyer le projet
clean:
	rm -f *.o monprog
