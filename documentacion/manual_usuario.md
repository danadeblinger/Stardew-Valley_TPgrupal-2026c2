# 🌾 Manual de Usuario - Stardew Valley


**Objetivo del juego:** completar los **5 sets comunitarios** (*Cultivos, Metales, Animales, Pelea y Dinero*). Para lograrlo, se debe administrar la granja, criar animales, extraer minerales y derrotar enemigos en la caverna, y comerciar con los habitantes del pueblo. **El juego terminará cuando se completen todos los sets del centro comunitario.**


## Índice
1. [Instalación 💻](#instalación-)
2. [Ejecutar el juego 🎮](#ejecutar-el-juego-)
   * [Iniciar el Servidor](#iniciar-el-servidor)
   * [Iniciar el Cliente](#iniciar-el-cliente)
3. [Guía de jugabilidad 🕹️](#guia-de-jugabilidad-)
   * [Controles básicos ](#controles-basicos-)
   * [Granja y cultivos ](#granja-y-cultivos-)
   * [Animales de granja ](#animales-de-granja-)
   * [Cavernas, minería y combate ](#cavernas-minería-y-combate-)
   * [Comerciantes (NPCs) ](#comerciantes-npcs-)
   * [Centro Comunitario y progreso ](#centro-comunitario-y-progreso-)
   * [Decoración y cofres ](#decoración-y-cofres-)
   * [Interacción Multijugador (Chat y Regalos) ](#interacción-multijugador-chat-y-regalos-)
   * [Ciclo del día ](#ciclo-del-día-)
   * [Cheats](#cheats-)

## Instalación 💻

El proyecto está desarrollado para **Linux (Ubuntu 24.04 LTS)**.

El repositorio cuenta con un **instalador automático**, implementado mediante un `Makefile`, que instala las dependencias necesarias, compila el proyecto, ejecuta los tests unitarios y deja listo el juego para ejecutar.

1. Abrir una terminal en la carpeta raíz del proyecto.
2. Ejecutar el instalador:

   ```bash
   make install
   ```

3. Una vez finalizado el proceso, los ejecutables y los archivos necesarios quedan instalados en sus respectivos directorios y el juego estará listo para ejecutarse.

## Ejecutar el juego 🎮

Para iniciar el juego es necesario ejecutar primero el servidor y luego el cliente, utilizando dos terminales diferentes.

### Iniciar el servidor

1. Abrir una terminal.
2. Ejecutar el siguiente comando:

   ```bash
   ~/.local/bin/taller_server 8080
   ```

El servidor quedará en funcionamiento esperando conexiones de los clientes.

### Iniciar el cliente

1. Abrir una segunda terminal.
2. Ejecutar:

   ```bash
   ~/.local/bin/taller_client localhost 8080
   ```

El cliente se conectará al servidor local utilizando el puerto `8080`.

Una vez establecida la conexión, se mostrará el menú principal del juego.

## Menú principal

Desde el menú principal, el usuario puede acceder a las siguientes opciones:

- **Nueva partida:** permite crear una partida y configurar el personaje y el mundo.
- **Cargar partida:** permite buscar y retomar una partida existente.
- **Unirse por código:** permite ingresar el código de invitación para unirse a una partida.
- **Salir:** cierra el juego.

![Menú principal](img/inicio.png)

## Nueva partida

Al seleccionar esta opción, el usuario puede configurar su personaje y los datos necesarios para crear una nueva partida.

![Crear partida](img/crear_partida.png)

## Cargar partida

Esta opción permite buscar partidas existentes y seleccionar una para continuar jugando.

![Cargar partida](img/cargar_partida.png)

## Unirse por código

Permite ingresar los datos del personaje y el código de invitación para incorporarse a una partida creada por otro jugador.

![Unirse por código](img/unirse.png)

## Dentro del juego

Una vez iniciada o retomada una partida, se muestra el mundo del juego, donde el usuario puede controlar a su personaje e interactuar con los distintos elementos disponibles.

![Dentro del juego](img/dentro_del_juego.png)

## Cierre del juego

Para cerrar el cliente, utilizar el botón de salida disponible dentro del juego.

Para detener el servidor, ingresar la letra `q` en la terminal donde se encuentra ejecutándose.


## Guia de jugabilidad 🕹️ 

### Controles basicos 

| Acción | Control |
| :--- | :--- |
| **Moverse** | `W`, `A`, `S`, `D` |
| **Usar herramienta / Sembrar / Colocar objeto** | Click Izquierdo sobre el tile |
| **Interactuar (NPCs, Cofres, Camas, Cosechar, Animales)** | Click Derecho |
| **Seleccionar casillero del inventario** | Teclas `1` a `9`|
| **Defenderse (con Espada equipada)** | Click derecho |
| **Abrir Chat** | `T` |
| **Enviar mensaje en Chat** | `Enter` |
| **Ver mapa general del juego** | `M` |


---

### Granja y cultivos  

En la granja se puede preparar la tierra, sembrar y cosechar frutas y verduras siguiendo estos pasos:


1. **Conseguir semillas:** se pueden comprar semillas (*Frutilla, Cebolla de verdeo, Papa o Calabaza*) hablando con **Pierre** (ver sección [ Comerciantes (NPCs)](#-comerciantes-npcs) más abajo).
2. **Cavar la tierra:** se debe preparar previamente la tierra para poder sembrar un cultivo. Seleccionar la **Pala** en el inventario y hacer **Click Izquierdo** sobre la tierra para dejar el suelo listo.
3. **Sembrar:** seleccionar una **Semilla** y hacer **Click Izquierdo** sobre tierra ya lista.
4. **Regar:** para que los cultivos crezcan, seleccionar la **Regadera** y hacer **Click Izquierdo** sobre el cultivo cada día. Regarlo permite que avance de etapa de crecimiento al pasar los días y mejora su **calidad** (*Base, Bueno, Excelente, Increíble, Perfecta*).
5. **Cosechar:** una vez que el cultivo haya crecido por completo, hacer **Click Derecho** sobre él para recolectarlo y guardarlo en el inventario con la calidad obtenida. Luego se puede vender a **Pierre** o donarla en el [Centro Comunitario ](#-centro-comunitario-y-progreso).

<p align="center">
  <img src="gifs/cultivos.gif" width="500" alt="Granja y cultivos">
</p>

> Es recomendable regar todos los días los cultivos para mejorar la calidad de la cosecha.


### Animales de granja

En la granja se pueden criar vacas y gallinas para obtener productos diarios:

1. **Comprar o vender animales:** hablar con **Marnie** (ver sección [Comerciantes (NPCs)](#comerciantes-npcs) más abajo) para adquirir **Vacas** o **Gallinas**, que se incorporan directamente al corral de la granja hasta alcanzar la capacidad máxima permitida, o vender animales ya existentes a cambio de oro.
2. **Cuidar y recolectar:** acercarse a cada animal y hacer **Click Derecho** sobre él para cuidarlo y recolectar **Leche** (en el caso de las vacas) o **Huevos** (en el caso de las gallinas). Los productos pasan al inventario y luego pueden venderse o entregarse en el [Centro Comunitario](#centro-comunitario-y-progreso).

<p align="center">
  <img src="gifs/vaca.gif" width="400" alt="Recolección de leche">
  <img src="gifs/gallina.gif" width="400" alt="Recolección de huevos">
</p>

---

### Cavernas, minería y combate

La caverna permite explorar distintos niveles para extraer minerales y enfrentarse a enemigos:

* **Minería:** equipar el **Pico** y hacer **Click Izquierdo** sobre los minerales de roca para extraer **Carbón**, **Lapislázuli**, **Plata** y **Oro** (que luego pueden venderse a **Clint** o donarse en el Centro Comunitario).
* **Combate:** equipar la **Espada** para atacar enemigos con **Click Izquierdo** y cubrirse de sus ataques manteniendo **Click Derecho**.
* **Avance de niveles:** al encontrar y pisar la escalera se asciende al siguiente nivel de la caverna, con enemigos más fuertes y mejores recompensas. Si todos los jugadores salen de la caverna, el progreso de niveles se reinicia.
* **Cofres de mazmorra:** hacer **Click Derecho** sobre los cofres distribuidos en los niveles para obtener botín adicional.

<p align="center">
  <img src="gifs/picar.gif" width="500" alt="Minería en la caverna">
  <img src="gifs/enemigo.gif" width="500" alt="Combate contra enemigos">
</p>

---

### Comerciantes (NPCs)

<p align="center">
  <img src="img/npcs.png" width="850" alt="Npcs del mercado">
</p>

Para interactuar con un comerciante, acercarse a él y hacer **Click Derecho** sobre el personaje. El comerciante saludará por chat y habilitará los comandos correspondientes según su rubro:

| Comerciante | Especialidad |
| :--- | :--- |
| **Pierre** | Vende semillas de cultivos y compra productos cosechados de la granja. |
| **Clint** | Compra minerales extraídos de la caverna (*Carbón, Lapislázuli, Plata, Oro*). |
| **Marnie** | Vende y compra animales de granja (*Vacas y Gallinas*) y productos animales. |
| **Robin** | Vende muebles y objetos decorativos (su catálogo rota diariamente). |

#### Comandos de comercio :
* `/consultar_catalogo` — Muestra los ítems disponibles en el día y sus precios.
* `/comprar <nombre_item> <cantidad>` — Compra la cantidad indicada.
* `/vender <nombre_item> <cantidad>` — Vende ítems del inventario al comerciante.

<p align="center">
  <img src="gifs/comprar.gif" width="600" alt="Comercio con NPCs">
</p>

---

### Centro Comunitario y progreso

En el **Centro Comunitario** hay distintas salas con muebles dedicados a completar los **Sets Comunitarios**:

* **Sets disponibles:** *Cultivos*, *Metales*, *Animales*, *Pelea* (se completa derrotando enemigos en la caverna) y *Dinero*.
* **Cómo participar:**
  1. Acercarse al mueble de una sala y hacer **Click Derecho** sobre él.
  2. Abrir el chat (`T`) y ejecutar `/consultar_set` para ver qué ítems o monedas faltan entregar.
  3. Ejecutar `/agregar <nombre_item> <cantidad>` para donar desde el inventario (o `/agregar Monedas <cantidad>` en el set de Dinero).
* **Recompensas:** al completar cada set, **todos los jugadores** reciben premios o mejoras permanentes (semillas, oro, animales, aumento de vida y energía máxima, o descuentos y venta doble en el mercado al día siguiente). **El juego terminará cuando se completen todos los sets del centro comunitario.**

<p align="center">
  <img src="gifs/centro.gif" width="600" alt="Centro Comunitario">
</p>

---

### Decoración y cofres

* **Colocar objetos:** tanto en la **granja** como dentro de la **cabaña**, seleccionar cualquier decoración (*flores, pinos, estatuas, barriles*) o un **Cofre** en la barra rápida y hacer **Click Izquierdo** en el lugar deseado.
* **Cuadros:** los cuadros solo pueden colgarse en las **paredes interiores de la cabaña**.
* **Cofres:** hacer **Click Derecho** sobre un cofre colocado para depositar o retirar ítems.

<p align="center">
  <img src="gifs/decoracion.gif" width="600" alt="Decoración de la granja">
</p>

---

### Interacción Multijugador (Chat y Regalos)

* **Chat público:** presionar `T`, escribir el mensaje y presionar `Enter` para enviarlo a todos los jugadores conectados.
* **Chat privado:** escribir `@<nombre_jugador> <mensaje>` para enviar un mensaje privado a un jugador específico.
* **Ofrecer regalos:** acercarse a otro jugador, seleccionar en la barra rápida el ítem que se desea regalar (las herramientas no pueden regalarse) y hacer **Click Izquierdo** sobre el otro jugador. El destinatario recibirá una notificación para aceptar o rechazar el regalo.

<p align="center">
  <img src="gifs/chat.gif" width="600" alt="Chat multijugador">
</p>

---

### Ciclo del día

* **Duración del día:** el reloj avanza durante la partida hasta las **2:00 AM**.
* **Dormir:** antes de las 2:00 AM, se puede hacer **Click Derecho** sobre la **cama** dentro de la cabaña para acostarse a dormir. Si todos los jugadores están durmiendo o inconscientes, el día finaliza anticipadamente.
* **Nuevo día y guardado:** al terminar el día, todos los jugadores despiertan en la cabaña con su energía y vida recuperadas, avanzan los cultivos y animales, y **la partida se guarda automáticamente**.

---

### Cheats

Para facilitar pruebas y demostraciones, se pueden ejecutar los siguientes comandos desde el chat (`T`):

* `/cheat agregar <oro|vida|energia> <cantidad>`
* `/cheat quitar <oro|vida|energia> <cantidad>`
* `/cheat completar <dia|nivel_mazmorra|todos_los_sets|set_pelea|set_minerales|set_cultivos|set_animales|set_dinero>`
* `/cheat cuidar <granja_cultivos|granja_animales>`