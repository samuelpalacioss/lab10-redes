/*
 * ============================================================================
 * Actividad 5.1 - Servidor TCP
 * ============================================================================
 * Este programa crea un servidor que:
 * 1. Espera que un cliente se conecte
 * 2. Recibe UN mensaje del cliente
 * 3. Responde al cliente
 * 4. Se desconecta
 * ============================================================================
 */

// Cabeceras necesarias para programacion de sockets
#include <stdio.h>          
#include <stdlib.h>         
#include <unistd.h>         
#include <string.h>         
#include <sys/types.h>      
#include <sys/socket.h>     
#include <netinet/in.h>     
#include <netdb.h>          

// Constantes del programa
#define PORT 8080           // Puerto donde el servidor escuchara conexiones
#define BUFFER_SIZE 256     // Size del buffer para mensajes

/**
 * Funcion de manejo de errores
 * Imprime el mensaje de error y termina el programa
 */
void error(const char *msg) {
    perror(msg);            // Imprime el mensaje de error con detalles del sistema
    exit(1);                // Termina el programa con codigo de error
}

int main() {
    
    // --- Declaracion de variables ---
    int sockfd;             // Descriptor del socket del SERVIDOR (para escuchar)
    int newsockfd;          // Descriptor del socket del CLIENTE conectado (para comunicar)
    socklen_t clilen;       // Size de la estructura de direccion del cliente
    char buffer[BUFFER_SIZE]; // Buffer para almacenar mensajes
    struct sockaddr_in serv_addr;  // Estructura con la direccion del SERVIDOR
    struct sockaddr_in cli_addr;   // Estructura con la direccion del CLIENTE
    int n;                  // Numero de bytes leidos/escritos


    // --- Crear el socket ---

    // socket(familia, tipo, protocolo)
    // - AF_INET: Usar protocolo IPv4
    // - SOCK_STREAM: Conexion orientada (TCP)
    // - 0: Protocolo por defecto para TCP/IP

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR al abrir el socket");
    }
    printf("[1] Socket creado exitosamente (descriptor: %d)\n", sockfd);


    // --- Configurar la direccion del servidor ---

    // Limpiar la estructura para que no haya data basura
    bzero((char *) &serv_addr, sizeof(serv_addr));

    // Configurar los campos de la estructura:
    serv_addr.sin_family = AF_INET;              // Familia de direcciones: IPv4
    serv_addr.sin_addr.s_addr = INADDR_ANY;      // Aceptar conexiones desde cualquier IP
    serv_addr.sin_port = htons(PORT);            // Puerto en formato network byte order para el socket

    printf("[2] Direccion del servidor configurada (Puerto: %d)\n", PORT);

    // --- Asociar el socket con el puerto ---

    // bind() asocia el socket con una direccion IP y puerto especificos
    // Esto "reserva" el puerto 8080 para nuestro servidor

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR en bind");
    }
    printf("[3] Socket asociado al puerto %d\n", PORT);

    // --- Escuchar conexiones entrantes ---

    // listen() hace que el socket comience a escuchar conexiones entrantes
    // listen(socket, backlog)
    // - socket: Descriptor del socket
    // - backlog: Maximo de conexiones en cola (5 en este caso)

    listen(sockfd, 5); // Escuchar conexiones entrantes
    printf("[4] Servidor escuchando en el puerto %d...\n", PORT); 
    printf("    Esperando que un cliente se conecte...\n");

    // --- Aceptar una conexion de un cliente ---

    // accept() se bloquea hasta que un cliente se conecte
    // Cuando un cliente se conecta, retorna un nuevo socket (newsockfd)
    // para comunicarse con ese cliente especifico

    clilen = sizeof(cli_addr); 
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen); // Aceptar una conexion de un cliente
    if (newsockfd < 0) { 
        error("ERROR en accept");
    }

    printf("\n[5] Cliente conectado! (nuevo socket: %d)\n", newsockfd);

    // --- Recibir mensaje del cliente ---

    // Limpiar el buffer antes de usarlo
    bzero(buffer, BUFFER_SIZE);

    // read() lee datos del socket y los guarda en el buffer
    // Retorna el numero de bytes leidos
    n = read(newsockfd, buffer, BUFFER_SIZE - 1); // Leer mensaje del cliente
    if (n < 0) {
        error("ERROR al leer del socket");
    }

    printf("[6] Mensaje recibido del cliente (%d bytes): %s\n", n, buffer);

    // --- Enviar respuesta al cliente ---

    const char *respuesta = "Mensaje recibido correctamente por el servidor";

    // write() envia datos a traves del socket
    // Retorna el numero de bytes enviados
    n = write(newsockfd, respuesta, strlen(respuesta)); // Enviar respuesta al cliente
    if (n < 0) {
        error("ERROR al escribir en el socket");
    }

    printf("[7] Respuesta enviada al cliente (%d bytes)\n", n);

    // --- Cerrar conexiones ---

    close(newsockfd);       // Cerrar el socket del cliente
    close(sockfd);          // Cerrar el socket del servidor

    printf("[8] Conexiones cerradas. Servidor terminado.\n");

    return 0;
}
