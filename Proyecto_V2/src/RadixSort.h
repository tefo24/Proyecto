#ifndef RADIX_SORT_H
#define RADIX_SORT_H

#include "Lista_Doble.h"

template <typename T>
class RadixSort {
private:
    struct Cubeta {
        Lista_Doble<T> datos;
        Cubeta* siguiente;

        Cubeta() {
            siguiente = nullptr;
        }
    };

public:
    // Ordena claves enteras no negativas, de menor a mayor.
    // obtenerClave indica el getter numerico del objeto T.
    bool ordenar(Lista_Doble<T>& lista, int (T::*obtenerClave)()) {
        int mayor = 0;
        Nodo<T>* aux = lista.getCabeza();

        // Encontrar la clave mayor y validar antes de mover nodos.
        while (aux != nullptr) {
            int clave = (aux->getDato().*obtenerClave)();
            if (clave < 0) {
                return false;
            }
            if (clave > mayor) {
                mayor = clave;
            }
            aux = aux->getSiguiente();
        }
        if (mayor == 0) {
            return true;
        }

        // Crear diez cubetas dinamicas para los digitos 0 a 9.
        Cubeta* primera = new Cubeta();
        Cubeta* ultima = primera;
        for (int i = 1; i < 10; i++) {
            ultima->siguiente = new Cubeta();
            ultima = ultima->siguiente;
        }

        int divisor = 1;
        while (mayor / divisor > 0) {
            // Distribuir por el digito actual, conservando el orden.
            while (!lista.estaVacia()) {
                Nodo<T>* nodo = lista.extraerInicio();
                int clave = (nodo->getDato().*obtenerClave)();
                int digito = (clave / divisor) % 10;

                Cubeta* destino = primera;
                for (int i = 0; i < digito; i++) {
                    destino = destino->siguiente;
                }
                destino->datos.insertarNodoFinal(nodo);
            }

            // Recuperar los mismos nodos, de la cubeta 0 a la 9.
            Cubeta* actual = primera;
            while (actual != nullptr) {
                while (!actual->datos.estaVacia()) {
                    lista.insertarNodoFinal(actual->datos.extraerInicio());
                }
                actual = actual->siguiente;
            }

            // Evitar desbordamiento al procesar la ultima cifra.
            if (mayor / divisor < 10) {
                break;
            }
            divisor *= 10;
        }

        // Liberar las cubetas; los nodos originales siguen en lista.
        while (primera != nullptr) {
            Cubeta* auxCubeta = primera;
            primera = primera->siguiente;
            delete auxCubeta;
        }
        return true;
    }
};

#endif
