# 🌾 Documentación técnica - Stardew Valley

## Introducción

Este documento describe la arquitectura, el diseño y los protocolos de comunicación del proyecto, con el objetivo de facilitar su comprensión, mantenimiento y extensión por parte de otros desarrolladores.

El proyecto consiste en un juego multijugador desarrollado en C++ bajo una arquitectura **Cliente - Servidor**. Los jugadores se conectan mediante sockets a un servidor que controla las partidas (tanto individuales como multijugador) a través de un protocolo propio:

* **Servidor:** Concentra la lógica de negocio, controla el avance del tiempo, la simulación de todas las entidades, el manejo de salas/partidas simultáneas y la persistencia en disco.
* **Cliente:** Se encarga de la interfaz gráfica (lobby y juego), la captura de acciones del usuario para enviarlas al servidor y la representación visual del estado enviado por el servidor.

A lo largo de este documento se detallan:

1. La **arquitectura general** y la comunicación entre hilos de cliente y servidor.
2. El **diseño interno del servidor** (gestión del lobby, *game loop* y lógica del juego).
3. El **diseño interno del cliente** (manejo de eventos y renderizado).
4. El **protocolo de comunicación** y el **formato de archivos** de mapas y guardado de partidas.


## 1. Arquitectura General del Sistema

Tanto el cliente como el servidor utilizan **multithreading** para atender múltiples jugadores, correr partidas en paralelo y mantener fluida la interfaz gráfica sin que la red bloquee el juego. La comunicación entre los distintos hilos se coordina mediante **monitores** y **colas de mensajes**.

![Arquitectura General e Hilos Cliente-Servidor](img/arquitectura_hilos.jpeg)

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
![Concurrencia, lobby y partidas](img/flujo_server.png)


#### Diagrama de Secuencia: Comunicación entre Threads
El diagrama a continuación muestra el recorrido de una acción desde que es recibida por el hilo del cliente hasta que el `GameLoop` la ejecuta y transmite los cambios:

![Comunicacion entre hilos en partida](img/comunicacion_threads.png)


### 2.2. Modelado del juego

El estado de la partida se organiza alrededor de `Juego` y `MundoMapa`, separando los pedidos a realizar de la partida de lo que ocurre físicamente dentro de los mapas:

* **`Juego`:** `Juego` recibe los comandos que saca el `GameLoop` de la cola y coordina el avance de la partida. Para no concentrar toda la lógica en una sola clase, delega las distintas áreas del juego en gestores:
  * **`GestorTiempo`:** Lleva el reloj interno de la partida, el cambio de días y los eventos relacionados al paso del tiempo.
  * **`GestorComercio`:** Resuelve las peticiones de compra y venta, validando precios, dinero disponible e inventario.
  * **`GestorRegalos`:** Maneja la entrega de ítems entre jugadores.
  * **`GestorCheats`:** Procesa los comandos especiales ingresados por chat (como sumar dinero, obtener ítems o avanzar el tiempo).
  * **`GestorCentroComunitario`:** Administra el progreso de los sets comunitarios y las recompensas asociadas.

* **`Mapa` y `MundoMapa`:** Cada zona del juego (granja, pueblo, caverna, interiores) tiene un `Mapa` que define su estructura: un vector de `Tile`, los puntos de aparición, los portales entre sectores y los *spawns* iniciales en los niveles de la caverna. Sobre esa base, `MundoMapa` administra lo que ocurre dinámicamente coordinando con sus gestores internos:
  * **`ObjetosMundo`:** Es el registro central de todo lo que se coloca o aparece en el mapa durante la partida (cultivos, minerales, trampas, ítems tirados en el suelo). Permite consultar qué objetos hay alrededor de una posición y verificar si una celda está bloqueada.
  * **`ObjetosFijos`:** Administra las estructuras y muebles estáticos del mapa (como camas, cofres de mazmorra o los sets del centro comunitario). A diferencia de los elementos de `ObjetosMundo`, estos no se consumen ni desaparecen al interactuar, pero sí ocupan espacio físico. Por eso `ObjetosFijos` guarda sus áreas de colisión dentro de `ObjetosMundo` para que todas las verificaciones de paso se resuelvan en un mismo lugar.
  * **`Npcs`:** Gestiona los personajes no jugables que habitan cada mapa, controlando su ubicación, sus diálogos o entregas y las interacciones que los jugadores pueden iniciar al acercarse a ellos.
  * **Persistencia del escenario:** Para guardar y retomar partidas, `MundoMapa` junta en `DataMapa` todo el progreso del escenario (tiles modificados, cultivos, animales, cofres, camas, ítems y decoraciones) y, a partir de esos datos, vuelve a armar el mapa al reanudar una partida.

* **Colisiones e interacciones:** Tanto el movimiento como el uso de herramientas trabajan con una hitbox. Antes de mover a un jugador, `MundoMapa` verifica si pisó un `Portal` para cambiar de escenario o subir de nivel en la caverna, y valida el desplazamiento mediante **`ColisionesMapa`**.

* **Uso de objetos e interacciones:** El cliente envía siempre `USAR_OBJETO` con un Click Izquierdo. En el servidor, `Juego::usar_objeto` decide:
  * Si el tile es un objetivo de interacción (y el ítem en mano no lo afecta específicamente), llama a `mundo->interactuar_con(...)` (NPCs, camas, cofres, cosecha, animales, etc.).
  * Si no, aplica el objeto del inventario (herramienta, semilla, decoración, etc.).
  El opcode `INTERACTUAR` existe en el protocolo pero el cliente actual no lo genera desde el mouse; la lógica de decisión está centralizada en el servidor.

#### Diagrama de Clases: Modelo del Juego

![Modelo del juego y MundoMapa](img/modelo_juego.png)

## 3. Diseño Interno del Cliente

El cliente funciona como una interfaz gráfica que alterna entre distintas vistas (`Pantalla`) y delega la comunicación por red en los hilos Emisor y Receptor.

### 3.1. Gestión de Pantallas y Comunicación con el Lobby (`ServicioLobby`)

Para combinar menús tradicionales en el lobby (Qt) con renderizado en tiempo real durante la partida (SDL2pp), **`Cliente`** actúa como coordinador de las vistas y de la red:

* **Interfaz `ServicioLobby`:** `Cliente` hereda e implementa `ServicioLobby`. Las pantallas del lobby (`PantallaQT`) reciben una referencia a esta interfaz, permitiéndoles crear, listar, unirse o retomar partidas de forma limpia.
* **Flujo entre Pantallas (`Pantalla`):** `Cliente` administra la vista activa mediante `pantallaActual` (`std::unique_ptr<Pantalla>`) y alterna entre ellas con `cambiar_pantalla()`:
  * **Fase de Lobby (`PantallaQT`):** Presenta los menús de Qt (`PantallaTitulo`, `PantallaCargarPartida`, `PantallaUnirseAPartida`, etc.) y resuelve cada solicitud al servidor mediante `pedir_al_lobby()`.
  * **Fase de Juego (`PantallaJuego`):** Al iniciar una partida (`comenzar_partida()`), `Cliente` crea las colas de mensajes (`mensajes_recibidos` y `acciones_a_enviar`), lanza los hilos `Receptor` y `Emisor`, y ejecuta `bucle_principal()`:
    1. **Actualización del estado:** Lee los mensajes recibidos desde el servidor (`obtener_mensajes()`) y aplica los cambios en pantalla.
    2. **Captura de entrada:** Traduce las acciones de teclado y mouse en eventos `AccionCliente` y los encola con `enviar_accion()`.
    3. **Renderizado:** Dibuja el mapa, las entidades, la interfaz HUD y reproduce el audio correspondiente.

### 3.2. Diagrama de Clases del Cliente

![Arquitectura Cliente](img/arquitectura_cliente.png)


## 4. Protocolo de Comunicación y archivos de configuración

### 4.1. Protocolo Binario

La comunicación entre el cliente y el servidor utiliza un **protocolo binario propio**, implementado en `ProtocoloCliente` y `ProtocoloServidor`.

#### Estructura de los Paquetes
* **Números enteros y decimales:** Los valores de más de un byte (`uint16_t`, `uint32_t`) se convierten a orden de red (Big-Endian) usando las funciones estándar `htons`/`htonl` al enviar y `ntohs`/`ntohl` al recibir.
* **Textos (*Strings*):** Primero se envían 2 bytes indicando el largo del texto y luego los caracteres correspondientes.
* **Código de operación (*Opcode*):** Cada paquete empieza con **1 byte** que indica qué tipo de mensaje es y cómo debe leerse el resto de los datos:

  * **Cliente → Servidor (`OpcodeCS`):**
    * Lobby: `CREAR_PARTIDA`, `UNIRSE`, `LISTAR`, `RETOMAR_PARTIDA`, `LISTAR_MUNDOS`
    * Movimiento: `INICIAR_MOVIMIENTO`, `DETENER_MOVIMIENTO`
    * Acciones de juego: `USAR_OBJETO`, `INTERACTUAR`, `INICIAR_DEFENSA`, `DETENER_DEFENSA`, `DORMIR`, `CONFIRMAR_FIN_DIA`
    * Cofres: `DEPOSITAR_EN_COFRE`, `RETIRAR_DE_COFRE`
    * Chat y regalos: `CHAT_PUBLICO`, `CHAT_PRIVADO`, `OFRECER_REGALO`, `RESPONDER_REGALO`
    * Comercio y centro: `CONSULTAR_CATALOGO`, `COMPRAR`, `VENDER`, `AGREGAR_AL_SET`, `CONSULTAR_SET`
    * Otros: `PEDIR_CODIGO_MULTIPLAYER`, `CHEAT`

  * **Servidor → Cliente (`OpcodeSC`):**
    * Lobby: `RESPUESTA_LOBBY`, `JUGADOR_CREADO`, `LISTA_PARTIDAS`, `LISTA_MUNDOS`, `CODIGO_MULTIPLAYER`
    * Estado del mundo: `MAPA_DATA`, `SNAPSHOT`, `CAMBIO_MAPA`, `INFO_JUGADOR`
    * Inventario y objetos: `INVENTARIO_ACTUALIZACION`, `INVENTARIO_COFRE`, `OBJETO_AGREGADO`, `OBJETO_ACTUALIZADO`, `OBJETO_ELIMINADO`, `TERRENO_ACTUALIZADO`
    * Eventos: `ACCION_REALIZADA`, `SANGRE`, `FIN_DIA`, `OFRECER_DORMIR`, `MENSAJE_CHAT`, `REGALO_RECIBIDO`, `RESULTADO_REGALO`, `NOTIFICACION`, `CATALOGO_NPC`, `JUEGO_COMPLETADO`

#### Diagrama de Secuencia: Conexión, Lobby e Inicio de Partida

![Protocolo comunicacion: lobby e inicio de partida](img/protocolo_comunicacion.png)

### 4.2. Formato de Archivos

Toda la configuración, definición de mapas y guardado de partidas del proyecto utiliza archivos de texto en formato **`.toml`**:

#### 1. Configuración y Catálogo del Juego
Para permitir ajustar el balanceo del juego, el servidor carga sus parámetros desde archivos de configuración al iniciar:

* **Parámetros Generales (`ConfiguracionJuego`):** Define la duración de cada jornada en el juego, los atributos iniciales del personaje (vida máxima, energía, velocidad de desplazamiento y alcance de interacción), las estadísticas de combate de cada tipo de enemigo (vida, daño, velocidad, rango de visión y cooldown), el comportamiento de las trampas de mazmorra (tiempos de activación e inactividad), los tiempos de crecimiento y riego de cada cultivo, la producción de los animales de granja y la resistencia de cada tipo de mineral.

* **Catálogo de Objetos (`RegistroObjetos`):** Define cada `TipoObjeto` disponible en el juego mediante su id numérico, nombre, categoría (`HERRAMIENTA`, `SEMILLA`, `PRODUCTO_GRANJA`, `MINERAL`, `DECORATIVO`, `ANIMAL`), precio base de compra/venta y si puede ser regalado a otros jugadores.

#### 2. Definición de Mapas
Cada mapa del mundo (granja, pueblo, interior de la cabaña, centro comunitario y caverna) se describe en un archivo `.toml` independiente dentro del directorio de mapas. Al arrancar, `GestorMapas` / `CatalogoMundos` recorre dicho directorio y utiliza `LectorMapa` junto con `CatalogoTiles` para construir las instancias de `Mapa` en memoria.

Cada archivo de mapa se organiza en las siguientes secciones:

* **Metadatos y Dimensiones:** Nombre único del mapa, ancho y alto expresados en cantidad de *tiles*.
* **Capas del Mapa y Colisiones:** Cuatro arreglos de enteros (`suelo`, `suelo_detalles`, `decoracion` y `techos`) que definen las capas visuales de cada celda, sumadas a una lista de hitboxes de colisión (`colisiones_decoracion`). A partir de `CatalogoTiles`, el servidor determina qué tiles bloquean el paso, cuáles pueden cavarse con la pala y en cuáles se puede sembrar.
* **Portales de Transición:** Lista de zonas rectangulares que conectan mapas entre sí. Cada portal especifica su área de activación, el nombre del mapa destino y las coordenadas exactas de aparición del jugador al cruzarlo.
* **Puntos de Aparición (*Spawns*):** Ubicaciones iniciales de los elementos del mapa: puntos de entrada de jugadores, posiciones de NPCs comerciantes, camas disponibles en la cabaña, muebles de los sets del Centro Comunitario, enemigos, trampas, cofres y minerales.

#### 3. Persistencia de Partidas Guardadas
Las partidas guardadas son archivos dinámicos administrados por `GestorPersistencia`. Para evitar leer y parsear todas las partidas completas cada vez que un usuario abre el menú de carga de partida o ingresa un código de invitación, la persistencia se separa en **dos archivos `.toml`**:

* **Archivo Índice (`indice.toml`):**
  Registra la información básica de todas las partidas guardadas. Guarda un contador (`proximo_id`) para asignar IDs únicos y una lista (`[[partidas]]`) con los datos principales de cada partida (`id`, `nombre`, `duenio`, `max_jugadores`, `codigo` y los nombres de sus `jugadores`). Así, el servidor puede listar partidas o buscar por código sin tener que abrir los archivos completos de cada partida.

* **Archivos de Partida (`partida_<id>.toml`):**
  Cada partida tiene su propio archivo individual donde se vuelca todo el progreso acumulado a través del struct `DataPartida`, permitiendo pausar y retomar una sesión exactamente desde donde quedó:
  * **Datos generales de la partida:** id, nombre de la partida, dueño, día actual, límite de jugadores y código de invitación en caso de ser multijugador.
  * **Estado de cada jugador:** Para cada participante se conserva su nombre, el último mapa en el que estuvo y sus coordenadas exactas, junto con sus estadísticas actuales (vida, energía, oro) y el contenido de su inventario (qué objeto, qué cantidad y qué calidad tiene en cada casillero ocupado).
  * **Progreso del Centro Comunitario:** Se registra el avance acumulado en cada uno de los sets comunitarios para conservar los objetivos ya completados.
  * **Estado de los mapas persistentes:** Solo se persisten los mapas donde el jugador modifica el entorno (`GRANJA` e `INTERIOR_CABANA`), registrando únicamente aquello que cambió respecto al mapa original:
    * *Terreno modificado:* Los tiles que fueron preparados para plantar con sus coordenadas.
    * *Cultivos y animales:* Las plantas activas en la granja (especie, días de crecimiento y estado de riego) y los animales criados (especie, posición y estado de producción).
    * *Mobiliario e ítems:* Los cofres colocados junto con los objetos guardados en su interior, las camas asignadas a cada jugador con su punto de aparición al despertar, las decoraciones ubicadas y los ítems que quedaron tirados en el suelo sin recoger.
