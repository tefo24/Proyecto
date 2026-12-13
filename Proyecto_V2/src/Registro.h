/***********************************************************************
 * Module:  Registro.h
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:42:17
 * Purpose: Declaration of the class Registro
 ***********************************************************************/

#if !defined(__Horario_Registro_Materia_Registro_h)
#define __Horario_Registro_Materia_Registro_h

#include <string>
#include "Tiempo.h"
#include "Docente.h"
#include "Asignatura.h"
#include "Horario.h"

class Registro
{
public:
   std::string getCedula(void);
   void setCedula(std::string newCedula);
   int getNrc(void);
   int getId_Horario(void);
   Tiempo getHora_Entrada(void);
   Tiempo getHora_Salida(void);
   Registro();
   ~Registro();
   bool registrarEntrada(Tiempo hora_Actual);
   bool registrarSalida(Tiempo hora_Actual);
   bool registrarEntrada(Tiempo actual, Horario& horario, Calendario& calendario);
   bool registrarSalida(Tiempo actual, Horario& horario, Calendario& calendario);
   bool tieneEntrada(void);
   bool tieneSalida(void);
   int seleccionarAsignatura(Docente docente);
   int seleccionarHorario(Asignatura asignatura);
   bool validarFecha(Horario horario);
   bool validarFecha(Horario& horario, Fecha fecha, Calendario& calendario);
   Registro(std::string cedula, int nrc, int id_Horario);
   bool operator==(Registro otro);
   void imprimir(void);

protected:
private:
   std::string cedula;
   int nrc;
   int id_Horario;
   Tiempo hora_Entrada;
   Tiempo hora_Salida;
};

#endif