#ifndef TABLA_HASH_H
#define TABLA_HASH_H

#include <string>
#include "Lista_Doble.h"

class TablaHash
{
public:
   TablaHash(int tamanio);
   ~TablaHash();
   int funcionHash(std::string clave);
   bool insertar(std::string clave);
   bool contiene(std::string clave);
   bool eliminar(std::string clave);
   void imprimir(void);

private:
   int tamanio;
   Lista_Doble<std::string>* cubetas;
   TablaHash(const TablaHash&) = delete;
   TablaHash& operator=(const TablaHash&) = delete;
};

#endif
