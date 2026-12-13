#include "TablaHash.h"
#include <iostream>

TablaHash::TablaHash(int tamanio)
{
   this->tamanio = tamanio;
   cubetas = new Lista_Doble<std::string>[tamanio];
}

TablaHash::~TablaHash()
{
   delete[] cubetas;
}

int TablaHash::funcionHash(std::string clave)
{
   int valor = 0;
   const char* p = clave.c_str();
   while (*p != '\0')
   {
      valor = (valor * 31 + (unsigned char)*p) % tamanio;
      p++;
   }
   return valor;
}

bool TablaHash::insertar(std::string clave)
{
   if (contiene(clave))
   {
      return false;
   }
   (cubetas + funcionHash(clave))->insertarFinal(clave);
   return true;
}

bool TablaHash::contiene(std::string clave)
{
   return (cubetas + funcionHash(clave))->buscar(clave) != nullptr;
}

bool TablaHash::eliminar(std::string clave)
{
   return (cubetas + funcionHash(clave))->eliminar(clave);
}

void TablaHash::imprimir(void)
{
   for (int i = 0; i < tamanio; i++)
   {
      std::cout << "   [" << i << "] ";
      Nodo<std::string>* aux = (cubetas + i)->getCabeza();
      if (aux == nullptr)
      {
         std::cout << "vacia";
      }
      while (aux != nullptr)
      {
         std::cout << aux->getDato();
         if (aux->getSiguiente() != nullptr)
         {
            std::cout << " -> ";
         }
         aux = aux->getSiguiente();
      }
      std::cout << std::endl;
   }
}
