/*
 * ============================================================================
 * Actividad 5.2 - Servidor TCP Multi-cliente
 * ============================================================================
 * Este programa crea un servidor que:
 * 1. Acepta multiples clientes simultaneamente usando threads
 * 2. Maneja cada cliente en un thread separado
 * 3. Responde a mensajes normales con echo
 * 4. Procesa solicitudes de escaneo de carpeta
 * 5. Permite desconexion controlada
 * ============================================================================
 */

// Cabeceras necesarias para programacion de sockets y threads
#include <stdio.h>          
#include <stdlib.h>         
#include <unistd.h>         
#include <string.h>         
#include <sys/types.h>      
#include <sys/socket.h>     
#include <netinet/in.h>     
#include <netdb.h>          
#include <pthread.h>        // Para manejo de threads

// Constantes del programa
#define PORT 8080           // Puerto donde el servidor escuchara conexiones
#define BUFFER_SIZE 1024    // Size del buffer para mensajes
#define MAX_CLIENTS 10      // Maximo numero de clientes simultaneos

// Variables globales para control de clientes
int client_count = 0;                           // Contador de clientes conectados
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; // Mutex para proteger client_count

/**
 * Funcion de manejo de errores
 * Imprime el mensaje de error y termina el programa
 */
void error(const char *msg) {
    perror(msg);            // Imprime el mensaje de error con detalles del sistema
    exit(1);                // Termina el programa con codigo de error
}

/**
 * Estructura para pasar datos al thread
 * Contiene la informacion necesaria para manejar un cliente
 */
typedef struct {
    int socket;             // Descriptor del socket del cliente
    int client_id;          // Identificador unico del cliente
} client_data_t;

/**
 * Funcion para manejar cada cliente en un thread separado
 * Recibe mensajes del cliente y responde segun el tipo de mensaje
 * @param arg Puntero a client_data_t con la informacion del cliente
 * @return NULL cuando el thread termina
 */
void *handle_client(void *arg) {
    // Extraer datos del cliente desde el argumento
    client_data_t *data = (client_data_t *)arg;
    int newsockfd = data->socket;   // Descriptor del socket del cliente
    int client_id = data->client_id; // Identificador unico del cliente
    char buffer[BUFFER_SIZE];        // Buffer para almacenar mensajes
    int n;                           // Numero de bytes leidos/escritos

    printf("Cliente %d conectado!\n", client_id);

    // Bucle principal para recibir mensajes del cliente
    while (1) {
        // Limpiar el buffer antes de usarlo
        bzero(buffer, BUFFER_SIZE);

        // read() lee datos del socket y los guarda en el buffer
        // Retorna el numero de bytes leidos, 0 si se cierra la conexion, -1 si hay error
        n = read(newsockfd, buffer, BUFFER_SIZE - 1);

        // Si n <= 0, el cliente se desconecto o hubo un error
        if (n <= 0) {
            printf("Cliente %d desconectado\n", client_id);
            break;
        }

        // --- Verificar si el mensaje es de desconexion ---

        // strncmp() compara los primeros 10 caracteres del buffer con "DISCONNECT"
        if (strncmp(buffer, "DISCONNECT", 10) == 0) {
            printf("Cliente %d se desconecto del servidor\n", client_id);
            const char *msg = "Desconectado del servidor";
            // Enviar confirmacion de desconexion
            write(newsockfd, msg, strlen(msg));
            break;
        }

        // --- Verificar si es un mensaje de escaneo de carpeta ---

        // strstr() busca la cadena "Escanear Carpeta" en el buffer
        if (strstr(buffer, "Escanear Carpeta") != NULL) {
            printf("Cliente %d - Iniciando escaneo de carpeta\n", client_id);
            printf("Cliente %d - %s\n", client_id, buffer);

            // Extraer el numero de archivos del mensaje
            // El formato es: "numero---Escanear Carpeta"
            int num_archivos;
            sscanf(buffer, "%d", &num_archivos);

            // Recibir la lista de archivos uno por uno
            for (int i = 0; i < num_archivos; i++) {
                bzero(buffer, BUFFER_SIZE);
                n = read(newsockfd, buffer, BUFFER_SIZE - 1);
                if (n > 0) {
                    printf("Cliente %d - Archivo %d: %s", client_id, i + 1, buffer);
                }
            }

            // Enviar respuesta de confirmacion al cliente
            char response[BUFFER_SIZE];
            snprintf(response, BUFFER_SIZE, "Escaneo completado: %d archivos recibidos", num_archivos);
            write(newsockfd, response, strlen(response));
            
        } else {
            // --- Mensaje normal: enviar echo al cliente ---

            printf("Cliente %d - Mensaje: %s", client_id, buffer);

            // Enviar el mismo mensaje de vuelta con prefijo "Eco del servidor: "
            char response[BUFFER_SIZE];
            snprintf(response, BUFFER_SIZE, "Eco del servidor: %s", buffer);
            n = write(newsockfd, response, strlen(response));

            if (n < 0) {
                error("ERROR al escribir en el socket");
            }
        }
    }

    // --- Limpiar recursos del cliente ---

    close(newsockfd);       // Cerrar el socket del cliente
    free(data);             // Liberar la memoria de la estructura de datos

    // Decrementar el contador de clientes de forma segura (con mutex)
    pthread_mutex_lock(&mutex);
    client_count--;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    
    // --- Declaracion de variables ---
    int sockfd;             // Descriptor del socket del SERVIDOR (para escuchar)
    int newsockfd;          // Descriptor del socket del CLIENTE conectado (para comunicar)
    socklen_t clilen;       // Size de la estructura de direccion del cliente
    struct sockaddr_in serv_addr;  // Estructura con la direccion del SERVIDOR
    struct sockaddr_in cli_addr;   // Estructura con la direccion del CLIENTE
    pthread_t thread_id;    // Identificador del thread para cada cliente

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

    // --- Permitir reutilizar el puerto inmediatamente ---

    // setsockopt() permite reutilizar el puerto sin esperar el TIME_WAIT
    // Esto es util para desarrollo y pruebas
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        error("ERROR en setsockopt");
    }

    // --- Configurar la direccion del servidor ---

    // Limpiar la estructura para que no haya data basura
    bzero((char *) &serv_addr, sizeof(serv_addr));

    // Configurar los campos de la estructura:
    serv_addr.sin_family = AF_INET;              // Familia de direcciones: IPv4
    serv_addr.sin_addr.s_addr = INADDR_ANY;      // Aceptar conexiones desde cualquier IP
    serv_addr.sin_port = htons(PORT);            // Puerto en formato network byte order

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
    // - backlog: Maximo de conexiones en cola (MAX_CLIENTS en este caso)

    listen(sockfd, MAX_CLIENTS);
    printf("[4] Servidor escuchando en el puerto %d...\n", PORT);
    printf("    Esperando conexiones de clientes...\n\n");

    clilen = sizeof(cli_addr);

    // --- Bucle infinito para aceptar multiples clientes ---

    // Este bucle permite que el servidor acepte multiples clientes
    // Cada cliente se maneja en un thread separado
    while (1) {
        // --- Aceptar una conexion de un cliente ---

        // accept() se bloquea hasta que un cliente se conecte
        // Cuando un cliente se conecta, retorna un nuevo socket (newsockfd)
        // para comunicarse con ese cliente especifico

        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            error("ERROR en accept");
        }

        // Incrementar el contador de clientes de forma segura (con mutex)
        pthread_mutex_lock(&mutex);
        client_count++;
        int current_client = client_count;
        pthread_mutex_unlock(&mutex);

        printf("[5] Cliente %d conectado! (nuevo socket: %d)\n", current_client, newsockfd);

        // --- Crear estructura de datos para el thread ---

        // Asignar memoria para la estructura que se pasara al thread
        client_data_t *data = malloc(sizeof(client_data_t));
        data->socket = newsockfd;        // Guardar el descriptor del socket
        data->client_id = current_client; // Asignar ID unico al cliente

        // --- Crear un thread para manejar el cliente ---

        // pthread_create() crea un nuevo thread que ejecutara handle_client()
        // El thread maneja al cliente de forma independiente
        if (pthread_create(&thread_id, NULL, handle_client, (void *)data) < 0) {
            error("ERROR al crear el thread");
        }

        // Desvincular el thread para que se limpie automaticamente cuando termine
        // Esto evita que el thread quede como "zombie"
        pthread_detach(thread_id);
    }

    // Nota: Este codigo nunca se ejecuta debido al bucle infinito
    // pero se incluye por completitud
    close(sockfd);
    return 0;
}
