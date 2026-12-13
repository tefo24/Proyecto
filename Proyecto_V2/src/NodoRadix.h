#ifndef NODO_RADIX_H
#define NODO_RADIX_H

#include <string>
#include "Nodo.h"

template <typename T>
class NodoRadix {
public:
    std::string prefijo;
    Nodo<T>* dato;
    NodoRadix<T>* hijo;
    NodoRadix<T>* hermano;

    NodoRadix(std::string prefijo, Nodo<T>* dato = nullptr) {
        this->prefijo = prefijo;
        this->dato = dato;
        hijo = nullptr;
        hermano = nullptr;
    }
};

#endif
