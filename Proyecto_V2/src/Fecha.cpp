/***********************************************************************
 * Module:  Fecha.cpp
 * Author:  RIZEN 7
 * Modified: lunes, 7 de diciembre de 2026 10:49:47
 * Purpose: Implementation of the class Fecha
 ***********************************************************************/

#include "Fecha.h"
#include <iostream>
#include <ctime>

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::getDia()
// Purpose:    Implementation of Fecha::getDia()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Fecha::getDia(void)
{
   return dia;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::setDia(int newDia)
// Purpose:    Implementation of Fecha::setDia()
// Parameters:
// - newDia
// Return:     void
////////////////////////////////////////////////////////////////////////

void Fecha::setDia(int newDia)
{
   dia = newDia;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::getMes()
// Purpose:    Implementation of Fecha::getMes()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Fecha::getMes(void)
{
   return mes;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::setMes(int newMes)
// Purpose:    Implementation of Fecha::setMes()
// Parameters:
// - newMes
// Return:     void
////////////////////////////////////////////////////////////////////////

void Fecha::setMes(int newMes)
{
   mes = newMes;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::getAnio()
// Purpose:    Implementation of Fecha::getAnio()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Fecha::getAnio(void)
{
   return anio;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::setAnio(int newAnio)
// Purpose:    Implementation of Fecha::setAnio()
// Parameters:
// - newAnio
// Return:     void
////////////////////////////////////////////////////////////////////////

void Fecha::setAnio(int newAnio)
{
   anio = newAnio;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::Fecha()
// Purpose:    Implementation of Fecha::Fecha()
// Return:     
////////////////////////////////////////////////////////////////////////

Fecha::Fecha()
{
   dia = 1;
   mes = 1;
   anio = 2026;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::~Fecha()
// Purpose:    Implementation of Fecha::~Fecha()
// Return:     
////////////////////////////////////////////////////////////////////////

Fecha::~Fecha()
{
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::Fecha(int dia, int mes, int anio)
// Purpose:    Implementation of Fecha::Fecha()
// Parameters:
// - dia
// - mes
// - anio
// Return:     
////////////////////////////////////////////////////////////////////////

Fecha::Fecha(int dia, int mes, int anio)
{
   this->dia = dia;
   this->mes = mes;
   this->anio = anio;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::operator==(Fecha otro)
// Purpose:    Implementation of Fecha::operator==()
// Parameters:
// - otro
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Fecha::operator==(Fecha otro)
{
   return dia == otro.dia && mes == otro.mes && anio == otro.anio;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::imprimir()
// Purpose:    Implementation of Fecha::imprimir()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Fecha::imprimir(void)
{
   if (dia < 10) std::cout << "0";
   std::cout << dia << "/";
   if (mes < 10) std::cout << "0";
   std::cout << mes << "/" << anio;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::obtenerDiaSemana()
// Purpose:    Implementation of Fecha::obtenerDiaSemana()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

std::string Fecha::obtenerDiaSemana(void)
{
   if (!esValida())
      return "Fecha invalida";

   int m = mes;
   int a = anio;
   if (m < 3)
   {
      m = m + 12;
      a = a - 1;
   }
   int k = a % 100;
   int j = a / 100;
   int h = (dia + (13 * (m + 1)) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
   switch (h)
   {
      case 0: return "Sabado";
      case 1: return "Domingo";
      case 2: return "Lunes";
      case 3: return "Martes";
      case 4: return "Miercoles";
      case 5: return "Jueves";
      default: return "Viernes";
   }
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::fechaActual()
// Purpose:    Implementation of Fecha::fechaActual()
// Return:     Fecha
////////////////////////////////////////////////////////////////////////

Fecha Fecha::fechaActual(void)
{
   time_t ahora = time(nullptr);
   tm* local = localtime(&ahora);
   return Fecha(local->tm_mday, local->tm_mon + 1, local->tm_year + 1900);
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::sumarDias(int dias)
// Purpose:    Implementation of Fecha::sumarDias()
// Parameters:
// - dias
// Return:     Fecha
////////////////////////////////////////////////////////////////////////

Fecha Fecha::sumarDias(int dias)
{
   Fecha resultado(dia, mes, anio);
   if (!resultado.esValida())
      return resultado;

   while (dias > 0)
   {
      resultado.dia++;
      if (resultado.dia > resultado.diasDelMes())
      {
         resultado.dia = 1;
         resultado.mes++;
         if (resultado.mes > 12)
         {
            resultado.mes = 1;
            resultado.anio++;
         }
      }
      dias--;
   }

   while (dias < 0)
   {
      if (resultado.dia == 1 && resultado.mes == 1 && resultado.anio == 1)
         return Fecha(0, 0, 0);

      resultado.dia--;
      if (resultado.dia == 0)
      {
         resultado.mes--;
         if (resultado.mes == 0)
         {
            resultado.mes = 12;
            resultado.anio--;
         }
         resultado.dia = resultado.diasDelMes();
      }
      dias++;
   }
   return resultado;
}

////////////////////////////////////////////////////////////////////////
// Name:       Fecha::operator<(Fecha otra)
// Purpose:    Implementation of Fecha::operator<()
// Parameters:
// - otra
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Fecha::operator<(Fecha otra)
{
   if (anio != otra.anio)
   {
      return anio < otra.anio;
   }
   if (mes != otra.mes)
   {
      return mes < otra.mes;
   }
   return dia < otra.dia;
}

// Determina si el anio es bisiesto.
bool Fecha::esBisiesto(void)
{
   return (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
}

// Cantidad de dias del mes, sin arreglos.
int Fecha::diasDelMes(void)
{
   if (mes < 1 || mes > 12)
      return 0;

   if (mes == 2)
   {
      if (esBisiesto())
         return 29;
      return 28;
   }

   if (mes == 4 || mes == 6 || mes == 9 || mes == 11)
      return 30;

   return 31;
}

// Comprueba que la fecha exista en el calendario.
bool Fecha::esValida(void)
{
   if (anio < 1 || mes < 1 || mes > 12)
      return false;

   return dia >= 1 && dia <= diasDelMes();
}

// Periodo de clases SII 2026, con ambos extremos incluidos.
bool Fecha::estaEnPeriodo(void)
{
   if (!esValida())
      return false;

   Fecha inicio(21, 9, 2026);
   Fecha fin(29, 1, 2027);

   if (*this < inicio || fin < *this)
      return false;

   return true;
}

// Identifica sabados y domingos.
bool Fecha::esFinDeSemana(void)
{
   if (!esValida())
      return false;

   std::string nombreDia = obtenerDiaSemana();
   return nombreDia == "Sabado" || nombreDia == "Domingo";
}
