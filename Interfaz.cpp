#include "Interfaz.h"

namespace {
const float ANCHO_SALA = 150.f;
const float ALTO_SALA = 70.f;
}

Interfaz::Interfaz() {
    posiciones_ = {
        {100, 320},  // 0 entrada
        {310, 320},  // 1 sala de columnas
        {310, 130},  // 2 pasillo de trampas
        {310, 510},  // 3 camara de guardianes
        {550, 130},  // 4 biblioteca
        {550, 510},  // 5 sala de mecanismos
        {790, 130},  // 6 cripta
        {790, 510},  // 7 santuario
        {790, 320},  // 8 camara final
        {1030, 320}, // 9 salida
    };
}

bool Interfaz::cargarFuente(const std::string& ruta) { return fuente_.loadFromFile(ruta); }

int Interfaz::salaEnPunto(float x, float y) const {
    for (size_t i = 0; i < posiciones_.size(); i++) {
        if (x >= posiciones_[i].x - ANCHO_SALA / 2 && x <= posiciones_[i].x + ANCHO_SALA / 2 &&
            y >= posiciones_[i].y - ALTO_SALA / 2 && y <= posiciones_[i].y + ALTO_SALA / 2)
            return static_cast<int>(i);
    }
    return -1;
}

void Interfaz::texto(sf::RenderWindow& ventana, const std::string& s, float x, float y,
                     unsigned tam, sf::Color color, bool centrado) {
    sf::Text t;
    t.setFont(fuente_);
    t.setString(sf::String::fromUtf8(s.begin(), s.end()));
    t.setCharacterSize(tam);
    t.setFillColor(color);
    if (centrado) {
        sf::FloatRect b = t.getLocalBounds();
        t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    }
    t.setPosition(x, y);
    ventana.draw(t);
}

void Interfaz::dibujarMenu(sf::RenderWindow& ventana, const Archivos& archivos) {
    texto(ventana, "EL TEMPLO DE LAS RELIQUIAS", 565, 130, 44, sf::Color(240, 200, 80), true);

    float y = 220;
    for (const std::string& linea : archivos.ayuda()) {
        texto(ventana, linea, 565, y, 20, sf::Color::White, true);
        y += 36;
    }

    std::string record = archivos.mejorTurnos() > 0 ? std::to_string(archivos.mejorTurnos()) : "-";
    texto(ventana, "Récord: " + record + " turnos", 565, 470, 20, sf::Color(240, 200, 80), true);
    texto(ventana, "Presiona ENTER para comenzar", 565, 540, 28, sf::Color(100, 220, 120), true);
}

void Interfaz::dibujarAristas(sf::RenderWindow& ventana, const Juego& juego) {
    const Grafo& g = juego.grafo();
    for (int a = 0; a < g.tam(); a++) {
        for (const Arista& ar : g.vecinos(a)) {
            if (a > ar.destino) continue;
            sf::Color color = ar.bloqueada ? sf::Color(210, 70, 70) : sf::Color(130, 130, 150);
            sf::Vertex linea[] = {sf::Vertex(posiciones_[a], color),
                                  sf::Vertex(posiciones_[ar.destino], color)};
            ventana.draw(linea, 2, sf::Lines);

            std::string etiqueta = std::to_string(ar.peso);
            if (ar.bloqueada) {
                if (ar.requisito == "reliquias") etiqueta += " (3 reliq.)";
                else etiqueta += " (" + ar.requisito + ")";
            }
            sf::Vector2f medio = (posiciones_[a] + posiciones_[ar.destino]) / 2.f;
            texto(ventana, etiqueta, medio.x, medio.y - 12, 13, color, true);
        }
    }
}

void Interfaz::dibujarSala(sf::RenderWindow& ventana, const Juego& juego, int i) {
    const Sala& sala = juego.salas()[i];

    sf::RectangleShape caja(sf::Vector2f(ANCHO_SALA, ALTO_SALA));
    caja.setOrigin(ANCHO_SALA / 2, ALTO_SALA / 2);
    caja.setPosition(posiciones_[i]);
    caja.setOutlineThickness(2);
    caja.setOutlineColor(i == Juego::SALIDA ? sf::Color(240, 200, 80) : sf::Color(200, 200, 210));

    sf::Color fondo(55, 55, 75);
    if (i == juego.salaJugador()) fondo = sf::Color(50, 150, 85);
    if (i == juego.salaGuardian()) fondo = sf::Color(170, 55, 55);
    caja.setFillColor(fondo);
    ventana.draw(caja);

    float x = posiciones_[i].x;
    float y = posiciones_[i].y;
    texto(ventana, sala.nombre(), x, y - 18, 14, sf::Color::White, true);

    std::string etiquetas;
    for (const std::unique_ptr<ElementoSala>& elemento : sala.elementos()) {
        std::string etiqueta = elemento->etiqueta();
        if (!etiqueta.empty()) etiquetas += etiqueta + " ";
    }
    texto(ventana, etiquetas, x, y + 2, 12, sf::Color(240, 200, 120), true);

    std::string quien;
    if (i == juego.salaJugador()) quien = "[TÚ]";
    if (i == juego.salaGuardian()) quien = "[GUARDIÁN]";
    texto(ventana, quien, x, y + 22, 13, sf::Color::White, true);
}

void Interfaz::dibujarHUD(sf::RenderWindow& ventana, const Juego& juego, const Archivos& archivos, bool pista) {
    std::string linea = "Vidas: " + std::to_string(juego.vidas()) +
                        "    Reliquias: " + std::to_string(juego.reliquias()) + "/" +
                        std::to_string(Juego::RELIQUIAS_NECESARIAS) +
                        "    Llave: " + (juego.tieneLlave() ? "sí" : "no") +
                        "    Palanca: " + (juego.palancaActivada() ? "activada" : "no") +
                        "    Guardián se mueve en: " + std::to_string(juego.turnosParaGuardian());
    texto(ventana, linea, 20, 15, 18, sf::Color::White, false);

    if (pista) {
        texto(ventana, "Pista: la salida está a " + std::to_string(juego.pasosASalida()) +
                           " salas de distancia (sin contar puertas bloqueadas).",
              20, 42, 16, sf::Color(240, 200, 80), false);
    }
    texto(ventana, juego.mensaje(), 20, 600, 20, sf::Color::White, false);
    texto(ventana, "Clic en sala conectada: mover   |   H: pista   |   R: reiniciar",
          20, 640, 15, sf::Color(160, 160, 180), false);

    std::string record = archivos.mejorTurnos() > 0 ? std::to_string(archivos.mejorTurnos()) : "-";
    texto(ventana, "Récord: " + record + " turnos", 900, 640, 15, sf::Color(240, 200, 80), false);
}

void Interfaz::dibujarFin(sf::RenderWindow& ventana, const Juego& juego) {
    sf::RectangleShape velo(sf::Vector2f(1130, 680));
    velo.setFillColor(sf::Color(0, 0, 0, 170));
    ventana.draw(velo);

    bool gano = juego.estado() == Estado::Victoria;
    texto(ventana, gano ? "¡VICTORIA!" : "DERROTA", 565, 260, 64,
          gano ? sf::Color(100, 230, 120) : sf::Color(230, 80, 80), true);
    texto(ventana, juego.mensaje(), 565, 340, 22, sf::Color::White, true);
    texto(ventana, "Presiona R para jugar de nuevo", 565, 400, 24, sf::Color(240, 200, 80), true);
}

void Interfaz::dibujar(sf::RenderWindow& ventana, const Juego& juego, const Archivos& archivos, bool pista) {
    dibujarAristas(ventana, juego);
    for (int i = 0; i < static_cast<int>(posiciones_.size()); i++) dibujarSala(ventana, juego, i);
    dibujarHUD(ventana, juego, archivos, pista);
    if (juego.estado() != Estado::Jugando) dibujarFin(ventana, juego);
}
