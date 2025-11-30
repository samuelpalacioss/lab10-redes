/*
 * ============================================================================
 * Actividad 5.2 - Cliente TCP con Menu Interactivo
 * ============================================================================
 * Este programa crea un cliente que:
 * 1. Se conecta a un servidor
 * 2. Muestra un menu interactivo con opciones
 * 3. Puede enviar mensajes al servidor
 * 4. Puede escanear una carpeta y enviar la lista de archivos
 * 5. Puede desconectarse del servidor
 * ============================================================================
 */

// Cabeceras necesarias para programacion de sockets y manejo de directorios
#include <stdio.h>          
#include <stdlib.h>         
#include <unistd.h>         
#include <string.h>         
#include <sys/types.h>      
#include <sys/socket.h>     
#include <netinet/in.h>     
#include <netdb.h>          
#include <dirent.h>         // Para operaciones con directorios

// Constantes del programa
#define PORT 8080           // Puerto donde el servidor escuchara conexiones
#define BUFFER_SIZE 1024    // Size del buffer para mensajes

/**
 * Funcion de manejo de errores
 * Imprime el mensaje de error y termina el programa
 */
void error(const char *msg) {
    perror(msg);            // Imprime el mensaje de error con detalles del sistema
    exit(1);                // Termina el programa con codigo de error
}

/**
 * Funcion para mostrar el menu principal al usuario
 * Imprime las opciones disponibles en pantalla
 */
void mostrar_menu() {
    printf("\n=== MENU PRINCIPAL ===\n");
    printf("1. Enviar mensaje\n");
    printf("2. Escanear carpeta\n");
    printf("3. Desconectar del servidor\n");
    printf("Seleccione una opcion: ");
    fflush(stdout);  // Asegurar que el menú se muestre inmediatamente
}

/**
 * Funcion para enviar un mensaje al servidor
 * Solicita un mensaje al usuario, lo envia al servidor y muestra la respuesta
 * @param sockfd Descriptor del socket conectado al servidor
 */
void enviar_mensaje(int sockfd) {
    char buffer[BUFFER_SIZE]; // Buffer para almacenar el mensaje
    int n;                     // Numero de bytes leidos/escritos

    printf("\nIngrese el mensaje a enviar: ");
    
    // Limpiar el buffer de entrada para eliminar caracteres residuales
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    // fgets() lee una linea desde stdin (teclado) y la guarda en el buffer
    fgets(buffer, BUFFER_SIZE - 1, stdin);

    // --- Enviar mensaje al servidor ---

    // write() envia datos a traves del socket
    // Retorna el numero de bytes enviados
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        error("ERROR al escribir en el socket");
    }

    printf("Mensaje enviado al servidor\n");

    // --- Recibir respuesta del servidor ---

    // Limpiar el buffer antes de usarlo
    bzero(buffer, BUFFER_SIZE);

    // read() lee datos del socket y los guarda en el buffer
    // Retorna el numero de bytes leidos
    n = read(sockfd, buffer, BUFFER_SIZE - 1);
    if (n < 0) {
        error("ERROR al leer del socket");
    }

    printf("Respuesta del servidor: %s\n", buffer);
}

/**
 * Funcion para escanear la carpeta actual y enviar la lista al servidor
 * Abre el directorio actual, cuenta los archivos y los envia uno por uno
 * @param sockfd Descriptor del socket conectado al servidor
 */
void escanear_carpeta(int sockfd) {
    DIR *dir;                    // Puntero al directorio abierto
    struct dirent *entry;        // Estructura con informacion de cada entrada
    char buffer[BUFFER_SIZE];    // Buffer para almacenar mensajes
    int file_count = 0;          // Contador de archivos encontrados
    char *files[100];            // Array para almacenar nombres de archivos
    int n;                       // Numero de bytes leidos/escritos

    // --- Abrir el directorio actual ---

    // opendir() abre el directorio especificado (en este caso "." = directorio actual)
    dir = opendir(".");
    if (dir == NULL) {
        perror("ERROR al abrir el directorio");
        return;
    }

    printf("\nEscaneando carpeta actual...\n");

    // --- Contar archivos y almacenar nombres ---

    // readdir() lee cada entrada del directorio
    // Retorna NULL cuando no hay mas entradas
    while ((entry = readdir(dir)) != NULL) {
        // Ignorar las entradas "." y ".." (directorio actual y padre)
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            // strdup() crea una copia del nombre del archivo en memoria dinamica
            files[file_count] = strdup(entry->d_name);
            file_count++;
            if (file_count >= 100) break;  // Limite de seguridad para evitar desbordamiento
        }
    }
    closedir(dir);  // Cerrar el directorio

    printf("Se encontraron %d archivos/carpetas\n", file_count);

    // --- Enviar mensaje inicial con la cantidad de archivos ---

    // Formato del mensaje: "numero---Escanear Carpeta"
    // El servidor usa esto para saber cuantos archivos recibir
    snprintf(buffer, BUFFER_SIZE, "%d---Escanear Carpeta", file_count);
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        error("ERROR al escribir en el socket");
    }

    // Pequeña pausa para asegurar que el servidor procese el mensaje inicial
    usleep(100000);  // 100ms

    // --- Enviar cada nombre de archivo al servidor ---

    printf("\nEnviando lista de archivos al servidor:\n");
    for (int i = 0; i < file_count; i++) {
        printf("  %d. %s\n", i + 1, files[i]);

        // Formatear el nombre del archivo con salto de linea
        snprintf(buffer, BUFFER_SIZE, "%s\n", files[i]);
        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            error("ERROR al escribir en el socket");
        }

        // Pequeña pausa entre envios para evitar saturar el socket
        usleep(50000);  // 50ms

        // Liberar la memoria asignada por strdup()
        free(files[i]);
    }

    // --- Recibir respuesta del servidor ---

    // Limpiar el buffer antes de usarlo
    bzero(buffer, BUFFER_SIZE);

    // read() lee datos del socket y los guarda en el buffer
    // Retorna el numero de bytes leidos
    n = read(sockfd, buffer, BUFFER_SIZE - 1);
    if (n < 0) {
        error("ERROR al leer del socket");
    }

    printf("\nRespuesta del servidor: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    
    // --- Declaracion de variables ---
    int sockfd;             // Descriptor del socket del CLIENTE
    int n;                   // Numero de bytes leidos/escritos
    struct sockaddr_in serv_addr;  // Estructura con la direccion del servidor
    struct hostent *server;         // Informacion del host (servidor)
    char buffer[BUFFER_SIZE]; // Buffer para almacenar mensajes
    int opcion;              // Opcion seleccionada por el usuario en el menu
    int conectado = 1;      // Flag para controlar el bucle principal

    // --- Verificar argumentos de linea de comandos ---

    // El programa necesita recibir el hostname del servidor como argumento
    // Ej: ./client2 localhost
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
    fflush(stdout);  // Asegurar que el mensaje se muestre inmediatamente

    // --- Conectar al servidor ---

    // connect() establece la conexion con el servidor
    // Se bloquea hasta que la conexion se establezca o falle
    printf("Intentando conectar al servidor...\n");
    fflush(stdout);  // Asegurar que el mensaje se muestre inmediatamente
    
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR al conectar");
    }
    printf("[4] Conectado al servidor exitosamente!\n\n");
    fflush(stdout);  // Asegurar que el mensaje se muestre inmediatamente

    // --- Bucle principal del menu ---

    // Este bucle muestra el menu y procesa las opciones del usuario
    // hasta que el usuario seleccione desconectarse
    while (conectado) {
        mostrar_menu();

        // Leer la opcion del usuario
        if (scanf("%d", &opcion) != 1) {
            printf("Opcion invalida\n");
            // Limpiar el buffer de entrada para eliminar caracteres residuales
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        // Procesar la opcion seleccionada
        switch (opcion) {
            case 1:
                // Opcion 1: Enviar un mensaje al servidor
                enviar_mensaje(sockfd);
                break;

            case 2:
                // Opcion 2: Escanear carpeta y enviar lista de archivos
                escanear_carpeta(sockfd);
                break;

            case 3:
                // Opcion 3: Desconectarse del servidor
                printf("\nDesconectando del servidor...\n");
                strcpy(buffer, "DISCONNECT");
                // Enviar comando de desconexion al servidor
                write(sockfd, buffer, strlen(buffer));

                // Leer confirmacion del servidor
                bzero(buffer, BUFFER_SIZE);
                read(sockfd, buffer, BUFFER_SIZE - 1);
                printf("%s\n", buffer);

                conectado = 0;  // Salir del bucle principal
                break;

            default:
                printf("Opcion invalida. Por favor seleccione 1, 2 o 3.\n");
                break;
        }
    }

    // --- Cerrar conexion ---

    close(sockfd);          // Cerrar el socket del cliente
    printf("[5] Conexion cerrada. Cliente terminado.\n");

    return 0;
}
