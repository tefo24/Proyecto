/***********************************************************************
 * Module:  Registro.cpp
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:42:17
 * Purpose: Implementation of the class Registro
 ***********************************************************************/

#include "Asignatura.h"
#include "Horario.h"
#include "Tiempo.h"
#include "Docente.h"
#include "Registro.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
#include "Calendario.h"
#include "RadixSort.h"

////////////////////////////////////////////////////////////////////////
// Name:       Registro::getCedula()
// Purpose:    Implementation of Registro::getCedula()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

std::string Registro::getCedula(void)
{
   return cedula;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::setCedula(std::string newCedula)
// Purpose:    Implementation of Registro::setCedula()
// Parameters:
// - newCedula
// Return:     void
////////////////////////////////////////////////////////////////////////

void Registro::setCedula(std::string newCedula)
{
   cedula = newCedula;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::getNrc()
// Purpose:    Implementation of Registro::getNrc()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Registro::getNrc(void)
{
   return nrc;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::getId_Horario()
// Purpose:    Implementation of Registro::getId_Horario()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Registro::getId_Horario(void)
{
   return id_Horario;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::getHora_Entrada()
// Purpose:    Implementation of Registro::getHora_Entrada()
// Return:     Tiempo
////////////////////////////////////////////////////////////////////////

Tiempo Registro::getHora_Entrada(void)
{
   return hora_Entrada;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::getHora_Salida()
// Purpose:    Implementation of Registro::getHora_Salida()
// Return:     Tiempo
////////////////////////////////////////////////////////////////////////

Tiempo Registro::getHora_Salida(void)
{
   return hora_Salida;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::Registro()
// Purpose:    Implementation of Registro::Registro()
// Return:     
////////////////////////////////////////////////////////////////////////

Registro::Registro()
{
   cedula = "";
   nrc = 0;
   id_Horario = 0;
   hora_Entrada = Tiempo(-1, -1, -1);
   hora_Salida = Tiempo(-1, -1, -1);
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::~Registro()
// Purpose:    Implementation of Registro::~Registro()
// Return:     
////////////////////////////////////////////////////////////////////////

Registro::~Registro()
{
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::registrarEntrada(Tiempo hora_Actual)
// Purpose:    Implementation of Registro::registrarEntrada()
// Parameters:
// - hora_Actual
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Registro::registrarEntrada(Tiempo hora_Actual)
{
   if (hora_Entrada.getHora() != -1)
   {
      return false;
   }
   hora_Entrada = hora_Actual;
   return true;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::registrarSalida(Tiempo hora_Actual)
// Purpose:    Implementation of Registro::registrarSalida()
// Parameters:
// - hora_Actual
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Registro::registrarSalida(Tiempo hora_Actual)
{
   if (hora_Entrada.getHora() == -1)
   {
      return false;
   }
   if (hora_Salida.getHora() != -1)
   {
      return false;
   }
   hora_Salida = hora_Actual;
   return true;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::seleccionarAsignatura(Docente docente)
// Purpose:    Implementation of Registro::seleccionarAsignatura()
// Parameters:
// - docente
// Return:     int
////////////////////////////////////////////////////////////////////////

int Registro::seleccionarAsignatura(Docente docente)
{
   Lista_Doble<Asignatura>& asignaturas = docente.getAsignaturas();
   if (asignaturas.estaVacia())
   {
      std::cout << "El docente no tiene asignaturas asignadas." << std::endl;
      return -1;
   }
   RadixSort<Asignatura> radix;
   radix.ordenar(asignaturas, &Asignatura::getNrc);
   int contador = 0;
   Nodo<Asignatura>* actual = asignaturas.getCabeza();
   while (actual != nullptr)
   {
      contador++;
      std::cout << contador << ". NRC " << actual->getDato().getNrcTexto() << " - " << actual->getDato().getNombre() << std::endl;
      actual = actual->getSiguiente();
   }
   int opcion = leerEnteroRango("Seleccione la asignatura: ", 1, contador);
   actual = asignaturas.getCabeza();
   for (int i = 1; i < opcion; i++)
   {
      actual = actual->getSiguiente();
   }
   nrc = actual->getDato().getNrc();
   return nrc;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::seleccionarHorario(Asignatura asignatura)
// Purpose:    Implementation of Registro::seleccionarHorario()
// Parameters:
// - asignatura
// Return:     int
////////////////////////////////////////////////////////////////////////

int Registro::seleccionarHorario(Asignatura asignatura)
{
   Lista_Doble<Horario>& horarios = asignatura.getHorarios();
   if (horarios.estaVacia())
   {
      std::cout << "La asignatura no tiene horarios registrados." << std::endl;
      return -1;
   }
   int contador = 0;
   Nodo<Horario>* actual = horarios.getCabeza();
   while (actual != nullptr)
   {
      contador++;
      std::cout << contador << ".";
      actual->getDato().imprimir();
      actual = actual->getSiguiente();
   }
   int opcion = leerEnteroRango("Seleccione el horario: ", 1, contador);
   actual = horarios.getCabeza();
   for (int i = 1; i < opcion; i++)
   {
      actual = actual->getSiguiente();
   }
   id_Horario = actual->getDato().getId_Horario();
   return id_Horario;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::validarFecha(Horario horario)
// Purpose:    Implementation of Registro::validarFecha()
// Parameters:
// - horario
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Registro::validarFecha(Horario horario)
{
   Fecha hoy;
   Calendario calendario("Matriz");
   return validarFecha(horario, hoy.fechaActual(), calendario);
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::Registro(std::string cedula, int nrc, int id_Horario)
// Purpose:    Implementation of Registro::Registro()
// Parameters:
// - cedula
// - nrc
// - id_Horario
// Return:     
////////////////////////////////////////////////////////////////////////

Registro::Registro(std::string cedula, int nrc, int id_Horario)
{
   this->cedula = cedula;
   this->nrc = nrc;
   this->id_Horario = id_Horario;
   hora_Entrada = Tiempo(-1, -1, -1);
   hora_Salida = Tiempo(-1, -1, -1);
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::operator==(Registro otro)
// Purpose:    Implementation of Registro::operator==()
// Parameters:
// - otro
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Registro::operator==(Registro otro)
{
   return cedula == otro.cedula && nrc == otro.nrc &&
          id_Horario == otro.id_Horario &&
          hora_Entrada.getFecha() == otro.hora_Entrada.getFecha();
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::imprimir()
// Purpose:    Implementation of Registro::imprimir()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Registro::imprimir(void)
{
   std::cout << "Cedula: " << cedula << " | NRC: " << std::setfill('0') << std::setw(4) << nrc
             << std::setfill(' ') << " | Horario: " << id_Horario;
   std::cout << " | Entrada: ";
   if (hora_Entrada.getHora() == -1)
   {
      std::cout << "No registrada";
   }
   else
   {
      hora_Entrada.imprimir();
   }
   std::cout << " | Salida: ";
   if (hora_Salida.getHora() == -1)
   {
      std::cout << "No registrada";
   }
   else
   {
      hora_Salida.imprimir();
   }
   std::cout << std::endl;
}

bool Registro::tieneEntrada(void)
{
   return hora_Entrada.esValida();
}

bool Registro::tieneSalida(void)
{
   return hora_Salida.esValida();
}

bool Registro::validarFecha(Horario& horario, Fecha fecha, Calendario& calendario)
{
   if (!calendario.esLaboral(fecha))
   {
      std::cout << "No hay clases: " << calendario.motivoNoLaboral(fecha) << std::endl;
      return false;
   }
   if (!horario.coincideFecha(fecha))
   {
      std::cout << "El horario seleccionado no corresponde a esta fecha." << std::endl;
      return false;
   }
   return true;
}

// Las sobrecargas con horario y calendario se usan para asistencia nueva.
// Las funciones originales se conservan para recuperar el historial TXT.
bool Registro::registrarEntrada(Tiempo actual, Horario& horario, Calendario& calendario)
{
   if (tieneEntrada() || horario.getId_Horario() != id_Horario ||
       !horario.permiteEntrada(actual, calendario))
      return false;
   return registrarEntrada(actual);
}

bool Registro::registrarSalida(Tiempo actual, Horario& horario, Calendario& calendario)
{
   if (!tieneEntrada() || tieneSalida() || horario.getId_Horario() != id_Horario ||
       !(actual.getFecha() == hora_Entrada.getFecha()) ||
       !horario.permiteSalida(actual, calendario))
      return false;
   if (actual.enMinutos() < hora_Entrada.enMinutos())
      return false;
   return registrarSalida(actual);
}
