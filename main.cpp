#include <iostream>
#include <SFML/Graphics.hpp>
#include "Archivos.h"
#include "Interfaz.h"
#include "Juego.h"

int main() {
    sf::RenderWindow ventana(sf::VideoMode(1130, 680), "El templo de las reliquias");
    ventana.setFramerateLimit(60);

    Interfaz interfaz;
    if (!interfaz.cargarFuente("assets/fuente.ttf")) {
        std::cerr << "no se encontro assets/fuente.ttf\n";
        return 1;
    }

    Juego juego;
    Archivos archivos("assets/ayuda.txt", "record.dat");
    bool enMenu = true;
    bool pista = false;
    bool registrada = false;

    while (ventana.isOpen()) {
        sf::Event evento;
        while (ventana.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) {
                ventana.close();
            } else if (evento.type == sf::Event::KeyPressed) {
                if (evento.key.code == sf::Keyboard::Enter && enMenu) {
                    enMenu = false;
                } else if (evento.key.code == sf::Keyboard::R) {
                    juego.reiniciar();
                    pista = false;
                    registrada = false;
                    enMenu = false;
                } else if (evento.key.code == sf::Keyboard::H) {
                    pista = !pista;
                }
            } else if (evento.type == sf::Event::MouseButtonPressed &&
                       evento.mouseButton.button == sf::Mouse::Left && !enMenu) {
                int sala = interfaz.salaEnPunto(static_cast<float>(evento.mouseButton.x),
                                                static_cast<float>(evento.mouseButton.y));
                if (sala != -1) juego.mover(sala);
                if (juego.estado() == Estado::Victoria && !registrada) {
                    archivos.registrarVictoria(juego.turnos());
                    registrada = true;
                }
            }
        }

        ventana.clear(sf::Color(25, 25, 35));
        if (enMenu) interfaz.dibujarMenu(ventana, archivos);
        else interfaz.dibujar(ventana, juego, archivos, pista);
        ventana.display();
    }
    return 0;
}
