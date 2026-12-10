#pragma once
#include <stdexcept>
#include <utility>
#include <vector>

// monticulo minimo generico sobre std::vector
// padre de i: (i - 1) / 2, hijos: 2i + 1 y 2i + 2
template <typename T>
class MinHeap {
public:
    bool vacio() const { return datos_.empty(); }
    int tam() const { return static_cast<int>(datos_.size()); }

    void insertar(const T& valor) {
        datos_.push_back(valor);
        subir(tam() - 1);
    }

    T extraerMinimo() {
        if (datos_.empty()) throw std::out_of_range("monticulo vacio");
        T raiz = datos_[0];
        datos_[0] = datos_.back();
        datos_.pop_back();
        if (!datos_.empty()) bajar(0);
        return raiz;
    }

private:
    void subir(int i) {
        while (i > 0) {
            int padre = (i - 1) / 2;
            if (!(datos_[i] < datos_[padre])) break;
            std::swap(datos_[i], datos_[padre]);
            i = padre;
        }
    }

    void bajar(int i) {
        int n = tam();
        while (true) {
            int menor = i;
            int izq = 2 * i + 1;
            int der = 2 * i + 2;
            if (izq < n && datos_[izq] < datos_[menor]) menor = izq;
            if (der < n && datos_[der] < datos_[menor]) menor = der;
            if (menor == i) break;
            std::swap(datos_[i], datos_[menor]);
            i = menor;
        }
    }

    std::vector<T> datos_;
};
