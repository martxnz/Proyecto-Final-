#pragma once
#include <string>
#include <vector>

// lee la ayuda (texto) y guarda el record de turnos (binario)
class Archivos {
public:
    Archivos(const std::string& archivoAyuda, const std::string& archivoRecord);

    const std::vector<std::string>& ayuda() const { return ayuda_; }
    int mejorTurnos() const { return mejorTurnos_; }
    void registrarVictoria(int turnos);

private:
    void leerAyuda();
    void leerRecord();
    void guardarRecord();

    std::string archivoAyuda_;
    std::string archivoRecord_;
    std::vector<std::string> ayuda_;
    int mejorTurnos_;
};
