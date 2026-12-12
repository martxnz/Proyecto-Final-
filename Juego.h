#pragma once
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "ElementoSala.h"
#include "Grafo.h"
#include "TablaHash.h"

enum class Estado { Jugando, Victoria, Derrota };

class Sala {
public:
    explicit Sala(const std::string& nombre) : nombre_(nombre) {}

    const std::string& nombre() const { return nombre_; }
    void agregar(std::unique_ptr<ElementoSala> elemento) { elementos_.push_back(std::move(elemento)); }
    const std::vector<std::unique_ptr<ElementoSala>>& elementos() const { return elementos_; }

private:
    std::string nombre_;
    std::vector<std::unique_ptr<ElementoSala>> elementos_;
};

class Juego {
public:
    static constexpr int ENTRADA = 0;
    static constexpr int SALIDA = 9;
    static constexpr int GUARDIAN_INICIAL = 8;
    static constexpr int VIDAS_INICIALES = 3;
    static constexpr int RELIQUIAS_NECESARIAS = 3;
    static constexpr int TURNOS_POR_PASO_GUARDIAN = 3;

    Juego();
    void reiniciar();
    bool mover(int destino);

    // los usan los elementos de sala al entrar el jugador
    void perderVida();
    void agregarObjeto(const std::string& objeto);
    void activarPalanca();

    int salaJugador() const { return jugador_; }
    int salaGuardian() const { return guardian_; }
    int vidas() const { return vidas_; }
    int turnos() const { return turno_; }
    int reliquias() const { return cantidad("reliquia"); }
    bool tieneLlave() const { return cantidad("llave") > 0; }
    bool palancaActivada() const { return palanca_; }
    int turnosParaGuardian() const;
    int pasosASalida() const;
    Estado estado() const { return estado_; }
    const std::string& mensaje() const { return mensaje_; }
    const std::vector<Sala>& salas() const { return salas_; }
    const Grafo& grafo() const { return grafo_; }

private:
    int agregarSala(const std::string& nombre);
    int cantidad(const std::string& objeto) const;
    bool cumpleRequisito(const std::string& requisito) const;
    void entrarSala();
    void moverGuardian();

    Grafo grafo_;
    std::vector<Sala> salas_;
    TablaHash<std::string, int> inventario_;
    int jugador_;
    int guardian_;
    int vidas_;
    int turno_;
    bool palanca_;
    Estado estado_;
    std::string mensaje_;
};
