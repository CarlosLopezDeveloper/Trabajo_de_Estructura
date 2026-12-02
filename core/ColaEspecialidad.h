#ifndef COLA_ESPECIALIDAD_H
#define COLA_ESPECIALIDAD_H

#include "Paciente.h"
#include <iostream>
#include <stdexcept>

class ColaEspecialidad {
private:
    struct Nodo {
        Paciente dato;
        Nodo* siguiente;
        Nodo(const Paciente& p) : dato(p), siguiente(nullptr) {}
    };

    Nodo* frente;
    Nodo* finalCola;
    int cantidad;
    std::string nombreEspecialidad;

public:
    ColaEspecialidad(const std::string& nombre = "General")
        : frente(nullptr), finalCola(nullptr), cantidad(0), nombreEspecialidad(nombre) {}

    ~ColaEspecialidad() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    // Encolar en O(1)
    void encolar(const Paciente& p) {
        Nodo* nuevo = new Nodo(p);
        if (!frente) {
            frente = finalCola = nuevo;
        } else {
            finalCola->siguiente = nuevo;
            finalCola = nuevo;
        }
        cantidad++;
    }

    // Desencolar en O(1)
    Paciente desencolar() {
        if (estaVacia()) {
            throw std::runtime_error("Cola de especialidad vacia");
        }
        Nodo* temp = frente;
        Paciente p = temp->dato;
        frente = frente->siguiente;
        if (!frente) {
            finalCola = nullptr;
        }
        delete temp;
        cantidad--;
        return p;
    }

    bool estaVacia() const { return frente == nullptr; }
    int size() const { return cantidad; }
    std::string getNombre() const { return nombreEspecialidad; }

    void mostrar() const {
        std::cout << "  Especialidad [" << nombreEspecialidad << "] (" << cantidad << " en espera):\n";
        if (!frente) {
            std::cout << "    (Sin pacientes)\n";
            return;
        }
        Nodo* actual = frente;
        while (actual) {
            std::cout << "    -> ID: " << actual->dato.id << " | " << actual->dato.nombre
                      << " (Gravedad: " << actual->dato.gravedad << ")\n";
            actual = actual->siguiente;
        }
    }
};

#endif