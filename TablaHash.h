#pragma once
#include <functional>
#include <list>
#include <utility>
#include <vector>

// tabla hash generica con encadenamiento
// si el factor de carga pasa de 0.75 se duplican las cubetas
template <typename K, typename V>
class TablaHash {
public:
    explicit TablaHash(int capacidad = 8) : cubetas_(capacidad), elementos_(0) {}

    V* buscar(const K& clave) {
        for (Par& par : cubetas_[indice(clave)]) {
            if (par.first == clave) return &par.second;
        }
        return nullptr;
    }

    const V* buscar(const K& clave) const {
        for (const Par& par : cubetas_[indice(clave)]) {
            if (par.first == clave) return &par.second;
        }
        return nullptr;
    }

    void insertar(const K& clave, const V& valor) {
        V* actual = buscar(clave);
        if (actual != nullptr) {
            *actual = valor;
            return;
        }
        if (static_cast<double>(elementos_ + 1) / cubetas_.size() > 0.75) redimensionar();
        cubetas_[indice(clave)].push_back(Par(clave, valor));
        elementos_++;
    }

    void limpiar() {
        for (std::list<Par>& lista : cubetas_) lista.clear();
        elementos_ = 0;
    }

private:
    using Par = std::pair<K, V>;

    size_t indice(const K& clave) const { return std::hash<K>()(clave) % cubetas_.size(); }

    void redimensionar() {
        std::vector<std::list<Par>> viejas;
        viejas.swap(cubetas_);
        cubetas_.resize(viejas.size() * 2);
        for (std::list<Par>& lista : viejas) {
            for (Par& par : lista) cubetas_[indice(par.first)].push_back(par);
        }
    }

    std::vector<std::list<Par>> cubetas_;
    int elementos_;
};
