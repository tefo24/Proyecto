/***********************************************************************
 * Module:  Fecha.h
 * Author:  RIZEN 7
 * Modified: lunes, 7 de diciembre de 2026 10:49:47
 * Purpose: Declaration of the class Fecha
 ***********************************************************************/

#if !defined(__Horario_Registro_Materia_Fecha_h)
#define __Horario_Registro_Materia_Fecha_h

#include <string>

class Fecha
{
public:
   int getDia(void);
   void setDia(int newDia);
   int getMes(void);
   void setMes(int newMes);
   int getAnio(void);
   void setAnio(int newAnio);
   Fecha();
   ~Fecha();
   Fecha(int dia, int mes, int anio);
   bool operator==(Fecha otro);
   void imprimir(void);
   std::string obtenerDiaSemana(void);
   Fecha fechaActual(void);
   Fecha sumarDias(int dias);
   bool operator<(Fecha otra);
   bool esBisiesto(void);
   int diasDelMes(void);
   bool esValida(void);
   bool estaEnPeriodo(void);
   bool esFinDeSemana(void);

protected:
private:
   int dia;
   int mes;
   int anio;
};

#endif