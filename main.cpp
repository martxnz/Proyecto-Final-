#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow ventana(sf::VideoMode(1130, 680), "El templo de las reliquias");
    ventana.setFramerateLimit(60);

    while (ventana.isOpen()) {
        sf::Event evento;
        while (ventana.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) ventana.close();
        }
        ventana.clear(sf::Color(25, 25, 35));
        ventana.display();
    }
    return 0;
}