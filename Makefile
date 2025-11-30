# Makefile para compilar los programas de socket del laboratorio

CC = gcc
CFLAGS = -Wall -g
LDFLAGS = -pthread

# Actividad 5.1
PROG1_SERVER = server
PROG1_CLIENT = client

# Actividad 5.2
PROG2_SERVER = server2
PROG2_CLIENT = client2

all: actividad1 actividad2

# Actividad 5.1 - Cliente-Servidor basico
actividad1: $(PROG1_SERVER) $(PROG1_CLIENT)

$(PROG1_SERVER): server.c
	$(CC) $(CFLAGS) -o $(PROG1_SERVER) server.c

$(PROG1_CLIENT): client.c
	$(CC) $(CFLAGS) -o $(PROG1_CLIENT) client.c

# Actividad 5.2 - Servidor multi-cliente
actividad2: $(PROG2_SERVER) $(PROG2_CLIENT)

$(PROG2_SERVER): server2.c
	$(CC) $(CFLAGS) -o $(PROG2_SERVER) server2.c $(LDFLAGS)

$(PROG2_CLIENT): client2.c
	$(CC) $(CFLAGS) -o $(PROG2_CLIENT) client2.c

# Limpiar archivos compilados
clean:
	rm -f $(PROG1_SERVER) $(PROG1_CLIENT) $(PROG2_SERVER) $(PROG2_CLIENT)

# Ayuda
help:
	@echo "Comandos disponibles:"
	@echo "  make all        - Compila todas las actividades"
	@echo "  make actividad1 - Compila solo la actividad 5.1"
	@echo "  make actividad2 - Compila solo la actividad 5.2"
	@echo "  make clean      - Elimina los ejecutables"
	@echo ""
	@echo "Actividad 5.1 (Cliente-Servidor basico):"
	@echo "  Terminal 1: ./server"
	@echo "  Terminal 2: ./client localhost"
	@echo ""
	@echo "Actividad 5.2 (Multi-cliente con menu):"
	@echo "  Terminal 1: ./server2"
	@echo "  Terminal 2: ./client2 localhost"
	@echo "  Terminal 3: ./client2 localhost (segundo cliente)"

.PHONY: all actividad1 actividad2 clean help
