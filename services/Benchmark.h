#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "../core/HeapTriage.h"
#include <chrono>
#include <iostream>
#include <iomanip>
#include <cstdlib>

// Versión Inicial (Fuerza bruta): Lista enlazada ordenada - Inserción O(n)
class ListaOrdenadaInicial {
private:
    struct Nodo {
        Paciente dato;
        Nodo* siguiente;
        Nodo(const Paciente& p) : dato(p), siguiente(nullptr) {}
    };
    Nodo* cabeza;

public:
    ListaOrdenadaInicial() : cabeza(nullptr) {}
    ~ListaOrdenadaInicial() {
        while (cabeza) {
            Nodo* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }

    // Inserción ordenada O(n)
    void insertar(const Paciente& p) {
        Nodo* nuevo = new Nodo(p);
        if (!cabeza || p.tieneMayorPrioridadQue(cabeza->dato)) {
            nuevo->siguiente = cabeza;
            cabeza = nuevo;
            return;
        }
        Nodo* actual = cabeza;
        while (actual->siguiente && !p.tieneMayorPrioridadQue(actual->siguiente->dato)) {
            actual = actual->siguiente;
        }
        nuevo->siguiente = actual->siguiente;
        actual->siguiente = nuevo;
    }

    // Extracción O(1)
    Paciente extraerMaximo() {
        Nodo* temp = cabeza;
        Paciente p = temp->dato;
        cabeza = cabeza->siguiente;
        delete temp;
        return p;
    }
};

class Benchmark {
public:
    static void ejecutarComparativa() {
        int tamanos[] = {1000, 10000, 30000};

        std::cout << "\n====================================================================\n";
        std::cout << "  BENCHMARK: LISTA ORDENADA O(n) vs. MAX-HEAP O(log n) (std::chrono)\n";
        std::cout << "====================================================================\n";
        std::cout << std::left << std::setw(15) << "N Pacientes"
                  << std::setw(25) << "Inicial Lista (ms)"
                  << std::setw(25) << "Optimizado Heap (ms)"
                  << "Mejora\n";
        std::cout << "--------------------------------------------------------------------\n";

        for (int n : tamanos) {
            Paciente* muestra = new Paciente[n];
            for (int i = 0; i < n; i++) {
                muestra[i] = Paciente(i + 1, "Paciente", (i % 5) + 1, i + 1, "General");
            }

            // Medición Versión Inicial (Lista Ordenada)
            ListaOrdenadaInicial lista;
            auto iniLista = std::chrono::high_resolution_clock::now();
            for (int i = 0; i < n; i++) lista.insertar(muestra[i]);
            for (int i = 0; i < n; i++) lista.extraerMaximo();
            auto finLista = std::chrono::high_resolution_clock::now();
            double tiempoLista = std::chrono::duration<double, std::milli>(finLista - iniLista).count();

            // Medición Versión Optimizada (Max-Heap)
            HeapTriage heap;
            auto iniHeap = std::chrono::high_resolution_clock::now();
            for (int i = 0; i < n; i++) heap.insertar(muestra[i]);
            for (int i = 0; i < n; i++) heap.extraerMaximo();
            auto finHeap = std::chrono::high_resolution_clock::now();
            double tiempoHeap = std::chrono::duration<double, std::milli>(finHeap - iniHeap).count();

            double factor = (tiempoHeap > 0) ? (tiempoLista / tiempoHeap) : 0;

            std::cout << std::left << std::setw(15) << n
                      << std::setw(25) << std::fixed << std::setprecision(3) << tiempoLista
                      << std::setw(25) << std::fixed << std::setprecision(3) << tiempoHeap
                      << std::fixed << std::setprecision(1) << factor << "x mas rapido\n";

            delete[] muestra;
        }
        std::cout << "====================================================================\n";
    }
};

#endif