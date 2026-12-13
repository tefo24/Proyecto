/***********************************************************************
 * Module:  Tiempo.h
 * Author:  RIZEN 7
 * Modified: lunes, 7 de diciembre de 2026 10:49:47
 * Purpose: Declaration of the class Tiempo
 ***********************************************************************/

#if !defined(__Horario_Registro_Materia_Tiempo_h)
#define __Horario_Registro_Materia_Tiempo_h

#include "Fecha.h"

class Tiempo
{
public:
   int getHora(void);
   void setHora(int newHora);
   int getMinuto(void);
   void setMinuto(int newMinuto);
   int getSegundo(void);
   void setSegundo(int newSegundo);
   Fecha getFecha(void);
   void setFecha(Fecha newFecha);
   Tiempo();
   ~Tiempo();
   Tiempo(int hora, int minuto, int segundo);
   bool operator==(Tiempo otro);
   void imprimir(void);
   Tiempo horaActual(void);
   bool esValida(void);
   int enMinutos(void);
   bool dentroDeTolerancia(Tiempo programada, int tolerancia = 10);

protected:
private:
   int hora;
   int minuto;
   int segundo;
   Fecha fecha;


};

#endif
