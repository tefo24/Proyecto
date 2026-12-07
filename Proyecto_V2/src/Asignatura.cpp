/***********************************************************************
 * Module:  Asignatura.cpp
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:35:09
 * Purpose: Implementation of the class Asignatura
 ***********************************************************************/

#include "Horario.h"
#include "Asignatura.h"

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::getNrc()
// Purpose:    Implementation of Asignatura::getNrc()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Asignatura::getNrc(void)
{
   return nrc;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::setNrc(int newNrc)
// Purpose:    Implementation of Asignatura::setNrc()
// Parameters:
// - newNrc
// Return:     void
////////////////////////////////////////////////////////////////////////

void Asignatura::setNrc(int newNrc)
{
   nrc = newNrc;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::getNombre()
// Purpose:    Implementation of Asignatura::getNombre()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

std::string Asignatura::getNombre(void)
{
   return nombre;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::setNombre(std::string newNombre)
// Purpose:    Implementation of Asignatura::setNombre()
// Parameters:
// - newNombre
// Return:     void
////////////////////////////////////////////////////////////////////////

void Asignatura::setNombre(std::string newNombre)
{
   nombre = newNombre;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::getHorarios()
// Purpose:    Implementation of Asignatura::getHorarios()
// Return:     Lista_Doble<Horario>&
////////////////////////////////////////////////////////////////////////

Lista_Doble<Horario>& Asignatura::getHorarios(void)
{
   // TODO : implement
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::agregarHorario(Horario horario)
// Purpose:    Implementation of Asignatura::agregarHorario()
// Parameters:
// - horario
// Return:     void
////////////////////////////////////////////////////////////////////////

void Asignatura::agregarHorario(Horario horario)
{
   // TODO : implement
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::Asignatura()
// Purpose:    Implementation of Asignatura::Asignatura()
// Return:     
////////////////////////////////////////////////////////////////////////

Asignatura::Asignatura()
{
   horario = NULL;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::~Asignatura()
// Purpose:    Implementation of Asignatura::~Asignatura()
// Return:     
////////////////////////////////////////////////////////////////////////

Asignatura::~Asignatura()
{
   // TODO : implement
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::Asignatura(int nrc, std::string nombre)
// Purpose:    Implementation of Asignatura::Asignatura()
// Parameters:
// - nrc
// - nombre
// Return:     
////////////////////////////////////////////////////////////////////////

Asignatura::Asignatura(int nrc, std::string nombre)
{
   // TODO : implement
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::operator__(Asignatura otro)
// Purpose:    Implementation of Asignatura::operator__()
// Parameters:
// - otro
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Asignatura::operator__(Asignatura otro)
{
   // TODO : implement
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::imprimir()
// Purpose:    Implementation of Asignatura::imprimir()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Asignatura::imprimir(void)
{
   // TODO : implement
}