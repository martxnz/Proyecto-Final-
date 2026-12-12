#include "ElementoSala.h"
#include "Juego.h"

void Trampa::alEntrar(Juego& juego) { juego.perderVida(); }

std::string Trampa::etiqueta() const { return nombre_; }

void ObjetoRecolectable::alEntrar(Juego& juego) {
    if (usado_) return;
    usado_ = true;
    juego.agregarObjeto(nombre_);
}

std::string ObjetoRecolectable::etiqueta() const { return usado_ ? "" : "Objeto: " + nombre_; }

void Palanca::alEntrar(Juego& juego) {
    if (usado_) return;
    usado_ = true;
    juego.activarPalanca();
}

std::string Palanca::etiqueta() const { return usado_ ? "" : nombre_; }
