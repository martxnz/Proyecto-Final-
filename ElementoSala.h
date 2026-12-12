#pragma once
#include <string>

class Juego;

// clase base abstracta: lo que hay dentro de una sala
class ElementoSala {
public:
    explicit ElementoSala(const std::string& nombre) : nombre_(nombre), usado_(false) {}
    virtual ~ElementoSala() {}

    virtual void alEntrar(Juego& juego) = 0;
    virtual std::string etiqueta() const = 0;

protected:
    std::string nombre_;
    bool usado_;
};

class Trampa : public ElementoSala {
public:
    Trampa() : ElementoSala("Trampa") {}
    void alEntrar(Juego& juego) override;
    std::string etiqueta() const override;
};

class ObjetoRecolectable : public ElementoSala {
public:
    explicit ObjetoRecolectable(const std::string& nombre) : ElementoSala(nombre) {}
    void alEntrar(Juego& juego) override;
    std::string etiqueta() const override;
};

class Palanca : public ElementoSala {
public:
    Palanca() : ElementoSala("Palanca") {}
    void alEntrar(Juego& juego) override;
    std::string etiqueta() const override;
};
