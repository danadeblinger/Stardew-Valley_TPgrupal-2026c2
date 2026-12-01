# Manual de proyecto

## División de trabajo

Para organizar el desarrollo del proyecto, dividimos las tareas entre los integrantes del grupo, buscando distribuir las responsabilidades según las distintas áreas de implementación. De esta manera, cada integrante pudo trabajar principalmente sobre una parte del proyecto, facilitando la organización y evitando superponer modificaciones sobre el mismo código, pero adaptándose a cambios necesarios.

La división general se organizó en distintas áreas, como la implementación del servidor, la arquitectura y comunicación entre cliente y servidor, y el desarrollo del cliente.

Santiago Dal forno: Encargado principalmente de la implementación del lado del cliente, incluyendo algunos de los controles del jugador, el inventario, la integración visual de algunas de las funcionalidades del juego (decoraciones,cultivos,animales) y algunos efectos de sonido.

Dana Deblinger: Encargada de la arquitectura de red y la concurrencia multihilo del servidor. En el cliente, desarrollé la parte gráfica con SDL2pp (renderizado de jugadores, enemigos, cámara, animaciones y mazmorras), el sistema de audio, las entradas del usuario, HUD, los paneles de interfaz y la minería. También realicé las pruebas del protocolo y la optimización de rendimiento.

Agustina Arellano: Encargada de la lógica del modelo del juego en el servidor: entidades, sistema de inventario, detección de colisiones, mapas, portales y el sistema de persistencia de partidas guardadas en archivos .toml. Participación en el diseño del protocolo, el soporte multijugador y la redacción de la documentación técnica y de usuario.


### Organización por semana

#### Semana 1 (13 al 19 de Octubre)

- **Santiago Dal forno:** Se implementó la detección de eventos del teclado utilizando SDL2pp.
- **Dana Deblinger:** Diseño del esquema general de hilos y concurrencia para el servidor. Armado de la estructura base del código fuente y organización de los archivos compartidos dentro de la carpeta.
- **Mauricio Arellano:** Diseño de las interfaces de lobby.
- **Agustina Arellano:** Definición de los enums base, protocolo inicial (common_protocol), estructura del Snapshot y esqueleto de la ejecución del servidor.

#### Semana 2 (20 al 26 de Octubre)

- **Santiago Dal forno:** Se trabajó en la implementación del inventario del lado del cliente, incorporando la selección de casilleros mediante las teclas del 1 al 9, la actualización del casillero seleccionado y la representación visual de la barra de inventario. También se implementó la recepción de las actualizaciones del inventario enviadas por el servidor.
- **Dana Deblinger:** Implementación de la inicialización del servidor, la estructura de red, las constantes, los mensajes y los DTOs. Desarrollo del protocolo inicial para responder pedidos en el lobby y creación de las clases de gestión de salas y concurrencia (`MonitorLobby`, `Sala`, `Aceptador`, `ClientHandler` y las colas de actualización por cliente).
- **Mauricio Arellano:** Pantalla de titulo creada.
- **Agustina Arellano:** Desarrollo de las clases base del modelo (`Posicion`, `Hitbox`, `Direccion`, `Mapa`, `Personaje`, `Jugador` y `Juego`), integración de `tomlplusplus` para leer configuraciones, armado de un mapa inicial de prueba e implementación del sistema de inventario (`Inventario`, `Casillero`) y el catálogo global de objetos (`RegistroObjetos`).

#### Semana 3 (27 de Octubre al 2 de Noviembre)

- **Santiago Dal forno:** Se trabajó en la implementación de los cultivos, desarrollando las acciones necesarias para cavar la tierra, plantar semillas y regar. También se realizaron las modificaciones correspondientes para integrar estas acciones con el funcionamiento del cliente y representar los cambios de los cultivos en pantalla.
- **Dana Deblinger:** Implementación del hilo `Emisor` para enviar las *snapshots* a los clientes y se aplicó el patrón *Command* para separar la recepción de red de la lógica del juego. También se desarrolló el bucle principal (`game_loop`), se integró el paso del lobby a la partida y corrección del orden de cierre al finalizar.
- **Mauricio Arellano:** Pantallas de crear partida y unirse a partida creadas pero con funcionalidad pendiente. Se le añadio funcionalidad a los botones de la pantalla de titulo para salir e ir a las pantallas añadidas.
- **Agustina Arellano:** Implementación de `GestorMapas`, detección de colisiones entre entidades y gestión de envío de mensajes del servidor (`ResultadoAccionCliente`, permitiendo el *broadcast* a toda la partida o envíos específicos por jugador y por mapa). Además, se modelaron las entidades interactuables del mapa(`Cultivo`, `Cofre`, `Mineral`) y la lógica de herramientas (pala, regadera, pico) sobre los tiles del mapa.
  
#### Semana 4 (3 al 9 de Noviembre)

- **Santiago Dal forno:** Se avanzó con la implementación de los animales de granja, trabajando en su incorporación al mundo, la actualización de sus datos y su representación visual mediante sprites y animaciones. También se trabajó en los controles de defensa con espada, implementando la detección del click izquierdo y su comunicación para iniciar la defensa mediante el mensaje correspondiente.
- **Dana Deblinger:** Se solucionó un deadlock en la clase `Sala` sacando la cola fuera del mutex. También se separaron los mensajes del cliente, se mejoró el manejo de desconexiones y se completó los protocolos con su manejo de errores, excepciones y primeros tests unitarios.
- **Mauricio Arellano:** Diseño y pruebas de diseño para las pantallas del lobby y adicion del sistema de estilo con qss/css.
- **Agustina Arellano:** Implementación de los animales de granja (vacas y gallinas, movimiento y producción diaria), detección de colisiones con objetos estáticos en `MundoMapa` y modelado de los enemigos de la caverna. También se incorporaron los NPCs, el chat público/privado y el sistema de regalos entre jugadores.

#### Semana 5 (10 al 16 de Noviembre)

- **Santiago Dal Forno:** Se trabajó en el sistema de decoración, implementando la colocación de objetos decorativos en la granja y en el interior de la cabaña, junto con las validaciones necesarias para determinar si una ubicación permite colocar un objeto.
- **Dana Deblinger:** Se desarrolló la base gráfica del cliente con `SDL2pp` y `SDL_ttf` (ventana, cámara, animaciones y mapa por tiles), el manejo de entradas (`TeclasMovimiento` y `TraductorClick`), el aspecto visual del personaje y el HUD de oro. En red, se implementó el hilo `Receptor` y optimizó el envío de datos en el protocolo. Además, se agregaron enemigos en la caverna, trampas, cofres y recompensas.
- **Mauricio Arellano:** Pantalla de cargar partida creada y todas las pantallas de lobby recibieron sus funcionalidades principales, algunas con las personalizacion de personaje y granja pendientes.
- **Agustina Arellano:** Desarrollo del `Reloj` interno y sincronización del día y hora en el `Snapshot`, incorporación de propiedades lógicas en los `Tile` del catálogo, diseño de los mapas del pueblo, granja, interiores y caverna, e implementación del sistema de portales.

#### Semana 6 (17 al 23 de Noviembre)

- **Santiago Dal Forno:** Se continuó con las correcciones e integración de las funcionalidades desarrolladas anteriormente, realizando ajustes en la representación visual de los objetos y en el funcionamiento general del cliente.
- **Dana Deblinger:** Implementación del hilo `Emisor` del cliente y la interfaz `ServicioLobby`. Desarrollo de la minería, el cambio de nivel en la mina, enemigos, trampas y el sistema de salud grave y muerte. Se sumó el chat (público, privado y NPCs), regalos, cheats, los sets del Centro Comunitario, la tienda, el uso de cofres, la cama y el reloj. También se agregó la música y los efectos de sonido (`SDL2_mixer`), se modularizó y ordenó el código del cliente mediante `GestorPaneles` y ampliación de los tests de protocolo.
- **Mauricio Arellano:** Implementacion base del editor. Se añadio el sistema de personalizacion de personaje, asi como un pequeña interfaz para personalizarlo en las pantallas de crear y unirse a partida. Tambien se hizo un refactor en las pantallas de lobby.

#### Semana 7 (24 de Noviembre al 2 de Diciembre) -> Entrega final

- **Santiago Dal Forno:** Se incorporaron los efectos de sonido correspondientes a la recolección de productos de los animales, como la leche de las vacas y los huevos de las gallinas. También se implementó la música de fondo del lobby. Finalmente, se realizaron correcciones en el manual de usuario y se hizo la documentación del proyecto
- **Dana Deblinger:** Ampliación de tests del protocolo. Se agregó del indicador de vida grave en el HUD y el cheat para completar el día. Por último, se trabajó en la optimización de rendimiento del juego y en la realización del video promocional.
- **Mauricio Arellano:** Se incorporo un sistema de mundos para las partidas, cada mundo es una carpeta con mapas en formato toml dentro. Tambien se implementaron las herramientas faltantes del servidor.
- **Agustina Arellano:** Diseño e implementación del sistema de persistencia de partidas. También se agregó el listado de partidas guardadas en el lobby, los códigos de invitación multijugador y la modularización de `MundoMapa` en gestores.

#### Semana 7 (24 de Noviembre al 1 de Diciembre) -> Entrega final

- **Santiago Dal Forno:** Se incorporaron los efectos de sonido correspondientes a la recolección de productos de los animales, como la leche de las vacas y los huevos de las gallinas. También se implementó la música de fondo del lobby. Finalmente, se realizaron correcciones en el manual de usuario y se hizo la documentación del proyecto
- **Dana Deblinger:** Ampliación de tests del protocolo. Se agregó del indicador de vida grave en el HUD y el cheat para completar el día. Por último, se trabajó en la optimización de rendimiento del juego y en la realización del video promocional.
- **Agustina Arellano:** Incorporación de la vista de mapa general para visualizar la posición de los jugadores, ajustes finales en colisiones y soporte para partidas con el mismo nombre de distintos creadores. Finalmente, se realizó la refactorización y limpieza de constantes del servidor y la redacción del Manual de Usuario y la Documentación Técnica.

