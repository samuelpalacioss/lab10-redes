# Laboratorio 10 - Programación de Sockets

Este laboratorio implementa comunicación cliente-servidor usando la interfaz de sockets Berkeley en C.

### ¿Qué hace cada actividad?

**Actividad 5.1** - Comunicación Cliente-Servidor Simple
- Un servidor espera conexiones
- Un cliente se conecta y envía UN mensaje
- El servidor responde y ambos se desconectan
- **Concepto**: Entender lo básico de sockets TCP

**Actividad 5.2** - Servidor Multi-Cliente con Menú
- Un servidor acepta MÚLTIPLES clientes simultáneamente
- Cada cliente tiene un menú interactivo para elegir acciones
- Los clientes pueden enviar MÚLTIPLES mensajes sin desconectarse
- Incluye función especial para listar archivos de una carpeta
- **Concepto**: Servidor robusto con threads y comunicación continua

## Contenido

- **Actividad 5.1**: Cliente-Servidor básico (comunicación simple)
- **Actividad 5.2**: Servidor multi-cliente con menú interactivo

## Estructura de Archivos

```
lab-10/
├── server.c        # Servidor de la Actividad 5.1
├── client.c        # Cliente de la Actividad 5.1
├── server2.c       # Servidor multi-cliente de la Actividad 5.2
├── client2.c       # Cliente con menú de la Actividad 5.2
├── Makefile        # Archivo para compilar todos los programas
└── README.md       # Este archivo
```

## ⚡ Inicio

### Paso 1: Compilar todo
```bash
make all
```
**Output esperado:**
```
gcc -Wall -g -o server server.c
gcc -Wall -g -o client client.c
gcc -Wall -g -o server2 server2.c -pthread
gcc -Wall -g -o client2 client2.c
```

### Paso 2: Probar Actividad 5.1

**Abrir Terminal 1:**
```bash
./server
```
**Output esperado:**
```
Servidor escuchando en el puerto 8080...
```

**Abrir Terminal 2 (NUEVA terminal):**
```bash
./client localhost
```
**Output esperado:**
```
Conectado al servidor!
Ingrese el mensaje a enviar: _
```

**Escribir algo y presionar ENTER, por ejemplo:**
```
Hola mundo!
```

**Resultado en Terminal 2 (cliente):**
```
Mensaje enviado al servidor
Respuesta del servidor: Mensaje recibido correctamente por el servidor
```

**Resultado en Terminal 1 (servidor):**
```
Cliente conectado!
Mensaje recibido del cliente: Hola mundo!
Respuesta enviada al cliente
```

✅ **Actividad 5.1 completada!** Ambos programas terminan automáticamente.

---

### Paso 3: Probar Actividad 5.2

**Abrir Terminal 1:**
```bash
./server2
```
**Output esperado:**
```
Servidor escuchando en el puerto 8080...
Esperando conexiones de clientes...
```
*El servidor se queda esperando. Esto es NORMAL.*

**Abrir Terminal 2 (NUEVA terminal):**
```bash
./client2 localhost
```
**Output esperado:**
```
Conectado al servidor exitosamente!

=== MENU PRINCIPAL ===
1. Enviar mensaje
2. Escanear carpeta
3. Desconectar del servidor
Seleccione una opcion: _
```

**¿Qué hacer ahora? Prueba cada opción:**

#### Opción 1 - Enviar mensaje
```
Seleccione una opcion: 1
Ingrese el mensaje a enviar: Hola servidor!
```
**Verás en Terminal 2:**
```
Mensaje enviado al servidor
Respuesta del servidor: Eco del servidor: Hola servidor!
```
**Verás en Terminal 1 (servidor):**
```
Cliente 1 conectado!
Cliente 1 - Mensaje: Hola servidor!
```
*El menú se muestra de nuevo. Puedes seguir enviando mensajes.*

#### Opción 2 - Escanear carpeta
```
Seleccione una opcion: 2
```
**Verás en Terminal 2:**
```
Escaneando carpeta actual...
Se encontraron X archivos/carpetas

Enviando lista de archivos al servidor:
  1. server.c
  2. client.c
  3. server2.c
  4. client2.c
  5. Makefile
  ... (más archivos)

Respuesta del servidor: Escaneo completado: X archivos recibidos
```
**Verás en Terminal 1 (servidor):**
```
Cliente 1 - Iniciando escaneo de carpeta
Cliente 1 - 5---Escanear Carpeta
Cliente 1 - Archivo 1: server.c
Cliente 1 - Archivo 2: client.c
... (todos los archivos)
```

#### Opción 3 - Desconectar
```
Seleccione una opcion: 3
```
**Verás en Terminal 2:**
```
Desconectando del servidor...
Desconectado del servidor
Conexion cerrada.
```
**Verás en Terminal 1 (servidor):**
```
Cliente 1 solicito desconexion
Cliente 1 desconectado
```
*El servidor sigue corriendo esperando más clientes.*

---

### Paso 4 (OPCIONAL): Conectar múltiples clientes

**Con el server2 todavía corriendo en Terminal 1, abre Terminal 3:**
```bash
./client2 localhost
```
**Verás en Terminal 1:**
```
Cliente 2 conectado!
```

Ahora tienes 2 clientes conectados simultáneamente. Puedes enviar mensajes desde ambos y el servidor los manejará por separado.

✅ **Actividad 5.2 completada!**

---

## 📚 Compilación Detallada

### Compilar todas las actividades:
```bash
make all
```

### Compilar solo una actividad específica:
```bash
make actividad1    # Compila Actividad 5.1
make actividad2    # Compila Actividad 5.2
```

### Limpiar archivos compilados:
```bash
make clean
```

### Ver ayuda:
```bash
make help
```

## Detalles Técnicos

### Puerto utilizado
Ambas actividades utilizan el **puerto 8080**. 

### Protocolo
- **Familia**: AF_INET (IPv4)
- **Tipo**: SOCK_STREAM (TCP)
- **Puerto**: 8080

### Funciones de socket utilizadas
- `socket()`: Crear el socket
- `bind()`: Asociar socket con puerto (servidor)
- `listen()`: Esperar conexiones (servidor)
- `accept()`: Aceptar conexión entrante (servidor)
- `connect()`: Conectar al servidor (cliente)
- `read()`: Leer datos del socket
- `write()`: Escribir datos al socket
- `close()`: Cerrar conexión

### Bibliotecas utilizadas
```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <pthread.h>    // Solo para server2.c
#include <dirent.h>     // Solo para client2.c
```

## 🌐 Cómo Probar desde Otra Computadora (Actividad 5.2)

Esta sección explica cómo conectar un cliente desde una computadora diferente a la que está corriendo el servidor.

### Requisitos Previos
- Dos computadoras en la **misma red** (conectadas al mismo router/WiFi)
- El servidor debe estar compilado y listo en la Computadora A
- El cliente debe estar compilado y listo en la Computadora B
- El firewall de la Computadora A debe permitir conexiones en el puerto 8080

---

### Paso 1: Iniciar el Servidor (Computadora A)

**En la Computadora A (servidor):**

1. Compila el servidor si aún no lo has hecho:
```bash
make actividad2
```

2. Obtén la dirección IP de tu computadora:

**En Linux/WSL:**
```bash
ip addr show | grep "inet " | grep -v 127.0.0.1
```
O más simple:
```bash
hostname -I
```

**⚠️ IMPORTANTE para WSL2:**
Si estás usando WSL2, la IP que muestre WSL **NO** es accesible desde otras computadoras. 
Necesitas usar la IP de **Windows**, no la de WSL. Para obtenerla:

**En Windows (PowerShell):**
```powershell
ipconfig | findstr IPv4
```
Busca la IP que comience con `192.168.x.x` o `10.x.x.x` (NO uses `172.x.x.x` que es de WSL).

**En Windows (PowerShell):**
```powershell
ipconfig | findstr IPv4
```

**En macOS:**
```bash
ifconfig | grep "inet " | grep -v 127.0.0.1
```

Busca una dirección IP que comience con:
- `192.168.x.x` (red local común)
- `10.x.x.x` (otra red local)
- `172.16.x.x` a `172.31.x.x` (red local)

**Ejemplo de salida:**
```
192.168.1.100
```

3. **Importante:** Anota esta dirección IP. La necesitarás en el Paso 3.

4. Inicia el servidor:
```bash
./server2
```

Deberías ver:
```
[1] Socket creado exitosamente (descriptor: 3)
[2] Direccion del servidor configurada (Puerto: 8080)
[3] Socket asociado al puerto 8080
[4] Servidor escuchando en el puerto 8080...
    Esperando conexiones de clientes...
```

---

### Paso 2: Configurar el Firewall (Computadora A)

**El firewall puede bloquear la conexión.** Necesitas permitir el puerto 8080.

**En Linux (Ubuntu/Debian):**
```bash
sudo ufw allow 8080/tcp
sudo ufw status
```

**En Windows:**
1. Abre "Windows Defender Firewall"
2. Click en "Configuración avanzada"
3. Click en "Reglas de entrada" → "Nueva regla"
4. Selecciona "Puerto" → Siguiente
5. Selecciona "TCP" y escribe "8080" → Siguiente
6. Selecciona "Permitir la conexión" → Siguiente
7. Marca todas las opciones → Siguiente
8. Nombre: "Lab 10 Server" → Finalizar

**En macOS:**
El firewall generalmente no bloquea conexiones entrantes a menos que esté configurado explícitamente.

---

### Paso 3: Conectar el Cliente (Computadora B)

**En la Computadora B (cliente):**

1. Compila el cliente si aún no lo has hecho:
```bash
make actividad2
```

2. Ejecuta el cliente usando la dirección IP del servidor (del Paso 1):
```bash
./client2 <IP_DEL_SERVIDOR>
```

**Ejemplo (reemplaza con tu IP real):**
```bash
./client2 192.168.1.100
```

Si todo funciona, deberías ver:
```
Conectado al servidor exitosamente!

=== MENU PRINCIPAL ===
1. Enviar mensaje
2. Escanear carpeta
3. Desconectar del servidor
Seleccione una opcion: _
```

---

### Paso 4: Probar la Conexión

**Prueba enviando un mensaje:**

En la Computadora B (cliente), selecciona la opción 1:
```
Seleccione una opcion: 1
Ingrese el mensaje a enviar: Hola desde otra computadora!
```

**En la Computadora B verás:**
```
Mensaje enviado al servidor
Respuesta del servidor: Eco del servidor: Hola desde otra computadora!
```

**En la Computadora A (servidor) verás:**
```
[5] Cliente 1 conectado! (nuevo socket: 4)
Cliente 1 conectado!
Cliente 1 - Mensaje: Hola desde otra computadora!
```

✅ **¡Conexión exitosa!** Estás comunicándote entre dos computadoras.

---

### Solución de Problemas

#### Error: "Connection refused"
**Causa:** El servidor no está corriendo o el firewall está bloqueando.

**Soluciones:**
1. Verifica que el servidor esté corriendo en la Computadora A
2. Verifica que usaste la IP correcta
3. Revisa el firewall (Paso 2)
4. Intenta hacer ping desde B a A:
   ```bash
   ping 192.168.1.100
   ```
   Si el ping no funciona, hay un problema de red.

#### Error: "No route to host"
**Causa:** Las computadoras no están en la misma red.

**Soluciones:**
1. Asegúrate de que ambas computadoras estén conectadas al mismo WiFi/router
2. Verifica las IPs de ambas computadoras - deben estar en el mismo rango (ej: 192.168.1.x)

#### Error: "Network is unreachable"
**Causa:** Problema de configuración de red.

**Soluciones:**
1. Reinicia el router
2. Reconecta ambas computadoras al WiFi
3. Verifica que no estés usando una VPN que bloquee la red local

#### El cliente se conecta pero no recibe mensajes
**Causa:** Posible problema de buffer o firewall bidireccional.

**Soluciones:**
1. Verifica que el firewall en ambas computadoras permita tráfico en el puerto 8080
2. Intenta desactivar temporalmente el firewall para probar (solo en red confiable)

#### Problemas específicos con WSL2
**Causa:** WSL2 usa NAT, la IP de WSL no es accesible desde fuera.

**Soluciones:**
1. **Usa la IP de Windows, NO la de WSL:**
   - En PowerShell: `ipconfig | findstr IPv4`
   - Busca la IP que comience con `192.168.x.x` o `10.x.x.x`
   - NO uses IPs que comiencen con `172.x.x.x` (esas son de WSL)

2. **Configura el firewall de Windows (no ufw):**
   - Sigue las instrucciones del Paso 2 para Windows
   - El firewall de Windows es el que controla las conexiones entrantes
   - **IMPORTANTE:** Si el ping falla 100%, verifica que el firewall permita ICMP (ping)

3. **Si cambiaste de ethernet a WiFi, reinicia WSL:**
   ```powershell
   wsl --shutdown
   ```
   Luego vuelve a abrir WSL y reinicia el servidor.

4. **Configura Port Forwarding de Windows a WSL (si es necesario):**
   - Abre PowerShell como Administrador
   - Ejecuta (reemplaza `172.29.247.2` con la IP de tu WSL):
   ```powershell
   netsh interface portproxy add v4tov4 listenport=8080 listenaddress=0.0.0.0 connectport=8080 connectaddress=172.29.247.2
   ```
   - Para ver las reglas: `netsh interface portproxy show all`
   - Para eliminar: `netsh interface portproxy delete v4tov4 listenport=8080 listenaddress=0.0.0.0`

5. **Verifica que el servidor esté escuchando:**
   - En WSL, ejecuta `./server2` y verifica que veas: `[4] Servidor escuchando...`

6. **Prueba la conectividad:**
   - Desde Ubuntu: `ping 192.168.0.185` (usa la IP de Windows)
   - Si el ping falla 100%, sigue el diagnóstico detallado a continuación

#### Diagnóstico Detallado: Ping falla 100% desde Ubuntu a Windows

**Paso 1: Verifica que ambas máquinas estén en la misma red**

**En Windows (PowerShell):**
```powershell
ipconfig | findstr /C:"Adaptador" /C:"IPv4"
```
Anota la IP que comience con `192.168.x.x` o `10.x.x.x` (NO `172.x.x.x`)

**En Ubuntu:**
```bash
ip addr show | grep "inet " | grep -v 127.0.0.1
```
O:
```bash
hostname -I
```

**Verifica:** Ambas IPs deben estar en el mismo rango:
- Si Windows tiene `192.168.0.185`, Ubuntu debe tener `192.168.0.xxx`
- Si Windows tiene `10.x.x.x`, Ubuntu debe tener `10.x.x.x`
- Si están en rangos diferentes (ej: `192.168.0.x` vs `192.168.1.x`), NO están en la misma red

**Paso 2: Permite ICMP (ping) en el firewall de Windows**

1. Abre "Windows Defender Firewall" → "Configuración avanzada"
2. Click en "Reglas de entrada" → "Nueva regla"
3. Selecciona "Personalizada" → Siguiente
4. Protocolo: Selecciona "ICMPv4" → Siguiente
5. Acción: "Permitir la conexión" → Siguiente
6. Marca todas las opciones (Dominio, Privada, Pública) → Siguiente
7. Nombre: "Allow Ping" → Finalizar

**Paso 3: Verifica el perfil de red de Windows**

En PowerShell como Administrador:
```powershell
# Verifica el perfil de red (debe ser "Private" o "Domain", NO "Public")
Get-NetConnectionProfile

# Si es "Public", cámbialo a "Private":
Set-NetConnectionProfile -InterfaceAlias "Wi-Fi" -NetworkCategory Private
```

**Paso 4: Verifica que ambas máquinas vean el mismo router**

**En Windows:**
```powershell
ipconfig | findstr "Gateway"
```

**En Ubuntu:**
```bash
ip route | grep default
```

Ambas deben mostrar la misma IP de gateway (router). Si son diferentes, están en redes diferentes.

**Paso 5: Prueba desde Windows hacia Ubuntu**

**En Windows (PowerShell):**
```powershell
ping <IP_DE_UBUNTU>
```
Si esto funciona pero el ping inverso no, es un problema del firewall de Windows.

**Paso 6: Verifica que no haya VPN activa**

- Desactiva cualquier VPN en ambas máquinas
- Las VPNs pueden bloquear la comunicación en la red local

**Paso 7: Prueba temporalmente desactivar el firewall (solo para diagnóstico)**

1. Abre "Windows Defender Firewall"
2. Click en "Activar o desactivar Windows Defender Firewall"
3. Desactiva temporalmente el firewall para redes privadas
4. Prueba el ping desde Ubuntu
5. Si funciona, reactiva el firewall y configura las reglas correctamente

---

### Conectar Múltiples Clientes desde Diferentes Computadoras

Puedes conectar varios clientes desde diferentes computadoras simultáneamente:

**Computadora B:**
```bash
./client2 192.168.1.100
```

**Computadora C:**
```bash
./client2 192.168.1.100
```

**Computadora D:**
```bash
./client2 192.168.1.100
```

**En el servidor verás:**
```
Cliente 1 conectado!
Cliente 2 conectado!
Cliente 3 conectado!
```

Cada cliente puede enviar mensajes independientemente y el servidor los manejará en threads separados.

---

### Prueba Avanzada: Conectar desde Internet (Opcional)

Si quieres conectarte desde fuera de tu red local (ej: desde tu celular con datos móviles):

1. **Configura Port Forwarding en tu router:**
   - Accede a la configuración de tu router (generalmente `192.168.1.1` o `192.168.0.1`)
   - Busca "Port Forwarding" o "Virtual Server"
   - Crea una regla:
     - Puerto externo: 8080
     - Puerto interno: 8080
     - IP interna: La IP de la Computadora A (ej: 192.168.1.100)
     - Protocolo: TCP

2. **Obtén tu IP pública:**
```bash
curl ifconfig.me
```
O visita: https://www.whatismyip.com/

3. **Conecta desde fuera:**
```bash
./client2 <TU_IP_PUBLICA>
```

**⚠️ ADVERTENCIA:** Exponer servicios a Internet puede ser un riesgo de seguridad. Solo hazlo en redes confiables y para propósitos educativos. Cierra el port forwarding cuando termines.

---

## Notas Importantes

1. El servidor debe iniciarse **antes** que los clientes
2. Para conectar desde otra máquina, reemplaza `localhost` con la dirección IP del servidor
3. El buffer de datos está limitado a 1024 bytes en la Actividad 5.2
4. La Actividad 5.2 usa threads para manejar múltiples clientes simultáneamente
5. Los puertos menores a 1024 están reservados y requieren privilegios de root
