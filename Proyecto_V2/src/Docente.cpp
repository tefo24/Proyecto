/***********************************************************************
 * Module:  Docente.cpp
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:37:33
 * Purpose: Implementation of the class Docente
 ***********************************************************************/

#include "Asignatura.h"
#include "Docente.h"
#include <iostream>
#include "Calendario.h"

////////////////////////////////////////////////////////////////////////
// Name:       Docente::getAsignaturas()
// Purpose:    Implementation of Docente::getAsignaturas()
// Return:     Lista_Doble<Asignatura>
////////////////////////////////////////////////////////////////////////

Lista_Doble<Asignatura>& Docente::getAsignaturas(void)
{
   return asignaturas;
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::Docente()
// Purpose:    Implementation of Docente::Docente()
// Return:     
////////////////////////////////////////////////////////////////////////

Docente::Docente() : Persona()
{
   correo = "";
}

////////////////////////////////////////////////////////////////////////
// Name:       Docente::~Docente()
// Purpose:    Implementation of Docente::~Docente()
// Return:     
////////////////////////////////////////////////////////////////////////

Docente::~Docente()
{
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
         std::cout << "      NRC " << actual->getDato().getNrcTexto() << " - " << actual->getDato().getNombre() << std::endl;
         actual = actual->getSiguiente();
      }
   }
   std::cout << "   ------------------------------" << std::endl;
}

// Las asignaturas antiguas sin sede definida se consideran ocupadas
// cuando coincide su horario, para no permitir cruces por falta de datos.
static bool sedeConocida(std::string sede)
{
   return sede == "Matriz" || sede == "Latacunga" || sede == "Santo Domingo";
}

static bool claseEnFecha(Asignatura& asignatura, Horario& horario, Fecha fecha)
{
   if (!horario.coincideFecha(fecha))
      return false;

   if (!sedeConocida(asignatura.getSede()))
      return true;

   Calendario calendario(asignatura.getSede());
   return calendario.esLaboral(fecha);
}

bool Docente::franjaOcupada(Fecha fecha, int franja)
{
   Nodo<Asignatura>* actual = asignaturas.getCabeza();
   while (actual != nullptr)
   {
      Asignatura& asignatura = actual->getDato();
      Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
      while (aux != nullptr)
      {
         Horario& horario = aux->getDato();
         if (horario.getFranja() == franja && claseEnFecha(asignatura, horario, fecha))
            return true;
         aux = aux->getSiguiente();
      }
      actual = actual->getSiguiente();
   }
   return false;
}

int Docente::contarFranjasDia(Fecha fecha)
{
   int contador = 0;
   Nodo<Asignatura>* actual = asignaturas.getCabeza();
   while (actual != nullptr)
   {
      Asignatura& asignatura = actual->getDato();
      Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
      while (aux != nullptr)
      {
         if (claseEnFecha(asignatura, aux->getDato(), fecha))
            contador++;
         aux = aux->getSiguiente();
      }
      actual = actual->getSiguiente();
   }
   return contador;
}

int Docente::cargaHorariaDia(Fecha fecha)
{
   return contarFranjasDia(fecha) * 2;
}

// Comprueba toda la asignatura antes de modificar las listas.
bool Docente::puedeAsignar(Asignatura& asignatura, bool mostrarError)
{
   if (asignaturas.buscar(asignatura) != nullptr)
   {
      if (mostrarError) std::cout << "Esa asignatura ya esta asignada a este docente\n";
      return false;
   }
   if (asignatura.getHorarios().estaVacia())
   {
      if (mostrarError) std::cout << "La asignatura no tiene horarios\n";
      return false;
   }
   Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
   while (aux != nullptr)
   {
      Horario& horario = aux->getDato();
      if (horario.estaOcupado())
      {
         if (mostrarError) std::cout << "La asignatura ya tiene docente asignado\n";
         return false;
      }
      if (!horario.coincideFecha(horario.getFecha()))
      {
         if (mostrarError) std::cout << "Horario invalido\n";
         return false;
      }
      // Un horario semanal debe tener al menos una fecha de clases.
      Fecha fecha = horario.getFecha();
      bool hayClase = false;
      while (fecha.estaEnPeriodo())
      {
         if (claseEnFecha(asignatura, horario, fecha))
         {
            hayClase = true;
            break;
         }
         if (!horario.esSemanal()) break;
         fecha = fecha.sumarDias(7);
      }
      if (!hayClase)
      {
         if (mostrarError) std::cout << "El horario no tiene dias laborales\n";
         return false;
      }
      aux = aux->getSiguiente();
   }

   // Revisar cada fecha del periodo, no solo el nombre del dia.
   Fecha fecha(21, 9, 2026);
   while (fecha.estaEnPeriodo())
   {
      int nuevas = 0;
      aux = asignatura.getHorarios().getCabeza();
      while (aux != nullptr)
      {
         Horario& horario = aux->getDato();
         if (claseEnFecha(asignatura, horario, fecha))
         {
            nuevas++;
            if (franjaOcupada(fecha, horario.getFranja()))
            {
               if (mostrarError)
               {
                  std::cout << "Franja " << horario.getFranja() << " ocupada el ";
                  fecha.imprimir();
                  std::cout << std::endl;
               }
               return false;
            }
            Nodo<Horario>* otro = aux->getSiguiente();
            while (otro != nullptr)
            {
               if (otro->getDato().getFranja() == horario.getFranja() &&
                   claseEnFecha(asignatura, otro->getDato(), fecha))
               {
                  if (mostrarError) std::cout << "La asignatura tiene franjas repetidas\n";
                  return false;
               }
               otro = otro->getSiguiente();
            }
         }
         aux = aux->getSiguiente();
      }
      if (nuevas > 0 && contarFranjasDia(fecha) + nuevas > 3)
      {
         if (mostrarError)
         {
            std::cout << "El docente superaria tres franjas el ";
            fecha.imprimir();
            std::cout << std::endl;
         }
         return false;
      }
      fecha = fecha.sumarDias(1);
   }
   return true;
}
