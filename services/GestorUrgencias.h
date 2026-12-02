#ifndef GESTOR_URGENCIAS_H
#define GESTOR_URGENCIAS_H

#include "../core/HeapTriage.h"
#include "../core/ListaHistorial.h"
#include "../core/ColaEspecialidad.h"
#include <iostream>

class GestorUrgencias {
private:
    HeapTriage colaPrioridad;
    ListaHistorial historialAtendidos;
    ColaEspecialidad colaCardiologia;
    ColaEspecialidad colaTraumatologia;
    ColaEspecialidad colaGeneral;
    int contadorLlegadas;

public:
    GestorUrgencias()
        : colaCardiologia("Cardiologia"),
          colaTraumatologia("Traumatologia"),
          colaGeneral("Medicina General"),
          contadorLlegadas(0) {}

    void registrarPaciente(int id, const std::string& nombre, int gravedad, const std::string& especialidad) {
        if (gravedad < 1) gravedad = 1;
        if (gravedad > 5) gravedad = 5;

        contadorLlegadas++;
        Paciente p(id, nombre, gravedad, contadorLlegadas, especialidad);

        // 1. Entra al Heap global de triage O(log n)
        colaPrioridad.insertar(p);

        // 2. Se deriva también a la cola FIFO de su especialidad O(1)
        if (especialidad == "Cardiologia") {
            colaCardiologia.encolar(p);
        } else if (especialidad == "Traumatologia") {
            colaTraumatologia.encolar(p);
        } else {
            colaGeneral.encolar(p);
        }
    }

    bool atenderSiguientePrioritario(Paciente& atendido) {
        if (colaPrioridad.estaVacio()) {
            return false;
        }
        // Extrae el de mayor gravedad en O(log n)
        atendido = colaPrioridad.extraerMaximo();
        // Guarda en lista enlazada de historial en O(1)
        historialAtendidos.agregar(atendido);
        return true;
    }

    bool atenderPorEspecialidad(const std::string& especialidad, Paciente& atendido) {
        ColaEspecialidad* colaDestino = &colaGeneral;
        if (especialidad == "Cardiologia") colaDestino = &colaCardiologia;
        else if (especialidad == "Traumatologia") colaDestino = &colaTraumatologia;

        if (colaDestino->estaVacia()) return false;

        atendido = colaDestino->desencolar();
        historialAtendidos.agregar(atendido);
        return true;
    }

    void mostrarEstadoActual() const {
        std::cout << "\n--- ESTADO ACTUAL DE URGENCIAS ---\n";
        std::cout << "Pacientes en Heap de Triage: " << colaPrioridad.size() << "\n";
        if (!colaPrioridad.estaVacio()) {
            const Paciente& sig = colaPrioridad.verMaximo();
            std::cout << "Proximo critico a atender: " << sig.nombre
                      << " (Gravedad " << sig.gravedad << " - " << sig.especialidad << ")\n";
        }
        colaCardiologia.mostrar();
        colaTraumatologia.mostrar();
        colaGeneral.mostrar();
    }

    void mostrarHistorial() const {
        std::cout << "\n--- HISTORIAL DE PACIENTES ATENDIDOS (" << historialAtendidos.size() << ") ---\n";
        historialAtendidos.mostrar();
    }
};

#endif