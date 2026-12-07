/***********************************************************************
 * Module:  Tiempo.cpp
 * Author:  RIZEN 7
 * Modified: lunes, 7 de diciembre de 2026 10:49:47
 * Purpose: Implementation of the class Tiempo
 ***********************************************************************/

#include "Tiempo.h"
#include <iostream>
#include <ctime>

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::getHora()
// Purpose:    Implementation of Tiempo::getHora()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Tiempo::getHora(void)
{
   return hora;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::setHora(int newHora)
// Purpose:    Implementation of Tiempo::setHora()
// Parameters:
// - newHora
// Return:     void
////////////////////////////////////////////////////////////////////////

void Tiempo::setHora(int newHora)
{
   hora = newHora;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::getMinuto()
// Purpose:    Implementation of Tiempo::getMinuto()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Tiempo::getMinuto(void)
{
   return minuto;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::setMinuto(int newMinuto)
// Purpose:    Implementation of Tiempo::setMinuto()
// Parameters:
// - newMinuto
// Return:     void
////////////////////////////////////////////////////////////////////////

void Tiempo::setMinuto(int newMinuto)
{
   minuto = newMinuto;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::getSegundo()
// Purpose:    Implementation of Tiempo::getSegundo()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Tiempo::getSegundo(void)
{
   return segundo;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::setSegundo(int newSegundo)
// Purpose:    Implementation of Tiempo::setSegundo()
// Parameters:
// - newSegundo
// Return:     void
////////////////////////////////////////////////////////////////////////

void Tiempo::setSegundo(int newSegundo)
{
   segundo = newSegundo;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::getFecha()
// Purpose:    Implementation of Tiempo::getFecha()
// Return:     Fecha
////////////////////////////////////////////////////////////////////////

Fecha Tiempo::getFecha(void)
{
   return fecha;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::setFecha(Fecha newFecha)
// Purpose:    Implementation of Tiempo::setFecha()
// Parameters:
// - newFecha
// Return:     void
////////////////////////////////////////////////////////////////////////

void Tiempo::setFecha(Fecha newFecha)
{
   fecha = newFecha;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::Tiempo()
// Purpose:    Implementation of Tiempo::Tiempo()
// Return:     
////////////////////////////////////////////////////////////////////////

Tiempo::Tiempo()
{
   hora = 0;
   minuto = 0;
   segundo = 0;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::~Tiempo()
// Purpose:    Implementation of Tiempo::~Tiempo()
// Return:     
////////////////////////////////////////////////////////////////////////

Tiempo::~Tiempo()
{
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::Tiempo(int hora, int minuto, int segundo)
// Purpose:    Implementation of Tiempo::Tiempo()
// Parameters:
// - hora
// - minuto
// - segundo
// Return:     
////////////////////////////////////////////////////////////////////////

Tiempo::Tiempo(int hora, int minuto, int segundo)
{
   this->hora = hora;
   this->minuto = minuto;
   this->segundo = segundo;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::operator==(Tiempo otro)
// Purpose:    Implementation of Tiempo::operator==()
// Parameters:
// - otro
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Tiempo::operator==(Tiempo otro)
{
   return hora == otro.hora && minuto == otro.minuto && segundo == otro.segundo && fecha == otro.fecha;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::imprimir()
// Purpose:    Implementation of Tiempo::imprimir()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Tiempo::imprimir(void)
{
   fecha.imprimir();
   std::cout << " ";
   if (hora < 10) std::cout << "0";
   std::cout << hora << ":";
   if (minuto < 10) std::cout << "0";
   std::cout << minuto << ":";
   if (segundo < 10) std::cout << "0";
   std::cout << segundo;
}

////////////////////////////////////////////////////////////////////////
// Name:       Tiempo::horaActual()
// Purpose:    Implementation of Tiempo::horaActual()
// Return:     Tiempo
////////////////////////////////////////////////////////////////////////

Tiempo Tiempo::horaActual(void)
{
   time_t ahora = time(nullptr);
   tm* local = localtime(&ahora);
   Tiempo actual(local->tm_hour, local->tm_min, local->tm_sec);
   actual.setFecha(fecha.fechaActual());
   return actual;
}