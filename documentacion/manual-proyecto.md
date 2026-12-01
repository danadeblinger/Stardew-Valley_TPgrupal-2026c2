# Manual de proyecto

## División de trabajo

Para organizar el desarrollo del proyecto, dividimos las tareas entre los integrantes del grupo, buscando distribuir las responsabilidades según las distintas áreas de implementación. De esta manera, cada integrante pudo trabajar principalmente sobre una parte del proyecto, facilitando la organización y evitando superponer modificaciones sobre el mismo código.

La división general se organizó en distintas áreas, como la implementación del servidor, la arquitectura y comunicación entre cliente y servidor, y el desarrollo del cliente.

Santiago Dal forno: Encargado principalmente de la implementación del lado del cliente, incluyendo algunos de los controles del jugador, el inventario, la integración visual de algunas de las funcionalidades del juego(decoraciones,cultivos,animales) y algunos efectos de sonido.







### Organización por semana

#### Semana 1 (13 al 19 de Octubre)

- **Santiago Dal forno:** Se implementó la detección de eventos del teclado utilizando SDL2pp.

#### Semana 2 (20 al 26 de Octubre)

- **Santiago Dal forno:** Se trabajó en la implementación del inventario del lado del cliente, incorporando la selección de casilleros mediante las teclas del 1 al 9, la actualización del casillero seleccionado y la representación visual de la barra de inventario. También se implementó la recepción de las actualizaciones del inventario enviadas por el servidor.

#### Semana 3 (27 de Octubre al 2 de Noviembre)

- **Santiago Dal forno:** Se trabajó en la implementación de los cultivos, desarrollando las acciones necesarias para cavar la tierra, plantar semillas y regar. También se realizaron las modificaciones correspondientes para integrar estas acciones con el funcionamiento del cliente y representar los cambios de los cultivos en pantalla.

#### Semana 4 (3 al 9 de Noviembre)

- **Santiago Dal forno:** Se avanzó con la implementación de los animales de granja, trabajando en su incorporación al mundo, la actualización de sus datos y su representación visual mediante sprites y animaciones. También se trabajó en los controles de defensa con espada, implementando la detección del click izquierdo y su comunicación para iniciar la defensa mediante el mensaje correspondiente.

#### Semana 5 (10 al 16 de Noviembre)

- **Santiago Dal Forno:** Se trabajó en el sistema de decoración, implementando la colocación de objetos decorativos en la granja y en el interior de la cabaña, junto con las validaciones necesarias para determinar si una ubicación permite colocar un objeto.

#### Semana 6 (17 al 23 de Noviembre)

- **Santiago Dal Forno:** Se continuó con las correcciones e integración de las funcionalidades desarrolladas anteriormente, realizando ajustes en la representación visual de los objetos y en el funcionamiento general del cliente.

#### Semana 7 (24 de Noviembre al 2 de Diciembre) -> Entrega final

- **Santiago Dal Forno:** Se incorporaron los efectos de sonido correspondientes a la recolección de productos de los animales, como la leche de las vacas y los huevos de las gallinas. También se implementó la música de fondo del lobby. Finalmente, se realizaron correcciones en el manual de usuario y se hizo la documentación del proyecto 