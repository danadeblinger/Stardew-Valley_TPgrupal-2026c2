# 🌾 Documentación técnica - Stardew Valley

## Introducción

Este documento describe la arquitectura, el diseño y los protocolos de comunicación del proyecto, con el objetivo de facilitar su comprensión, mantenimiento y extensión por parte de otros desarrolladores.

El proyecto consiste en un juego multijugador desarrollado en C++ bajo una arquitectura **Cliente - Servidor**. Los jugadores se conectan mediante sockets a un servidor que controla las partidas (tanto individiuales como multijugador) a través de un protocolo propio:

* **Servidor:** Concentra  la lógica de negocio, controla el avance del tiempo, la simulacion de todas las entidades, el manejo de salas/partidas simultaneas y la persistencia en disco.
* **Cliente:** Se encarga de la interfaz gráfica (lobby y juego), la captura de acciones del usuario para enviarlas al servidor y la representación visual del estado enviado por el servidor. 

A lo largo de este documento se detallan:

1. La **arquitectura general** y la comunicación entre hilos de cliente y servidor.
2. El **diseño interno del servidor** (gestión del lobby, *game loop* y lógica del juego).
3. El **diseño interno del cliente** (manejo de eventos y renderizado).
4. El **protocolo de comunicación** y el **formato de archivos** de mapas y guardado de partidas.


## 1. Arquitectura General del Sistema

Tanto el cliente como el servidor utilizan **multithreading** para atender múltiples jugadores, correr partidas en paralelo y mantener fluida la interfaz gráfica sin que la red bloquee el juego. La comunicación entre los distintos hilos se coordina mediante **monitores** y **colas de mensajes**.

![Arquitectura General e Hilos Cliente-Servidor](documentacion/img/arquitectura_hilos.jpeg)

### Flujo de Comunicación entre Cliente y Servidor

* **Lado del Cliente (`Cliente`):**
  * **Hilo Principal:** Administra la ventana y el ciclo de pantallas (`Pantalla`, implementadas con Qt para los menús de lobby y SDL2pp para el juego). En la fase de lobby envía un pedido y espera la respuesta inmediata del servidor mediante `ServicioLobby`; durante la partida lee los mensajes acumulados en `mensajes_recibidos` (`Queue<MensajeServidor>`), actualiza la vista y encola las acciones del usuario en `acciones_a_enviar` (`Queue<AccionCliente>`).
  * **Hilo Emisor (`Emisor`):** Extrae acciones de `acciones_a_enviar` y las serializa hacia el servidor usando `ProtocoloCliente`.
  * **Hilo Receptor (`Receptor`):** Escucha los mensajes enviados por el servidor a través de `ProtocoloCliente` y los deposita en `mensajes_recibidos` para que el hilo principal los procese en el siguiente frame.

* **Lado del Servidor:**
  * **Hilo Aceptador (`Aceptador`):** Escucha nuevas conexiones entrantes y crea un `ClientHandler` por cada cliente que se conecta.
  * **Hilos por Cliente (`ClientHandler` y `Emisor`):**
    * **Hilo Receptor (`ClientHandler`):** Durante la fase de lobby (`atender_lobby`) recibe cada pedido (`crear`, `unirse`, `retomar`, `listar`), consulta a `MonitorLobby` y devuelve la respuesta al cliente. Una vez que el jugador entra a una partida (`jugar`), lanza su hilo `Emisor` y pasa a leer acciones del juego para encolarlas en `cola_comandos` (`Queue<ComandoPtr>`) de la `Sala`.
    * **Hilo Emisor (`Emisor`):** Consume los mensajes de su `ColaActualizacion` (`Queue<MensajeServidor>`) y los envía por red al cliente mediante `ProtocoloServidor`.
  * **Hilo `GameLoop` (uno por `Partida`):** Ejecuta la simulación en tiempo real de forma aislada. En cada ciclo extrae los comandos pendientes de `cola_comandos`, actualiza el estado de la partida y publica los resultados y snapshots hacia la `ColaActualizacion` de cada jugador conectado.


## 2. Diseño Interno del Servidor

### 2.1. Gestión de Concurrencia, Lobby y Partidas

El manejo de conexiones, salas y partidas simultáneas en el servidor se apoya en cuatro partes:

* **`MonitorLobby`:** Es el punto de entrada cuando un cliente se conecta y busca jugar. Usa un `std::mutex` para sincronizar el acceso al listado de partidas activas, los códigos de invitación y el guardado/carga de partidas en disco, garantizando que dos jugadores no creen o tomen la misma partida al mismo tiempo.
* **`Sala` y el uso del patrón *Command*:** `Sala` conecta los hilos de red (`ClientHandler`) con el hilo de simulación (`GameLoop`). Cuando llega una acción de un cliente (`encolar_accion`), `Sala` la convierte en un objeto `Comando` y la encola en `cola_comandos`. Así, el `GameLoop` simplemente saca comandos y llama a `ejecutar(juego)` sin acoplarse a cada tipo de mensaje.
* **Manejo de colas y locks en `Sala`:** `Sala` protege con un `std::mutex` el mapa de jugadores conectados (`colas_jugadores`), pero realiza el `push` a `cola_comandos` fuera del *lock* para evitar que una operación bloqueante sobre la cola mantenga tomado el *mutex* de la sala.
* **Envío confiable y envío descartable:**
  * Los eventos importantes (chat, inventario, cambios de mapa, notificaciones) se envían con `enviar_confiable()`: si la cola de salida de un jugador se llena, se asume que dejó de responder y se lo desconecta para no frenar al resto.
  * Los *snapshots* periódicos usan `enviar_descartable_a()`: si la cola está llena, el snapshot se descarta porque en el siguiente *tick* se enviará una foto más nueva.

#### Diagrama de Clases: Concurrencia, Lobby y Partida
![Concurrencia, lobby y partidas](documentacion/img/flujo_server.png)


#### Diagrama de Secuencia: Comunicación entre Threads
El diagrama a continuación muestra el recorrido de una acción desde que es recibida por el hilo del cliente hasta que el `GameLoop` la ejecuta y transmite los cambios:

![Comunicacion entre hilos en partida](documentacion/img/comunicacion_threads.png)


### 2.2. Modelado del juego

## 3. Diseño Interno del Cliente

El cliente funciona como una interfaz gráfica que alterna entre distintas vistas (Pantalla) y delega la comunicación por red en los hilos Emisor y Receptor

### 3.1. Gestión de Pantallas y Comunicación con el Lobby (`ServicioLobby`)

Para combinar menús tradicionales en el lobby (Qt) con renderizado en tiempo real durante la partida (SDL2pp), **`Cliente`** actúa como coordinador  de las vistas y de la red:

* **Interfaz `ServicioLobby`:** `Cliente` hereda e implementa `ServicioLobby`. Las pantallas del lobby (`PantallaQT`) reciben una referencia a esta interfaz, permitiéndoles crear, listar, unirse o retomar partidas de forma limpia.
* **Flujo entre Pantallas (`Pantalla`):** `Cliente` administra la vista activa mediante `pantallaActual` (`std::unique_ptr<Pantalla>`) y alterna entre ellas con `cambiar_pantalla()`:
  * **Fase de Lobby (`PantallaQT`):** Presenta los menús de Qt (`PantallaTitulo`, `PantallaCargarPartida`, `PantallaUnirseAPartida`, etc.) y resuelve cada solicitud al servidor mediante `pedir_al_lobby()`.
  * **Fase de Juego (`PantallaJuego`):** Al iniciar una partida (`comenzar_partida()`), `Cliente` crea las colas de mensajes (`mensajes_recibidos` y `acciones_a_enviar`), lanza los hilos `Receptor` y `Emisor`, y ejecuta `bucle_principal()`:
    1. **Actualización del estado:** Lee los mensajes recibidos desde el servidor (`obtener_mensajes()`) y aplica los cambios en pantalla.
    2. **Captura de entrada:** Traduce las acciones de teclado y mouse en eventos `AccionCliente` y los encola con `enviar_accion()`.
    3. **Renderizado:** Dibuja el mapa, las entidades, la interfaz HUD y reproduce el audio correspondiente.

### 3.2. Diagrama de Clases del Cliente

![Arquitectura Cliente](documentacion/img/arquitectura_cliente.png)


## 4. Protocolo de Comunicación y archivos de configuración

### 4.1. Protocolo Binario

La comunicación entre el cliente y el servidor utiliza un **protocolo binario propio**, implementado en `ProtocoloCliente` y `ProtocoloServidor`.

#### Estructura de los Paquetes
* **Números enteros y decimales:** Los valores de más de un byte (`uint16_t`, `uint32_t`) se convierten a orden de red (Big-Endian) usando las funciones estándar htons/htonl al enviar y ntohs/ntohl al recibir,
* **Textos (*Strings*):** Primero se envían 2 bytes indicando el largo del texto y luego los caracteres correspondientes.
* **Código de operación (*Opcode*):** Cada paquete empieza con **1 byte** que indica qué tipo de mensaje es y cómo debe leerse el resto de los datos:
  * **Cliente → Servidor (`OpcodeCS`):** Pedidos de lobby (`CREAR_PARTIDA`, `UNIRSE_PARTIDA`, `RETOMAR_PARTIDA`, `LISTAR_PARTIDAS`), movimiento (`MOVER`, `DETENER_MOVIMIENTO`), defensa (`DEFENDER`, `DETENER_DEFENSA`), interacción (`INTERACTUAR`, `USAR_OBJETO`), gestión de cofres (`DEPOSITAR_COFRE`, `RETIRAR_COFRE`), comercio (`COMPRAR_NPC`, `VENDER_NPC`, `CONSULTAR_CATALOGO`), centro comunitario, chat, regalos, sueño y comandos de cheats (`CHEAT`).
  * **Servidor → Cliente (`OpcodeSC`):** Respuestas de lobby (`PARTIDA_CREADA`, `UNION_EXITOSA`, `LISTA_PARTIDAS`, `ERROR_LOBBY`), carga inicial de mapa (`CAMBIO_MAPA`, `JUGADOR_CREADO`), eventos especificos (`OBJETO_AGREGADO`, `OBJETO_ACTUALIZADO`, `OBJETO_ELIMINADO`, `TERRENO_ACTUALIZADO`, `ACCION_REALIZADA`, `INVENTARIO_ACTUALIZADO`, `CHAT`, `NOTIFICACION`, `FIN_DIA`) y el estado periódico por *tick* (`SNAPSHOT`).

#### Diagrama de Secuencia: Conexión, Lobby e Inicio de Partida

![Protocolo comunicacion: lobby e inicio de partida](documentacion/img/protocolo_comunicacion.png)

### 4.2. Formato de Archivos

Toda la configuración, definición de mapas y guardado de partidas del proyecto utiliza archivos de texto en formato **`.toml`**:

#### 1. Configuración y Catálogo del Juego 
Al iniciar el servidor, se cargan desde disco los parámetros que definen las reglas y el balanceo del juego.

* **Parámetros Generales (`ConfiguracionJuego`):** Define la duración de cada jornada en el juego, los atributos iniciales del personaje (vida máxima, energía, velocidad de desplazamiento y alcance de interacción), las estadísticas de combate de cada tipo de enemigo (vida, daño, velocidad, rango de visión y enfriamiento de ataque) y el comportamiento de las trampas de mazmorra (tiempos de activación e inactividad).
* **Catálogo de Objetos (`RegistroObjetos`):** Define cada `TipoObjeto` disponible en el juego mediante su id numérico, nombre, categoría (`HERRAMIENTA`, `SEMILLA`, `PRODUCTO_GRANJA`, `MINERAL`, `DECORATIVO`, `ANIMAL`), precio base de compra/venta y si puede ser regalado a otros jugadores.


#### 2. Definición de  Mapas 
Cada mapa del mundo (granja, pueblo, interior de la cabaña, centro comunitario y caverna) se describe en un archivo `.toml` independiente dentro del directorio de mapas. Al arrancar, `GestorMapas` recorre dicho directorio y utiliza `LectorMapa` junto con `CatalogoTiles` para construir las instancias de `Mapa` en memoria.

Cada archivo de mapa se organiza en las siguientes secciones:

* **Metadatos y Dimensiones:** Nombre único del mapa, ancho y alto expresados en cantidad de *tiles*.
* **Capas del Mapa y Colisiones:** Cuatro arreglos de enteros (`suelo`, `suelo_detalles`, `decoracion` y `techos`) que definen las capas visuales de cada celda, sumadas a una lista de hitboxes de colisión (`colisiones_decoracion`). A partir de `CatalogoTiles`, el servidor determina que tiles bloquean el paso, cuáles pueden cavarse con la pala y en cuáles se puede sembrar.
* **Portales de Transición:** Lista de zonas rectangulares  que conectan mapas entre sí. Cada portal especifica su área de activación, el nombre del mapa destino y las coordenadas exactas   de aparición del jugador al cruzarlo 
* **Puntos de Aparición (*Spawns*):** Ubicaciones iniciales de los elementos del mapa: puntos de entrada de jugadores, posiciones de NPCs comerciantes, camas disponibles en la cabaña, muebles de los sets del Centro Comunitario, enemigos, trampas, cofres y minerales.


#### 3. Persistencia de Partidas Guardadas 
Las partidas guardadas son archivos dinámicos administrados por `GestorPersistencia`. Para evitar leer y parsear todas las partidas completas cada vez que un usuario abre el menú de carga de partida o ingresa un código de invitación, la persistencia se separa en **dos archivos `.toml`**:

* **Archivo Índice (`indice.toml`):**
  Registra la información básica de todas las partidas guardadas. Guarda un contador (`proximo_id`) para asignar IDs únicos y una lista (`[[partidas]]`) con los datos principales de cada partida (`id`, `nombre`, `duenio`, `max_jugadores`, `codigo` y los nombres de sus `jugadores`). Así, el servidor puede listar partidas o buscar por código sin tener que abrir los archivos completos de cada partida.

* **Archivos de Partida (`partida_<id>.toml`):**
  Cada partida posee su propio archivo identificado por su `id`, donde `guardar_partida()` y `cargar_partida()` serializan la estructura `DataPartida` completa:
  * **Metadata de la Partida:** `id`, `nombre`, `duenio`, `dia_actual`, `max_jugadores` y `codigo` (si es multiplayer).
  * **Progreso de los Jugadores (`[[jugadores]]`):** Se guarda por cada jugador participante su `nombre`, último `mapa` visitado, posición `(x, y)`, `vida`, `energia`, `oro` y un arreglo `[[jugadores.inventario]]` (con `objeto`, `cantidad` y `calidad` de cada casillero ocupado).
  * **Estado del Centro Comunitario (`[[sets_comunitarios]]`):** Se identifica cada set por un id  y se guarda los `progresos` acumulados.
  * **Cambios en los Mapas Persistentes (`[[mapas]]`):** Solo se guardan las modificaciones realizadas en los mapas persistentes (`GRANJA` e `INTERIOR_CABANA`):
    * *Terreno modificado (`tiles_modificados`):* Coordenadas `(x_tile, y_tile)`, `id_suelo` y estado `plantable`.
    * *Cultivos activos (`cultivos`):* Posición `(x, y)`, `fruto`, días de crecimiento (`dias_crecimiento`, `dias_actuales`), estado de riego (`riegos_requeridos`, `riegos_hoy`, `salto_riego_ayer`, `dias_retraso_riego`) y tiempos acumulados.
    * *Animales (`animales`):* Posición `(x, y)`, `tipo` de especie, `dias_sin_producir`, `producto_listo` y `aviso_pendiente`.
    * *Cofres y Camas (`cofres` y `camas`):* Posición, `duenio`, inventario almacenado en cada cofre y coordenadas de despertar (`despertar_x`, `despertar_y`) de cada cama.
    * *Decoraciones e item en el suelo (`decoraciones` e `items_suelo`):* Tipo, cantidad y coordenadas `(x, y)` de muebles colocados y objetos tirados sin recoger.
