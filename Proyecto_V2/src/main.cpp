#include <iostream>
#include "Lista_Doble.h"
#include "Asignatura.h"
#include "Docente.h"
#include "Registro.h"
#include "Validaciones.h"
#include "Gestion.h"
#include "Archivos.h"
using namespace std;

void menuAsignaturas(Lista_Doble<Asignatura>& asignaturas){
    int opcion;
    do {
        cout << endl << " ASIGNATURAS " << endl;
        cout << "1. Ingresar asignatura" << endl;
        cout << "2. Agregar horario a una asignatura" << endl;
        cout << "3. Consultar asignatura" << endl;
        cout << "4. Eliminar asignatura" << endl;
        cout << "5. Imprimir asignaturas" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEnteroRango("Opcion: ", 0, 5);
        switch (opcion){
            case 1: ingresarAsignatura(asignaturas); break;
            case 2: agregarHorarioAsignatura(asignaturas); break;
            case 3: consultarAsignatura(asignaturas); break;
            case 4: eliminarAsignatura(asignaturas); break;
            case 5: imprimirAsignaturas(asignaturas); break;
        }
    } while (opcion != 0);
}

void menuDocentes(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas){
    int opcion;
    do {
        cout << endl << " DOCENTES " << endl;
        cout << "1. Ingresar docente" << endl;
        cout << "2. Consultar docente" << endl;
        cout << "3. Eliminar docente" << endl;
        cout << "4. Imprimir docentes" << endl;
        cout << "5. Asignar asignatura a un docente" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEnteroRango("Opcion: ", 0, 5);
        switch (opcion){
            case 1: ingresarDocente(docentes, asignaturas); break;
            case 2: consultarDocente(docentes); break;
            case 3: eliminarDocente(docentes, asignaturas); break;
            case 4: imprimirDocentes(docentes); break;
            case 5: asignarAsignatura(docentes, asignaturas); break;
        }
    } while (opcion != 0);
}

int main(){
    Lista_Doble<Asignatura> asignaturas;
    Lista_Doble<Docente> docentes;
    Lista_Doble<Registro> registros;

    cargarTodo(asignaturas, docentes, registros);

    int opcion;
    do {
        Tiempo ahora;
        ahora = ahora.horaActual();
        cout << endl << " REGISTRO DE ASISTENCIA DOCENTE " << endl;
        cout << " " << ahora.getFecha().obtenerDiaSemana() << " ";
        ahora.imprimir();
        cout << endl;
        cout << "1. Asignaturas" << endl;
        cout << "2. Docentes" << endl;
        cout << "3. Registrar entrada" << endl;
        cout << "4. Registrar salida" << endl;
        cout << "5. Ver registros" << endl;
        cout << "0. Salir" << endl;
        opcion = leerEnteroRango("Opcion: ", 0, 5);
        switch (opcion){
            case 1: menuAsignaturas(asignaturas); guardarTodo(asignaturas, docentes, registros); break;
            case 2: menuDocentes(docentes, asignaturas); guardarTodo(asignaturas, docentes, registros); break;
            case 3: registrarEntrada(docentes, registros); guardarTodo(asignaturas, docentes, registros); break;
            case 4: registrarSalida(docentes, registros); guardarTodo(asignaturas, docentes, registros); break;
            case 5: imprimirRegistros(registros); break;
        }
    } while (opcion != 0);

    guardarTodo(asignaturas, docentes, registros);
    cout << "Datos guardados. Hasta luego" << endl;
    return 0;
}
