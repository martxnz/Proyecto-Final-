#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Archivos.h"
#include "Juego.h"

class Interfaz {
public:
    Interfaz();
    bool cargarFuente(const std::string& ruta);
    int salaEnPunto(float x, float y) const;
    void dibujarMenu(sf::RenderWindow& ventana, const Archivos& archivos);
    void dibujar(sf::RenderWindow& ventana, const Juego& juego, const Archivos& archivos, bool pista);

private:
    void texto(sf::RenderWindow& ventana, const std::string& s, float x, float y,
               unsigned tam, sf::Color color, bool centrado);
    void dibujarAristas(sf::RenderWindow& ventana, const Juego& juego);
    void dibujarSala(sf::RenderWindow& ventana, const Juego& juego, int i);
    void dibujarHUD(sf::RenderWindow& ventana, const Juego& juego, const Archivos& archivos, bool pista);
    void dibujarFin(sf::RenderWindow& ventana, const Juego& juego);

    sf::Font fuente_;
    std::vector<sf::Vector2f> posiciones_;
};
