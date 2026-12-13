#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "Lista_Doble.h"
#include "Asignatura.h"
#include "Docente.h"
#include "Registro.h"

bool conservarUltimoNrc(Lista_Doble<Asignatura>& asignaturas);
bool reservarNrc(Lista_Doble<Asignatura>& asignaturas, int& nrc);

// Conserva horarios semanales y fechas unicas en los archivos TXT.
void guardarAsignaturas(Lista_Doble<Asignatura>& asignaturas);
void guardarDocentes(Lista_Doble<Docente>& docentes);
void guardarRegistros(Lista_Doble<Registro>& registros);

void cargarAsignaturas(Lista_Doble<Asignatura>& asignaturas);
void cargarDocentes(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas);
void cargarRegistros(Lista_Doble<Registro>& registros);

void guardarTodo(Lista_Doble<Asignatura>& asignaturas, Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros);
void cargarTodo(Lista_Doble<Asignatura>& asignaturas, Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros);

#endif
