#include "Juego.h"
#include <queue>

Juego::Juego() { reiniciar(); }

int Juego::agregarSala(const std::string& nombre) {
    salas_.emplace_back(nombre);
    return static_cast<int>(salas_.size()) - 1;
}

void Juego::reiniciar() {
    grafo_ = Grafo(10);
    grafo_.agregarArista(0, 1, 1);
    grafo_.agregarArista(1, 2, 1);
    grafo_.agregarArista(1, 3, 2);
    grafo_.agregarArista(2, 4, 1);
    grafo_.agregarArista(3, 5, 1);
    grafo_.agregarArista(4, 5, 2);
    grafo_.agregarArista(4, 6, 1, "llave");
    grafo_.agregarArista(5, 7, 1, "palanca");
    grafo_.agregarArista(7, 8, 1);
    grafo_.agregarArista(8, 9, 1, "reliquias");

    salas_.clear();
    agregarSala("Entrada");
    agregarSala("Sala de Columnas");
    int pasillo = agregarSala("Pasillo de Trampas");
    int camara = agregarSala("Cámara de Guardianes");
    int biblioteca = agregarSala("Biblioteca");
    int mecanismos = agregarSala("Sala de Mecanismos");
    int cripta = agregarSala("Cripta");
    int santuario = agregarSala("Santuario");
    agregarSala("Cámara Final");
    agregarSala("Salida");

    salas_[pasillo].agregar(std::make_unique<Trampa>());
    salas_[camara].agregar(std::make_unique<ObjetoRecolectable>("reliquia"));
    salas_[biblioteca].agregar(std::make_unique<ObjetoRecolectable>("llave"));
    salas_[mecanismos].agregar(std::make_unique<Palanca>());
    salas_[cripta].agregar(std::make_unique<ObjetoRecolectable>("reliquia"));
    salas_[santuario].agregar(std::make_unique<ObjetoRecolectable>("reliquia"));

    inventario_.limpiar();
    jugador_ = ENTRADA;
    guardian_ = GUARDIAN_INICIAL;
    vidas_ = VIDAS_INICIALES;
    turno_ = 0;
    palanca_ = false;
    estado_ = Estado::Jugando;
    mensaje_ = "Explora el templo y reúne 3 reliquias.";
}

int Juego::cantidad(const std::string& objeto) const {
    const int* total = inventario_.buscar(objeto);
    return total == nullptr ? 0 : *total;
}

bool Juego::cumpleRequisito(const std::string& requisito) const {
    if (requisito == "llave") return tieneLlave();
    if (requisito == "palanca") return palanca_;
    if (requisito == "reliquias") return reliquias() >= RELIQUIAS_NECESARIAS;
    return true;
}

bool Juego::mover(int destino) {
    if (estado_ != Estado::Jugando) return false;

    const Arista* puerta = grafo_.buscar(jugador_, destino);
    if (puerta == nullptr) {
        mensaje_ = "Esa sala no está conectada con la tuya.";
        return false;
    }
    if (puerta->bloqueada) {
        if (!cumpleRequisito(puerta->requisito)) {
            if (puerta->requisito == "reliquias")
                mensaje_ = "La salida necesita 3 reliquias.";
            else if (puerta->requisito == "palanca")
                mensaje_ = "Puerta bloqueada: activa la palanca de algún lugar.";
            else
                mensaje_ = "Puerta bloqueada: necesitas la " + puerta->requisito + ".";
            return false;
        }
        grafo_.desbloquear(jugador_, destino);
    }

    jugador_ = destino;
    turno_++;
    entrarSala();

    if (estado_ == Estado::Jugando && jugador_ == guardian_) {
        estado_ = Estado::Derrota;
        mensaje_ = "El guardián te atrapó.";
    }
    if (estado_ == Estado::Jugando) moverGuardian();
    return true;
}

void Juego::entrarSala() {
    mensaje_ = "Entras a: " + salas_[jugador_].nombre() + ".";
    for (const std::unique_ptr<ElementoSala>& elemento : salas_[jugador_].elementos()) {
        elemento->alEntrar(*this);
        if (estado_ != Estado::Jugando) return;
    }
    if (jugador_ == SALIDA) {
        estado_ = Estado::Victoria;
        mensaje_ = "¡Escapaste del templo con las reliquias!";
    }
}

void Juego::perderVida() {
    vidas_--;
    mensaje_ += " ¡Trampa! Pierdes 1 vida.";
    if (vidas_ <= 0) {
        estado_ = Estado::Derrota;
        mensaje_ = "Las trampas acabaron contigo.";
    }
}

void Juego::agregarObjeto(const std::string& objeto) {
    inventario_.insertar(objeto, cantidad(objeto) + 1);
    mensaje_ += " Recoges: " + objeto + ".";
}

void Juego::activarPalanca() {
    palanca_ = true;
    mensaje_ += " Activas una palanca: se abre una puerta.";
}

void Juego::moverGuardian() {
    if (turno_ % TURNOS_POR_PASO_GUARDIAN != 0) return;

    std::queue<int> ruta;
    for (int sala : grafo_.dijkstra(guardian_, jugador_)) ruta.push(sala);
    if (!ruta.empty()) ruta.pop();
    if (!ruta.empty()) guardian_ = ruta.front();

    if (guardian_ == jugador_) {
        estado_ = Estado::Derrota;
        mensaje_ = "El guardián te atrapó.";
    }
}

int Juego::turnosParaGuardian() const {
    return TURNOS_POR_PASO_GUARDIAN - (turno_ % TURNOS_POR_PASO_GUARDIAN);
}

int Juego::pasosASalida() const { return grafo_.bfsPasos(jugador_, SALIDA); }
