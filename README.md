## Prisionero 6.2

No lean esto como documentacion formal, leanlo con humor, como el diario de alguien que esta tendiendo a la locura. 
En esta version solo cambie la lectura del jugador, agregando un recuadro que indica los atributos que tiene en ese momento, se que tiene bugs importantes y obvios para los que llevan rato en esto, pero primero quiero pulir cosas que considero mas importantes. gracias. 

# ¿Prisionero en C?

Ya despues de como tres mil siglos sin mostrar signos de vida, estoy aqui. Me pregunto si alguien en el futuro leera esto. 
Bueno, si deciden leer el historial, ya conocen este proyecto, que se titulaba pricionero, pero he decidido mejor cambiarle el nombre, ya lo leeran abajo. Pero vamos con la rutinaria introduccion que solo copio y pego por pereza. 

Juego inspirado en el famoso problema de teoría de juegos: el dilema del prisionero.

El juego consiste en atravesar múltiples habitaciones (ya no aplica) enfrentando diferentes personalidades, intentando salir con la menor condena y la mayor reputación(algo asi).


## Características de esta versión

- Cambio de titulo a uno quizas mas original y con ello la historia, a una con un mejor sentido, sembrando una historia o lore. 
- Se ha cambiado nuevamente el struct de los personajes, para un mejor comportamiento en su algoritmo.
- Registro completo del historial del personajes. 
- Mejora en la forma de evaluar las funciones de los algortimo, con punteros a funciones. 
- Nuevas economias y puntos, como la confianza, las monedas y el miedo. 
- Actualmente cuenta con un total de 1 bots y el jugador.
- Sistema de reputación, miedo y confianza dinámica.

## Sistema de puntaje cambiado

- Al cooperar con alguien, sube tu confianza personal con el personaje y tu reputacion.
- Al traicionar exitosamente, ganas puntaje "miedo".
- En todos los movimientos ganas monedas, aunque en distintas cantidades, dependiendo el caso.

## Objetivos a mejorar

- Agregar un sistema de ranking entre los bots y el jugador.
- Interfaz gráfica o una experiencia más dinámica en la terminal.
- Más estrategias y modos de juego.
- Simulación sin intervención del jugador.
- (los mismos que la version anterior).

Autor: 3ldher

Gracias por leer ^^
