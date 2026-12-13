#ifndef ARBOL_RADIX_H
#define ARBOL_RADIX_H

#include "NodoRadix.h"

template <typename T>
class ArbolRadix {
private:
    NodoRadix<T>* raiz;

    // Numero de caracteres iniciales iguales.
    std::size_t prefijoComun(const std::string& a, const std::string& b) {
        const char* p = a.c_str();
        const char* q = b.c_str();
        std::size_t cantidad = 0;
        while (*p != '\0' && *q != '\0' && *p == *q) {
            cantidad++;
            p++;
            q++;
        }
        return cantidad;
    }

    // Libera solo los nodos del indice, no los de la lista doble.
    void liberar(NodoRadix<T>* nodo) {
        while (nodo != nullptr) {
            NodoRadix<T>* siguiente = nodo->hermano;
            liberar(nodo->hijo);
            delete nodo;
            nodo = siguiente;
        }
    }

    NodoRadix<T>* localizar(std::string clave, bool permitirPrefijo) {
        NodoRadix<T>* actual = raiz;
        while (!clave.empty()) {
            NodoRadix<T>* hijo = actual->hijo;
            while (hijo != nullptr &&
                   hijo->prefijo.front() != clave.front()) {
                hijo = hijo->hermano;
            }
            if (hijo == nullptr) {
                return nullptr;
            }
            std::size_t comunes = prefijoComun(clave, hijo->prefijo);
            if (comunes < hijo->prefijo.size()) {
                if (permitirPrefijo && comunes == clave.size()) {
                    return hijo;
                }
                return nullptr;
            }
            clave = clave.substr(comunes);
            actual = hijo;
        }
        return actual;
    }

    // Evita copiar el arbol y compartir accidentalmente sus nodos.
    ArbolRadix(const ArbolRadix<T>&) = delete;
    ArbolRadix<T>& operator=(const ArbolRadix<T>&) = delete;

public:
    ArbolRadix() {
        raiz = new NodoRadix<T>("");
    }

    ~ArbolRadix() {
        liberar(raiz);
    }

    bool insertar(std::string clave, Nodo<T>* dato) {
        if (clave.empty() || dato == nullptr) {
            return false;
        }
        NodoRadix<T>* actual = raiz;
        while (!clave.empty()) {
            NodoRadix<T>* hijo = actual->hijo;
            while (hijo != nullptr &&
                   hijo->prefijo.front() != clave.front()) {
                hijo = hijo->hermano;
            }

            // No existe una rama con ese caracter inicial.
            if (hijo == nullptr) {
                NodoRadix<T>* nuevo = new NodoRadix<T>(clave, dato);
                nuevo->hermano = actual->hijo;
                actual->hijo = nuevo;
                return true;
            }

            std::size_t comunes = prefijoComun(clave, hijo->prefijo);
            if (comunes == hijo->prefijo.size()) {
                clave = clave.substr(comunes);
                actual = hijo;
            } else {
                // Dividir la rama cuando solo coincide una parte.
                NodoRadix<T>* anterior = new NodoRadix<T>(
                    hijo->prefijo.substr(comunes), hijo->dato);
                anterior->hijo = hijo->hijo;
                hijo->prefijo = hijo->prefijo.substr(0, comunes);
                hijo->dato = nullptr;
                hijo->hijo = anterior;

                clave = clave.substr(comunes);
                if (clave.empty()) {
                    hijo->dato = dato;
                } else {
                    anterior->hermano = new NodoRadix<T>(clave, dato);
                }
                return true;
            }
        }

        // La clave completa ya existe si tiene un dato asociado.
        if (actual->dato != nullptr) {
            return false;
        }
        actual->dato = dato;
        return true;
    }

    // Devuelve el nodo original de la lista, no una copia.
    Nodo<T>* buscar(std::string clave) {
        if (clave.empty()) {
            return nullptr;
        }
        NodoRadix<T>* nodo = localizar(clave, false);
        if (nodo == nullptr) {
            return nullptr;
        }
        return nodo->dato;
    }

    // Devuelve la rama que contiene las claves con ese prefijo.
    // Sus hermanos no forman parte del resultado.
    NodoRadix<T>* buscarPrefijo(std::string prefijo) {
        return localizar(prefijo, true);
    }
};

#endif
