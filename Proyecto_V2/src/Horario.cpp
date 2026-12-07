/***********************************************************************
 * Module:  Horario.cpp
 * Author:  RIZEN 7
 * Modified: lunes, 7 de diciembre de 2026 10:49:37
 * Purpose: Implementation of the class Horario
 ***********************************************************************/

#include "Tiempo.h"
#include "Horario.h"
#include <iostream>

////////////////////////////////////////////////////////////////////////
// Name:       Horario::getId_Horario()
// Purpose:    Implementation of Horario::getId_Horario()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Horario::getId_Horario(void)
{
   return id_Horario;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::setId_Horario(int newId_Horario)
// Purpose:    Implementation of Horario::setId_Horario()
// Parameters:
// - newId_Horario
// Return:     void
////////////////////////////////////////////////////////////////////////

void Horario::setId_Horario(int newId_Horario)
{
   id_Horario = newId_Horario;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::getHora_Inicio()
// Purpose:    Implementation of Horario::getHora_Inicio()
// Return:     Tiempo
////////////////////////////////////////////////////////////////////////

Tiempo Horario::getHora_Inicio(void)
{
   return hora_Inicio;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::getHora_Fin()
// Purpose:    Implementation of Horario::getHora_Fin()
// Return:     Tiempo
////////////////////////////////////////////////////////////////////////

Tiempo Horario::getHora_Fin(void)
{
   return hora_Fin;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::getDia()
// Purpose:    Implementation of Horario::getDia()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

std::string Horario::getDia(void)
{
   return dia;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::setDia(std::string newDia)
// Purpose:    Implementation of Horario::setDia()
// Parameters:
// - newDia
// Return:     void
////////////////////////////////////////////////////////////////////////

void Horario::setDia(std::string newDia)
{
   dia = newDia;
   generarFecha();
   asignarFranja(franja);
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::getFranja()
// Purpose:    Implementation of Horario::getFranja()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Horario::getFranja(void)
{
   return franja;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::getFecha()
// Purpose:    Implementation of Horario::getFecha()
// Return:     Fecha
////////////////////////////////////////////////////////////////////////

Fecha Horario::getFecha(void)
{
   return fecha;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::Horario()
// Purpose:    Implementation of Horario::Horario()
// Return:     
////////////////////////////////////////////////////////////////////////

Horario::Horario()
{
   id_Horario = 0;
   dia = "";
   franja = 0;
   ocupada = false;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::~Horario()
// Purpose:    Implementation of Horario::~Horario()
// Return:     
////////////////////////////////////////////////////////////////////////

Horario::~Horario()
{
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::Horario(int id_Horario, std::string dia, int franja)
// Purpose:    Implementation of Horario::Horario()
// Parameters:
// - id_Horario
// - dia
// - franja
// Return:     
////////////////////////////////////////////////////////////////////////

Horario::Horario(int id_Horario, std::string dia, int franja)
{
   this->id_Horario = id_Horario;
   this->dia = dia;
   this->franja = 0;
   ocupada = false;
   generarFecha();
   asignarFranja(franja);
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::operator==(Horario otro)
// Purpose:    Implementation of Horario::operator==()
// Parameters:
// - otro
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Horario::operator==(Horario otro)
{
   return id_Horario == otro.id_Horario;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::imprimir()
// Purpose:    Implementation of Horario::imprimir()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Horario::imprimir(void)
{
   std::cout << "      ID " << id_Horario << " | " << dia << " | Franja " << franja << " (";
   if (hora_Inicio.getHora() < 10) std::cout << "0";
   std::cout << hora_Inicio.getHora() << ":00 - ";
   if (hora_Fin.getHora() < 10) std::cout << "0";
   std::cout << hora_Fin.getHora() << ":00) | Inicia: ";
   fecha.imprimir();
   std::cout << std::endl;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::asignarFranja(int numFranja)
// Purpose:    Implementation of Horario::asignarFranja()
// Parameters:
// - numFranja
// Return:     void
////////////////////////////////////////////////////////////////////////

void Horario::asignarFranja(int numFranja)
{
   if (numFranja < 1 || numFranja > 7)
   {
      return;
   }
   franja = numFranja;
   int inicio = 7 + (numFranja - 1) * 2;
   hora_Inicio = Tiempo(inicio, 0, 0);
   hora_Fin = Tiempo(inicio + 2, 0, 0);
   hora_Inicio.setFecha(fecha);
   hora_Fin.setFecha(fecha);
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::mostrarFranjas()
// Purpose:    Implementation of Horario::mostrarFranjas()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Horario::mostrarFranjas(void)
{
   std::cout << std::endl;
   for (int i = 1; i <= 7; i++)
   {
      int inicio = 7 + (i - 1) * 2;
      std::cout << i << ". ";
      if (inicio < 10) std::cout << "0";
      std::cout << inicio << ":00 - ";
      if (inicio + 2 < 10) std::cout << "0";
      std::cout << inicio + 2 << ":00" << std::endl;
   }
}  

////////////////////////////////////////////////////////////////////////
// Name:       Horario::generarFecha()
// Purpose:    Implementation of Horario::generarFecha()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Horario::generarFecha(void)
{
   Fecha inicioPeriodo(21, 9, 2026);
   fecha = inicioPeriodo;
   for (int i = 0; i < 7; i++)
   {
      if (fecha.obtenerDiaSemana() == dia)
      {
         return;
      }
      fecha = fecha.sumarDias(1);
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::estaOcupado()
// Purpose:    Implementation of Horario::estaOcupado()
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Horario::estaOcupado(void)
{
   return ocupada;
}

////////////////////////////////////////////////////////////////////////
// Name:       Horario::ocupar()
// Purpose:    Implementation of Horario::ocupar()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Horario::ocupar(void)
{
   ocupada = true;
}