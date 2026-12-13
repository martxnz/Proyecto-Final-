#include "Archivos.h"
#include <fstream>

Archivos::Archivos(const std::string& archivoAyuda, const std::string& archivoRecord)
    : archivoAyuda_(archivoAyuda), archivoRecord_(archivoRecord), mejorTurnos_(0) {
    leerAyuda();
    leerRecord();
}

void Archivos::leerAyuda() {
    std::ifstream archivo(archivoAyuda_);
    if (!archivo.is_open()) {
        ayuda_.push_back("No se encontró el archivo de ayuda.");
        return;
    }
    std::string linea;
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        ayuda_.push_back(linea);
    }
    archivo.close();
}

void Archivos::leerRecord() {
    std::ifstream archivo(archivoRecord_, std::ios::binary);
    if (!archivo.is_open()) return;
    if (!archivo.read(reinterpret_cast<char*>(&mejorTurnos_), sizeof(mejorTurnos_))) mejorTurnos_ = 0;
    archivo.close();
}

void Archivos::guardarRecord() {
    std::ofstream archivo(archivoRecord_, std::ios::binary | std::ios::trunc);
    if (!archivo.is_open()) return;
    archivo.write(reinterpret_cast<const char*>(&mejorTurnos_), sizeof(mejorTurnos_));
    archivo.close();
}

void Archivos::registrarVictoria(int turnos) {
    if (mejorTurnos_ == 0 || turnos < mejorTurnos_) {
        mejorTurnos_ = turnos;
        guardarRecord();
    }
}
