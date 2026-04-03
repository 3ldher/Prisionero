# Prisionero en C

Juego inspirado en el famoso problema de teoría de juegos: el dilema del prisionero.

El juego consiste en atravesar múltiples habitaciones enfrentando diferentes personalidades, intentando salir con la menor condena y la mayor reputación.

## Características de esta versión

- Hace uso del tipo de dato `struct`, donde se guardan valores dependiendo de los resultados de cada partida.
- Se eliminaron algunas variables globales.
- Actualmente cuenta con un total de 8 bots y el jugador.
- Sistema de reputación dinámica.
- Historial de movimientos: se almacenan las últimas dos jugadas.

## Sistema de reputación

El sistema de reputación es simple:

- Al cooperar, ganas reputación entre los cómplices.
- Al traicionar, pierdes reputación.
- Existen bots que toman decisiones en función de tu reputación.

## Objetivos a mejorar

- Agregar un sistema de ranking entre los bots y el jugador.
- Interfaz gráfica o una experiencia más dinámica en la terminal.
- Más estrategias y modos de juego.
- Simulación sin intervención del jugador.

Autor: 3ldher
