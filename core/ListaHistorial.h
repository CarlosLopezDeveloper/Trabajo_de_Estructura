#ifndef LISTA_HISTORIAL_H
#define LISTA_HISTORIAL_H

#include "Paciente.h"
#include <iostream>

class ListaHistorial {
private:
    struct Nodo {
        Paciente dato;
        Nodo* siguiente;
        Nodo(const Paciente& p) : dato(p), siguiente(nullptr) {}
    };

    Nodo* cabeza;
    Nodo* cola;
    int cantidad;

public:
    ListaHistorial() : cabeza(nullptr), cola(nullptr), cantidad(0) {}

    ~ListaHistorial() {
        limpiar();
    }

    // Inserción al final en O(1) gracias al puntero cola
    void agregar(const Paciente& p) {
        Nodo* nuevo = new Nodo(p);
        if (!cabeza) {
            cabeza = cola = nuevo;
        } else {
            cola->siguiente = nuevo;
            cola = nuevo;
        }
        cantidad++;
    }

    void mostrar() const {
        if (!cabeza) {
            std::cout << "  [Historial vacio]\n";
            return;
        }
        Nodo* actual = cabeza;
        while (actual) {
            std::cout << "  ID: " << actual->dato.id
                      << " | Paciente: " << actual->dato.nombre
                      << " | Gravedad: " << actual->dato.gravedad
                      << " | Especialidad: " << actual->dato.especialidad << "\n";
            actual = actual->siguiente;
        }
    }

    int size() const { return cantidad; }

    void limpiar() {
        Nodo* actual = cabeza;
        while (actual) {
            Nodo* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }
        cabeza = cola = nullptr;
        cantidad = 0;
    }
};

#endif