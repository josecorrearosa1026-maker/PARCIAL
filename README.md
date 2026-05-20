# DungeonGame - Parcial Final SFML

## Integrantes

- Simon

## Descripcion

Videojuego en C++ con SFML inspirado en Adventure de Atari 2600. El jugador recorre 6 habitaciones conectadas, recoge objetos con inventario de un solo espacio y debe llegar al portal final sin ser alcanzado por enemigos, guardianes, proyectiles o el jefe.

El juego usa una ventana grafica. Cada celda del mapa se dibuja como un bloque:

- Verde: jugador.
- Azul: paredes.
- Cafe/dorado: puertas.
- Imagen `assets/key.png`: llave.
- Naranja: antorcha.
- Imagen `assets/ludo.png`: enemigos rapidos y enemigos rojos especiales.
- Imagen `assets/morado.png`: enemigos lentos/morados.
- Imagen `assets/portal.png`: portales magicos.
- Imagen `assets/heart.png`: corazon magico.
- Verde: salida.
- Audio opcional `assets/condenado_al_exito.ogg` o `assets/condenado_al_exito.wav`: musica de victoria.

## Controles

- `W` o flecha arriba: mover arriba.
- `A` o flecha izquierda: mover izquierda.
- `S` o flecha abajo: mover abajo.
- `D` o flecha derecha: mover derecha.
- `E`: recoger objeto.
- `R`: soltar objeto.
- `Esc`: cerrar el juego.

## Objetivo

Encontrar la llave dorada en la primera habitacion, recoger la llave final en la sala de portales, avanzar por las salas, recoger el Corazon magico en la quinta habitacion y entrar al portal final en la sexta habitacion.

## Requisitos implementados

- C++ con SFML.
- Codigo separado en `src` e `include`.
- 6 habitaciones conectadas.
- Colisiones contra paredes.
- 2 tipos de enemigos:
  - Enemigos rapidos.
  - Enemigos lentos.
- Persecucion basica hacia el jugador.
- Inventario de un solo espacio.
- Condicion de victoria y condicion de derrota.
- Sistema de 3 vidas. Al perder una vida, la pantalla se marca en rojo y el jugador vuelve a la primera habitacion. Al quedarse sin vidas aparece PAILA y despues de 7 segundos el juego se reinicia desde cero.
- Arreglos estaticos para habitaciones, enemigos y objetos.
- Uso verificable de punteros:
  - `Room* currentRoom`
  - `Item* carriedItem`
  - busqueda de objetos que retorna `Item*`
- No se usa `new` ni `delete` dentro del ciclo principal.
- No se usa `auto`, `foreach`, `using namespace std` ni `bits/stdc++.h`.

## Innovaciones por habitacion

1. Laberinto dinamico con llave dorada, cambio de mapa cada 3 segundos y cazador activado por tiempo o por intentar salir sin llave.
2. Patrullero vertical, proyectiles automaticos con arreglo estatico y enemigo perseguidor activo.
3. Sistema de luz verde/naranja. Si el jugador intenta moverse durante la luz naranja, pierde.
4. Portales verdaderos y falsos con cooldown. Los falsos devuelven al inicio y activan un perseguidor mas lento. La Llave final aparece solo despues de entrar al portal correcto.
5. Corazon magico en el centro y guardianes que despiertan al acercarse.
6. Jefe final con persecucion, teletransporte y proyectiles magicos.

## Instalacion de dependencias en MSYS2 UCRT64

Abrir la terminal **MSYS2 UCRT64** y ejecutar:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml make
```

Cerrar y volver a abrir **MSYS2 UCRT64** despues de instalar.

## Compilacion en Windows con MSYS2 UCRT64

```bash
cd ruta/del/proyecto
make
./DungeonGame.exe
```

## Compilacion en Linux

Instalar SFML y herramientas de compilacion. En distribuciones basadas en Debian o Ubuntu:

```bash
sudo apt install g++ make libsfml-dev
```

Compilar y ejecutar:

```bash
cd ruta/del/proyecto
make
./DungeonGame.exe
```

## Compilacion en macOS

Instalar SFML con Homebrew:

```bash
brew install sfml
```

Compilar y ejecutar:

```bash
cd ruta/del/proyecto
make
./DungeonGame.exe
```

## Compilacion manual

```bash
g++ -Wall -Wextra -std=c++17 -Iinclude src/main.cpp src/game.cpp src/room.cpp src/player.cpp src/enemy.cpp src/item.cpp src/projectile_system.cpp src/dynamic_maze.cpp src/light_system.cpp src/portal_system.cpp src/guardian_system.cpp src/boss_system.cpp -o DungeonGame.exe -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
./DungeonGame.exe
```

## Notas de entrega

No se deben subir archivos generados por compilacion. La carpeta `build/`, archivos `.o` y archivos `.exe` estan ignorados en `.gitignore`.

El proyecto mantiene la base del parcial y agrega innovaciones por habitacion sin cambiar la estructura principal del dungeon crawler.
