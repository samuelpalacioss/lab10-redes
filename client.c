/*
 * ============================================================================
 * Actividad 5.1 - Cliente TCP
 * ============================================================================
 * Este programa crea un cliente que:
 * 1. Se conecta a un servidor
 * 2. Envia UN mensaje al servidor
 * 3. Recibe la respuesta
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

int main(int argc, char *argv[]) {
    
    // --- Declaracion de variables ---
    int sockfd;             // Descriptor del socket del CLIENTE
    int n;                  // Numero de bytes leidos/escritos
    struct sockaddr_in serv_addr;  // Estructura con la direccion del servidor
    struct hostent *server;         // Informacion del host (servidor)
    char buffer[BUFFER_SIZE]; // Buffer para almacenar mensajes

    // --- Verificar argumentos de linea de comandos ---

    // El programa necesita recibir el hostname del servidor como argumento
    // Ej: ./client localhost
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <hostname>\n", argv[0]);
        exit(1);
    }

    // --- Crear el socket del cliente ---

    // socket(familia, tipo, protocolo)
    // - AF_INET: Usar protocolo IPv4
    // - SOCK_STREAM: Conexion orientada (TCP)
    // - 0: Protocolo por defecto para TCP/IP

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR al abrir el socket");
    }
    printf("[1] Socket creado exitosamente (descriptor: %d)\n", sockfd);

    // --- Obtener informacion del servidor ---

    // gethostbyname() convierte el hostname (ej: "localhost") a una IP
    // Retorna un puntero a una estructura hostent con la informacion del host
    server = gethostbyname(argv[1]);
    if (server == NULL) {
        fprintf(stderr, "ERROR, host no encontrado\n");
        exit(1);
    }
    printf("[2] Servidor encontrado: %s\n", argv[1]);

    // --- Configurar la direccion del servidor ---

    // Limpiar la estructura para que no haya data basura
    bzero((char *) &serv_addr, sizeof(serv_addr));

    // Configurar los campos de la estructura:
    serv_addr.sin_family = AF_INET;              // Familia de direcciones: IPv4
    // Copiar la direccion IP del servidor a la estructura
    bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    serv_addr.sin_port = htons(PORT);            // Puerto en formato network byte order

    printf("[3] Direccion del servidor configurada (Puerto: %d)\n", PORT);

    // --- Conectar al servidor ---

    // connect() establece la conexion con el servidor
    // Se bloquea hasta que la conexion se establezca o falle
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR al conectar");
    }
    printf("[4] Conectado al servidor en el puerto %d\n\n", PORT);

    // --- Solicitar mensaje al usuario ---

    printf("Ingrese el mensaje a enviar: ");
    // Limpiar el buffer antes de usarlo
    bzero(buffer, BUFFER_SIZE);
    // fgets() lee una linea desde stdin (teclado) y la guarda en el buffer
    fgets(buffer, BUFFER_SIZE - 1, stdin);

    // --- Enviar mensaje al servidor ---

    // write() envia datos a traves del socket
    // Retorna el numero de bytes enviados
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        error("ERROR al escribir en el socket");
    }
    printf("[5] Mensaje enviado al servidor (%d bytes)\n", n);

    // --- Recibir respuesta del servidor ---

    // Limpiar el buffer antes de usarlo
    bzero(buffer, BUFFER_SIZE);

    // read() lee datos del socket y los guarda en el buffer
    // Retorna el numero de bytes leidos
    n = read(sockfd, buffer, BUFFER_SIZE - 1);
    if (n < 0) {
        error("ERROR al leer del socket");
    }
    printf("[6] Respuesta del servidor (%d bytes): %s\n", n, buffer);

    // --- Cerrar conexion ---

    close(sockfd);          // Cerrar el socket del cliente

    printf("[7] Conexion cerrada. Cliente terminado.\n");

    return 0;
}
