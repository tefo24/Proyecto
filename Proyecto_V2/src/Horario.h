/***********************************************************************
 * Module:  Horario.h
 * Author:  RIZEN 7
 * Modified: lunes, 7 de diciembre de 2026 10:49:37
 * Purpose: Declaration of the class Horario
 ***********************************************************************/

#if !defined(__Horario_Registro_Materia_Horario_h)
#define __Horario_Registro_Materia_Horario_h

class Tiempo;

#include "Tiempo.h"
#include "Fecha.h"

class Horario
{
public:
   int getId_Horario(void);
   void setId_Horario(int newId_Horario);
   Tiempo getHora_Inicio(void);
   Tiempo getHora_Fin(void);
   std::string getDia(void);
   void setDia(std::string newDia);
   int getFranja(void);
   Fecha getFecha(void);
   Horario();
   ~Horario();
   Horario(int id_Horario, std::string dia, int franja);
   bool operator==(Horario otro);
   void imprimir(void);
   void asignarFranja(int numFranja);
   void mostrarFranjas(void);
   void generarFecha(void);
   bool estaOcupado(void);
   void ocupar(void);

   Tiempo** tiempo;

protected:
private:
   int id_Horario;
   Tiempo hora_Inicio;
   Tiempo hora_Fin;
   std::string dia;
   int franja;
   Fecha fecha;
   bool ocupada;


};

#endif