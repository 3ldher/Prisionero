## Prisionero 6.1

Nueva forma de trabajar: me he dado cuenta que se puede conectar el vsc a github, y subir cada cambio que haga. asi comenzare a subir actualizaciones sutiles. y las estare enumerando de esta forma: n1.n2, donde n1 se modifica cuando la version es grande o ya son tantos cambios pequeños que ya se considera una version diferente, y n2, se cambia cada cambio pequeños. 

Este cambio trae las primeras mejoras de entrada del juego para la salida el juego o la seleccion de la semilla. 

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
