#pragma once
#include <string>
#include <vector>

struct Arista {
    int destino;
    int peso;
    bool bloqueada;
    std::string requisito;
};

class Grafo {
public:
    explicit Grafo(int numVertices = 0);

    // sobrecarga: puerta libre o puerta con requisito
    void agregarArista(int a, int b, int peso);
    void agregarArista(int a, int b, int peso, const std::string& requisito);

    const Arista* buscar(int a, int b) const;
    void desbloquear(int a, int b);
    const std::vector<Arista>& vecinos(int v) const;
    int tam() const;

    // ambos ignoran las puertas bloqueadas
    std::vector<int> dijkstra(int origen, int destino) const;
    int bfsPasos(int origen, int destino) const;

private:
    std::vector<std::vector<Arista>> adyacencia_;
};
