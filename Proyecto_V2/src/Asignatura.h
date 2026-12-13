/***********************************************************************
 * Module:  Asignatura.h
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:35:09
 * Purpose: Declaration of the class Asignatura
 ***********************************************************************/

#if !defined(__Horario_Registro_Materia_Asignatura_h)
#define __Horario_Registro_Materia_Asignatura_h

#include <string>
#include "Lista_Doble.h"

#include "Horario.h"

class Asignatura
{
public:
   int getNrc(void);
   void setNrc(int newNrc);
   std::string getNombre(void);
   void setNombre(std::string newNombre);
   std::string getSede(void);
   std::string getDepartamento(void);
   void setSede(std::string nuevaSede);
   void setDepartamento(std::string nuevoDepartamento);
   std::string getNrcTexto(void);
   void seleccionarUbicacion(void);
   Lista_Doble<Horario>& getHorarios(void);
   void agregarHorario(Horario horario);
   Asignatura();
   ~Asignatura();
   Asignatura(int nrc, std::string nombre);
   bool operator==(Asignatura otro);
   void imprimir(void);


protected:
private:
   int nrc;
   std::string nombre;
   std::string sede;
   std::string departamento;
   Lista_Doble<Horario> horarios;


};

#endif