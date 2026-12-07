/***********************************************************************
 * Module:  Registro.h
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:42:17
 * Purpose: Declaration of the class Registro
 ***********************************************************************/

#if !defined(__Horario_Registro_Materia_Registro_h)
#define __Horario_Registro_Materia_Registro_h

class Asignatura;
class Horario;
class Tiempo;
class Docente;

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
   int seleccionarAsignatura(Docente docente);
   int seleccionarHorario(Asignatura asignatura);
   bool validarFecha(Horario horario);
   Registro(std::string cedula, int nrc, int id_Horario);
   bool operator==(Registro otro);
   void imprimir(void);

   Asignatura* asignatura;
   Horario* horario;
   Tiempo** tiempo;
   Docente* docente;

protected:
private:
   std::string cedula;
   int nrc;
   int id_Horario;
   Tiempo hora_Entrada;
   Tiempo hora_Salida;


};

#endif