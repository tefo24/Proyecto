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
   asignatura = NULL;
   horario = NULL;
   tiempo = NULL;
   docente = NULL;
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::~Registro()
// Purpose:    Implementation of Registro::~Registro()
// Return:     
////////////////////////////////////////////////////////////////////////

Registro::~Registro()
{
   // TODO : implement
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
   // TODO : implement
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
   // TODO : implement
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
   // TODO : implement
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
   // TODO : implement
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
   // TODO : implement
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
   // TODO : implement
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
   // TODO : implement
}

////////////////////////////////////////////////////////////////////////
// Name:       Registro::imprimir()
// Purpose:    Implementation of Registro::imprimir()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Registro::imprimir(void)
{
   // TODO : implement
}