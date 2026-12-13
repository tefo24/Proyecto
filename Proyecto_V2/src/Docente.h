/***********************************************************************
 * Module:  Docente.h
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:37:33
 * Purpose: Declaration of the class Docente
 ***********************************************************************/

#if !defined(__Horario_Registro_Materia_Docente_h)
#define __Horario_Registro_Materia_Docente_h

#include <string>
#include "Persona.h"
#include "Asignatura.h"
#include "Lista_Doble.h"

class Docente : public Persona
{
public:
   Lista_Doble<Asignatura>& getAsignaturas(void);
   Docente();
   ~Docente();
   std::string getCorreo(void);
   void setCorreo(std::string newCorreo);
   bool franjaOcupada(std::string dia, int franja);
   int contarFranjasDia(std::string dia);
   bool franjaOcupada(Fecha fecha, int franja);
   int contarFranjasDia(Fecha fecha);
   int cargaHorariaDia(Fecha fecha);
   bool puedeAsignar(Asignatura& asignatura, bool mostrarError = true);
   Docente(std::string cedula, std::string nombre, std::string apellido, std::string correo);
   bool operator==(Docente otro);
   void imprimir(void);

protected:
private:
   Lista_Doble<Asignatura> asignaturas;
   std::string correo;
};

#endif