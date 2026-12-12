#include "Grafo.h"
#include <algorithm>
#include <limits>
#include <queue>
#include "MinHeap.h"

namespace {
struct Candidato {
    int distancia;
    int sala;
    // sobrecarga de operador: el monticulo ordena por distancia
    bool operator<(const Candidato& otro) const { return distancia < otro.distancia; }
};
}

Grafo::Grafo(int numVertices) : adyacencia_(numVertices) {}

void Grafo::agregarArista(int a, int b, int peso) { agregarArista(a, b, peso, ""); }

void Grafo::agregarArista(int a, int b, int peso, const std::string& requisito) {
    bool bloqueada = !requisito.empty();
    adyacencia_[a].push_back({b, peso, bloqueada, requisito});
    adyacencia_[b].push_back({a, peso, bloqueada, requisito});
}

const Arista* Grafo::buscar(int a, int b) const {
    for (const Arista& ar : adyacencia_[a]) {
        if (ar.destino == b) return &ar;
    }
    return nullptr;
}

void Grafo::desbloquear(int a, int b) {
    for (Arista& ar : adyacencia_[a]) {
        if (ar.destino == b) ar.bloqueada = false;
    }
    for (Arista& ar : adyacencia_[b]) {
        if (ar.destino == a) ar.bloqueada = false;
    }
}

const std::vector<Arista>& Grafo::vecinos(int v) const { return adyacencia_[v]; }

int Grafo::tam() const { return static_cast<int>(adyacencia_.size()); }

std::vector<int> Grafo::dijkstra(int origen, int destino) const {
    const int INF = std::numeric_limits<int>::max();
    std::vector<int> dist(adyacencia_.size(), INF);
    std::vector<int> previo(adyacencia_.size(), -1);
    MinHeap<Candidato> monticulo;

    dist[origen] = 0;
    monticulo.insertar({0, origen});

    while (!monticulo.vacio()) {
        Candidato actual = monticulo.extraerMinimo();
        if (actual.distancia > dist[actual.sala]) continue;
        if (actual.sala == destino) break;
        for (const Arista& ar : adyacencia_[actual.sala]) {
            int nueva = actual.distancia + ar.peso;
            if (nueva < dist[ar.destino]) {
                dist[ar.destino] = nueva;
                previo[ar.destino] = actual.sala;
                monticulo.insertar({nueva, ar.destino});
            }
        }
    }

    std::vector<int> ruta;
    if (dist[destino] == INF) return ruta;
    for (int v = destino; v != -1; v = previo[v]) ruta.push_back(v);
    std::reverse(ruta.begin(), ruta.end());
    return ruta;
}

int Grafo::bfsPasos(int origen, int destino) const {
    std::vector<int> pasos(adyacencia_.size(), -1);
    std::queue<int> cola;
    pasos[origen] = 0;
    cola.push(origen);

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        if (u == destino) return pasos[u];
        for (const Arista& ar : adyacencia_[u]) {
            if (pasos[ar.destino] == -1) {
                pasos[ar.destino] = pasos[u] + 1;
                cola.push(ar.destino);
            }
        }
    }
    return -1;
}
