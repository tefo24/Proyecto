/***********************************************************************
 * Module:  Asignatura.cpp
 * Author:  RIZEN 7
 * Modified: domingo, 6 de diciembre de 2026 11:35:09
 * Purpose: Implementation of the class Asignatura
 ***********************************************************************/

#include "Horario.h"
#include "Asignatura.h"
#include <iostream>
#include "Validaciones.h"

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::getNrc()
// Purpose:    Implementation of Asignatura::getNrc()
// Return:     int
////////////////////////////////////////////////////////////////////////

int Asignatura::getNrc(void)
{
   return nrc;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::setNrc(int newNrc)
// Purpose:    Implementation of Asignatura::setNrc()
// Parameters:
// - newNrc
// Return:     void
////////////////////////////////////////////////////////////////////////

void Asignatura::setNrc(int newNrc)
{
   nrc = newNrc;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::getNombre()
// Purpose:    Implementation of Asignatura::getNombre()
// Return:     std::string
////////////////////////////////////////////////////////////////////////

std::string Asignatura::getNombre(void)
{
   return nombre;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::setNombre(std::string newNombre)
// Purpose:    Implementation of Asignatura::setNombre()
// Parameters:
// - newNombre
// Return:     void
////////////////////////////////////////////////////////////////////////

void Asignatura::setNombre(std::string newNombre)
{
   nombre = newNombre;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::getHorarios()
// Purpose:    Implementation of Asignatura::getHorarios()
// Return:     Lista_Doble<Horario>&
////////////////////////////////////////////////////////////////////////

Lista_Doble<Horario>& Asignatura::getHorarios(void)
{
   return horarios;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::agregarHorario(Horario horario)
// Purpose:    Implementation of Asignatura::agregarHorario()
// Parameters:
// - horario
// Return:     void
////////////////////////////////////////////////////////////////////////

void Asignatura::agregarHorario(Horario horario)
{
   horarios.insertarFinal(horario);
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::Asignatura()
// Purpose:    Implementation of Asignatura::Asignatura()
// Return:     
////////////////////////////////////////////////////////////////////////

Asignatura::Asignatura()
{
   nrc = 0;
   nombre = "";
   sede = "Sin definir";
   departamento = "Sin definir";
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::~Asignatura()
// Purpose:    Implementation of Asignatura::~Asignatura()
// Return:     
////////////////////////////////////////////////////////////////////////

Asignatura::~Asignatura()
{
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::Asignatura(int nrc, std::string nombre)
// Purpose:    Implementation of Asignatura::Asignatura()
// Parameters:
// - nrc
// - nombre
// Return:     
////////////////////////////////////////////////////////////////////////

Asignatura::Asignatura(int nrc, std::string nombre)
{
   this->nrc = nrc;
   this->nombre = nombre;
   sede = "Sin definir";
   departamento = "Sin definir";
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::operator==(Asignatura otro)
// Purpose:    Implementation of Asignatura::operator==()
// Parameters:
// - otro
// Return:     bool
////////////////////////////////////////////////////////////////////////

bool Asignatura::operator==(Asignatura otro)
{
   return nrc == otro.nrc;
}

////////////////////////////////////////////////////////////////////////
// Name:       Asignatura::imprimir()
// Purpose:    Implementation of Asignatura::imprimir()
// Return:     void
////////////////////////////////////////////////////////////////////////

void Asignatura::imprimir(void)
{
   std::cout << "NRC: " << getNrcTexto() << std::endl;
   std::cout << "Nombre: " << nombre << std::endl;
   std::cout << "Sede: " << sede << std::endl;
   std::cout << "Departamento: " << departamento << std::endl;
   std::cout << "Horarios: " << std::endl;
   horarios.imprimir();
}

std::string Asignatura::getSede(void) { return sede; }
std::string Asignatura::getDepartamento(void) { return departamento; }
void Asignatura::setSede(std::string nuevaSede) { sede = nuevaSede; }
void Asignatura::setDepartamento(std::string nuevoDepartamento) {
   departamento = nuevoDepartamento;
}

std::string Asignatura::getNrcTexto(void)
{
   std::string texto = std::to_string(nrc);
   while (texto.size() < 4)
      texto = "0" + texto;
   return texto;
}

void Asignatura::seleccionarUbicacion(void)
{
   std::cout << "\nSEDES ESPE\n1. Matriz (Sangolqui)\n2. Latacunga\n3. Santo Domingo\n";
   int opcion = leerEnteroRango("Sede: ", 1, 3);
   if (opcion == 1) sede = "Matriz";
   else if (opcion == 2) sede = "Latacunga";
   else sede = "Santo Domingo";

   Lista_Doble<std::string> departamentos;
   departamentos.insertarFinal("Ciencias Exactas");
   departamentos.insertarFinal("Ciencias de la Computacion");
   if (opcion == 1 || opcion == 3)
      departamentos.insertarFinal("Ciencias de la Vida y de la Agricultura");
   if (opcion != 3) {
      departamentos.insertarFinal("Ciencias Economicas, Administrativas y de Comercio");
      departamentos.insertarFinal("Ciencias de la Energia y Mecanica");
      departamentos.insertarFinal("Electrica, Electronica y Telecomunicaciones");
      departamentos.insertarFinal("Seguridad y Defensa");
      departamentos.insertarFinal("Ciencias Humanas y Sociales");
   }
   if (opcion == 1) {
      departamentos.insertarFinal("Ciencias de la Tierra y de la Construccion");
      departamentos.insertarFinal("Ciencias Medicas");
   }
   if (opcion == 2)
      departamentos.insertarFinal("Lenguas");

   int cantidad = 0;
   Nodo<std::string>* aux = departamentos.getCabeza();
   std::cout << "\nDEPARTAMENTOS\n";
   while (aux != nullptr) {
      cantidad++;
      std::cout << cantidad << ". " << aux->getDato() << std::endl;
      aux = aux->getSiguiente();
   }
   int elegido = leerEnteroRango("Departamento: ", 1, cantidad);
   aux = departamentos.getCabeza();
   for (int i = 1; i < elegido; i++)
      aux = aux->getSiguiente();
   departamento = aux->getDato();
}
