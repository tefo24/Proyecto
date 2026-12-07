/***********************************************************************
 * Module:  Docente.cpp
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:37:33
 * Purpose: Implementation of the class Docente
 ***********************************************************************/

#include "Asignatura.h"
#include "Docente.h"
#include <iostream>

////////////////////////////////////////////////////////////////////////
// Name:       Docente::getAsignaturas()
// Purpose:    Implementation of Docente::getAsignaturas()
// Return:     Lista_Doble<Asignatura>
////////////////////////////////////////////////////////////////////////

Lista_Doble<Asignatura> Docente::getAsignaturas(void)
{
   return asignaturas;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::Docente()
// Purpose:    Implementation of Docente::Docente()
// Return:     
////////////////////////////////////////////////////////////////////////

Docente::Docente()
{
   asignatura = NULL;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::~Docente()
// Purpose:    Implementation of Docente::~Docente()
// Return:     
////////////////////////////////////////////////////////////////////////

Docente::~Docente()
{
   // TODO : implement
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::getCorreo()
// Purpose:    Implementation of Docente::getCorreo()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

std::string Docente::getCorreo(void)
{
   return correo;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::setCorreo(std::string newCorreo)
// Purpose:    Implementation of Docente::setCorreo()
// Parameters:
// - newCorreo
// Return:     void
////////////////////////////////////////////////////////////////////////

void Docente::setCorreo(std::string newCorreo)
{
   correo = newCorreo;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::franjaOcupada(std::string dia, int franja)
// Purpose:    Implementation of Docente::franjaOcupada()
// Parameters:
// - dia
// - franja
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Docente::franjaOcupada(std::string dia, int franja)
{
   Nodo<Asignatura>* actual = asignaturas.getCabeza();
   while (actual != nullptr)
   {
      Nodo<Horario>* aux = actual->getDato().getHorarios().getCabeza();
      while (aux != nullptr)
      {
         if (aux->getDato().getDia() == dia && aux->getDato().getFranja() == franja)
         {
            return true;
         }
         aux = aux->getSiguiente();
      }
      actual = actual->getSiguiente();
   }
   return false;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::contarFranjasDia(std::string dia)
// Purpose:    Implementation of Docente::contarFranjasDia()
// Parameters:
// - dia
// Return:     int
////////////////////////////////////////////////////////////////////////

int Docente::contarFranjasDia(std::string dia)
{
   int contador = 0;
   Nodo<Asignatura>* actual = asignaturas.getCabeza();
   while (actual != nullptr)
   {
      Nodo<Horario>* aux = actual->getDato().getHorarios().getCabeza();
      while (aux != nullptr)
      {
         if (aux->getDato().getDia() == dia)
         {
            contador++;
         }
         aux = aux->getSiguiente();
      }
      actual = actual->getSiguiente();
   }
   return contador;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::Docente(std::string cedula, std::string nombre, std::string apellido, std::string correo)
// Purpose:    Implementation of Docente::Docente()
// Parameters:
// - cedula
// - nombre
// - apellido
// - correo
// Return:     
////////////////////////////////////////////////////////////////////////

Docente::Docente(std::string cedula, std::string nombre, std::string apellido, std::string correo)
   : Persona(cedula, nombre, apellido)
{
   this->correo = correo;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::operator==(Docente otro)
// Purpose:    Implementation of Docente::operator==()
// Parameters:
// - otro
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Docente::operator==(Docente otro)
{
   return cedula == otro.cedula;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::imprimir()
// Purpose:    Implementation of Docente::imprimir()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Docente::imprimir(void)
{
   imprimirDatosPersonales();
   std::cout << "   Correo  : " << correo << std::endl;
   std::cout << "   Asignaturas:" << std::endl;
   if (asignaturas.estaVacia())
   {
      std::cout << "      (sin asignaturas asignadas)" << std::endl;
   }
   else
   {
      Nodo<Asignatura>* actual = asignaturas.getCabeza();
      while (actual != nullptr)
      {
         std::cout << "      NRC " << actual->getDato().getNrc() << " - " << actual->getDato().getNombre() << std::endl;
         actual = actual->getSiguiente();
      }
   }
   std::cout << "   ------------------------------" << std::endl;
}