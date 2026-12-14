#ifndef GESTION_H
#define GESTION_H

#include <string>
#include "Lista_Doble.h"
#include "Asignatura.h"
#include "Docente.h"
#include "Registro.h"

void ingresarAsignatura(Lista_Doble<Asignatura>& asignaturas);
void agregarHorarioAsignatura(Lista_Doble<Asignatura>& asignaturas);
void consultarAsignatura(Lista_Doble<Asignatura>& asignaturas);
void eliminarAsignatura(Lista_Doble<Asignatura>& asignaturas);
void imprimirAsignaturas(Lista_Doble<Asignatura>& asignaturas);
void dibujarArbolAsignaturas(Lista_Doble<Asignatura>& asignaturas);
bool franjaRepetida(Asignatura& asignatura, Fecha fecha, int franja);

void ingresarDocente(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas);
void consultarDocente(Lista_Doble<Docente>& docentes);
void eliminarDocente(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas);
void imprimirDocentes(Lista_Doble<Docente>& docentes);
void asignarAsignatura(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas);
bool puedeAsignar(Docente& docente, Asignatura& asignatura);
void mostrarTablaCorreos(Lista_Doble<Docente>& docentes);
void dibujarArbolDocentes(Lista_Doble<Docente>& docentes);
std::string generarCorreo(std::string primerNombre, std::string segundoNombre, std::string primerApellido, Lista_Doble<Docente>& docentes);

void registrarEntrada(Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros);
void registrarSalida(Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros);
void imprimirRegistros(Lista_Doble<Registro>& registros);

#endif
