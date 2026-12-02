#ifndef PACIENTE_H
#define PACIENTE_H

#include <string>

struct Paciente {
    int id;
    std::string nombre;
    int gravedad;           // 1 (Leve) a 5 (Crítico / Resucitación)
    int ordenLlegada;       // Desempate FIFO a igual gravedad
    std::string especialidad;

    Paciente() : id(0), nombre(""), gravedad(1), ordenLlegada(0), especialidad("") {}

    Paciente(int _id, const std::string& _nombre, int _gravedad, int _orden, const std::string& _esp)
        : id(_id), nombre(_nombre), gravedad(_gravedad), ordenLlegada(_orden), especialidad(_esp) {}

    // Comparador de prioridad: mayor gravedad primero; si empatan, menor ordenLlegada primero
    bool tieneMayorPrioridadQue(const Paciente& otro) const {
        if (gravedad != otro.gravedad) {
            return gravedad > otro.gravedad;
        }
        return ordenLlegada < otro.ordenLlegada;
    }
};

#endif