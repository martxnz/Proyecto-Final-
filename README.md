# El templo de las reliquias

Videojuego 2D en C++17 con SFML (Estructuras de Datos II y Programación II, UAA).
Reúne 3 reliquias, esquiva trampas y al guardián, y escapa por la Salida.

## Controles
- Clic en una sala conectada: moverte
- H: pista (salas mínimas a la salida)
- R: reiniciar partida

## Estructuras de datos y algoritmos
- Grafo (lista de adyacencia): mapa de salas y puertas (`Grafo.h/.cpp`)
- Tabla hash genérica con encadenamiento: inventario (`TablaHash.h`)
- Montículo mínimo genérico: cola de prioridad de Dijkstra (`MinHeap.h`)
- Cola (`std::queue`): BFS y ruta del guardián (`Grafo.cpp`, `Juego.cpp`)
- Dijkstra: el guardián te persigue por el camino más corto
- BFS: pista de distancia a la salida

## Programación II
- Herencia y polimorfismo: clase base abstracta `ElementoSala` con `Trampa`, `ObjetoRecolectable` y `Palanca`; al entrar a una sala se llama `alEntrar` por referencia a la clase base (`ElementoSala.h/.cpp`, `Juego.cpp`)
- Sobrecarga de métodos: `Grafo::agregarArista` (puerta libre o con requisito)
- Sobrecarga de operadores: `operator<` de `Candidato`, usado por el montículo en Dijkstra
- Archivos: `assets/ayuda.txt` (texto, se lee al abrir el juego) y `record.dat` (binario, mejor récord de turnos) (`Archivos.h/.cpp`)

## Compilar y ejecutar
1. Instalar SFML 2.x.
2. Tener una fuente en `assets/fuente.ttf`.
3. Compilar:

```
g++ -std=c++17 *.cpp -o templo -lsfml-graphics -lsfml-window -lsfml-system
```

4. Ejecutar `./templo` (en Windows `templo.exe`) desde esta carpeta.
