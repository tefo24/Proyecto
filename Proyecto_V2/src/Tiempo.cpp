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
   if (local == nullptr)
      return Tiempo(-1, -1, -1);

   Tiempo actual(local->tm_hour, local->tm_min, local->tm_sec);
   Fecha hoy(local->tm_mday, local->tm_mon + 1, local->tm_year + 1900);
   actual.setFecha(hoy);
   return actual;
}

// Comprueba una hora del dia. El valor -1 representa un registro pendiente.
bool Tiempo::esValida(void)
{
   return hora >= 0 && hora < 24 &&
          minuto >= 0 && minuto < 60 &&
          segundo >= 0 && segundo < 60;
}

// Convierte la hora a minutos transcurridos desde las 00:00.
int Tiempo::enMinutos(void)
{
   if (!esValida())
      return -1;

   return hora * 60 + minuto;
}

// Compara horas del mismo dia con precision de minutos.
// La fecha se valida por separado en el modulo de asistencia.
bool Tiempo::dentroDeTolerancia(Tiempo programada, int tolerancia)
{
   if (!esValida() || !programada.esValida() || tolerancia < 0)
      return false;

   int diferencia = enMinutos() - programada.enMinutos();

   return diferencia >= -tolerancia && diferencia <= tolerancia;
}
