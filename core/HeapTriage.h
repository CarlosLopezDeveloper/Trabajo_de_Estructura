#ifndef HEAP_TRIAGE_H
#define HEAP_TRIAGE_H

#include "Paciente.h"
#include <stdexcept>
#include <iostream>

class HeapTriage {
private:
    Paciente* datos;
    int capacidad;
    int tamano;

    void redimensionar() {
        int nuevaCapacidad = capacidad * 2;
        Paciente* nuevoArreglo = new Paciente[nuevaCapacidad];
        for (int i = 0; i < tamano; i++) {
            nuevoArreglo[i] = datos[i];
        }
        delete[] datos;
        datos = nuevoArreglo;
        capacidad = nuevaCapacidad;
    }

    void flotar(int indice) {
        while (indice > 0) {
            int padre = (indice - 1) / 2;
            if (datos[indice].tieneMayorPrioridadQue(datos[padre])) {
                Paciente temp = datos[indice];
                datos[indice] = datos[padre];
                datos[padre] = temp;
                indice = padre;
            } else {
                break;
            }
        }
    }

    void hundir(int indice) {
        while (true) {
            int izq = 2 * indice + 1;
            int der = 2 * indice + 2;
            int mayor = indice;

            if (izq < tamano && datos[izq].tieneMayorPrioridadQue(datos[mayor])) {
                mayor = izq;
            }
            if (der < tamano && datos[der].tieneMayorPrioridadQue(datos[mayor])) {
                mayor = der;
            }
            if (mayor != indice) {
                Paciente temp = datos[indice];
                datos[indice] = datos[mayor];
                datos[mayor] = temp;
                indice = mayor;
            } else {
                break;
            }
        }
    }

public:
    HeapTriage(int capInicial = 16) : capacidad(capInicial), tamano(0) {
        datos = new Paciente[capacidad];
    }

    ~HeapTriage() {
        delete[] datos;
    }

    // Inserción en O(log n)
    void insertar(const Paciente& p) {
        if (tamano == capacidad) {
            redimensionar();
        }
        datos[tamano] = p;
        flotar(tamano);
        tamano++;
    }

    // Extracción del más grave en O(log n)
    Paciente extraerMaximo() {
        if (estaVacio()) {
            throw std::runtime_error("No hay pacientes en triage");
        }
        Paciente maximo = datos[0];
        datos[0] = datos[tamano - 1];
        tamano--;
        if (tamano > 0) {
            hundir(0);
        }
        return maximo;
    }

    const Paciente& verMaximo() const {
        if (estaVacio()) {
            throw std::runtime_error("No hay pacientes en triage");
        }
        return datos[0];
    }

    bool estaVacio() const { return tamano == 0; }
    int size() const { return tamano; }
};

#endif