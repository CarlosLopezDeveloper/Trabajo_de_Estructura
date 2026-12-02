#ifndef MENU_CONSOLA_H
#define MENU_CONSOLA_H

#include "../services/GestorUrgencias.h"
#include "../services/Benchmark.h"
#include <iostream>
#include <limits>

class MenuConsola {
private:
    GestorUrgencias gestor;
    int siguienteId;

    void limpiarBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

public:
    MenuConsola() : siguienteId(100) {}

    void iniciar() {
        int opcion = -1;
        while (opcion != 0) {
            std::cout << "\n=== SISTEMA DE GESTION DE URGENCIAS (TRIAGE) ===\n";
            std::cout << "1. Registrar ingreso de paciente\n";
            std::cout << "2. Atender siguiente paciente por PRIORIDAD (Heap)\n";
            std::cout << "3. Atender paciente por ESPECIALIDAD (Cola FIFO)\n";
            std::cout << "4. Ver estado actual de salas y colas\n";
            std::cout << "5. Ver historial de pacientes atendidos (Lista Enlazada)\n";
            std::cout << "6. Ejecutar Benchmark de complejidad (std::chrono)\n";
            std::cout << "0. Salir\n";
            std::cout << "Seleccione una opcion: ";

            if (!(std::cin >> opcion)) {
                limpiarBuffer();
                std::cout << "Entrada invalida. Intente nuevamente.\n";
                continue;
            }
            limpiarBuffer();

            switch (opcion) {
                case 1: registrarUI(); break;
                case 2: atenderPrioridadUI(); break;
                case 3: atenderEspecialidadUI(); break;
                case 4: gestor.mostrarEstadoActual(); break;
                case 5: gestor.mostrarHistorial(); break;
                case 6: Benchmark::ejecutarComparativa(); break;
                case 0: std::cout << "Cerrando sistema y liberando memoria...\n"; break;
                default: std::cout << "Opcion no reconocida.\n";
            }
        }
    }

private:
    void registrarUI() {
        std::string nombre;
        int gravedad = 1, espOpcion = 3;

        std::cout << "Nombre del paciente: ";
        std::getline(std::cin, nombre);

        std::cout << "Nivel de gravedad (1=Leve, 2=Moderado, 3=Urgente, 4=Emergencia, 5=Critico): ";
        std::cin >> gravedad;
        limpiarBuffer();

        std::cout << "Especialidad (1=Cardiologia, 2=Traumatologia, 3=Medicina General): ";
        std::cin >> espOpcion;
        limpiarBuffer();

        std::string especialidad = "Medicina General";
        if (espOpcion == 1) especialidad = "Cardiologia";
        else if (espOpcion == 2) especialidad = "Traumatologia";

        siguienteId++;
        gestor.registrarPaciente(siguienteId, nombre, gravedad, especialidad);
        std::cout << "-> Paciente #" << siguienteId << " registrado exitosamente.\n";
    }

    void atenderPrioridadUI() {
        Paciente p;
        if (gestor.atenderSiguientePrioritario(p)) {
            std::cout << "-> ATENDIENDO (Prioridad): " << p.nombre
                      << " | Gravedad: " << p.gravedad
                      << " | Especialidad: " << p.especialidad << "\n";
        } else {
            std::cout << "-> No hay pacientes pendientes en triage.\n";
        }
    }

    void atenderEspecialidadUI() {
        int espOpcion = 3;
        std::cout << "Especialidad a atender (1=Cardiologia, 2=Traumatologia, 3=Medicina General): ";
        std::cin >> espOpcion;
        limpiarBuffer();

        std::string especialidad = "Medicina General";
        if (espOpcion == 1) especialidad = "Cardiologia";
        else if (espOpcion == 2) especialidad = "Traumatologia";

        Paciente p;
        if (gestor.atenderPorEspecialidad(especialidad, p)) {
            std::cout << "-> ATENDIENDO (" << especialidad << "): " << p.nombre
                      << " | Gravedad: " << p.gravedad << "\n";
        } else {
            std::cout << "-> No hay pacientes en espera para " << especialidad << ".\n";
        }
    }
};

#endif