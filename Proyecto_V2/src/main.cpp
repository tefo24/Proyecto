#include <iostream>
#include "Lista_Doble.h"
#include "Asignatura.h"
#include "Docente.h"
#include "Registro.h"
#include "Validaciones.h"
#include "Gestion.h"
#include "Archivos.h"
#include "Calendario.h"
#include "Tiempo.h"
using namespace std;

void encabezado(const char* titulo){
    cout << "\n==================================================\n";
    cout << titulo << endl;
    cout << "==================================================\n";
}

void mostrarMenuPrincipal(){
    Tiempo ahora;
    ahora = ahora.horaActual();
    Fecha hoy = ahora.getFecha();

    encabezado("REGISTRO DE ASISTENCIA DOCENTE");
    cout << "UNIVERSIDAD DE LAS FUERZAS ARMADAS ESPE" << endl;
    cout << "Periodo SII - 2026: 21/09/2026 - 29/01/2027" << endl;
    if (ahora.esValida() && hoy.esValida()){
        cout << "Fecha y hora: " << hoy.obtenerDiaSemana() << " ";
        ahora.imprimir();
        cout << endl;
        if (!hoy.estaEnPeriodo())
            cout << "Asistencia: fuera del periodo academico." << endl;
        else if (hoy.esFinDeSemana())
            cout << "Asistencia: fin de semana." << endl;
        else {
            Calendario calendario;
            if (calendario.esLaboral(hoy))
                cout << "Asistencia: dia laboral." << endl;
            else
                cout << "Asistencia: " << calendario.motivoNoLaboral(hoy) << "." << endl;
        }
    } else {
        cout << "No se pudo obtener la fecha y hora del sistema." << endl;
    }
    cout << "--------------------------------------------------\n";
    cout << "1. Asignaturas\n";
    cout << "2. Docentes\n";
    cout << "3. Registrar entrada\n";
    cout << "4. Registrar salida\n";
    cout << "5. Ver registros\n";
    cout << "6. Calendario academico\n";
    cout << "0. Salir\n";
}


// Se guarda despues de cada operacion para no perder datos si se cierra la ventana.
void menuAsignaturas(Lista_Doble<Asignatura>& asignaturas, Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros){
    int opcion;
    do {
        encabezado("GESTION DE ASIGNATURAS");
        cout << "1. Ingresar asignatura" << endl;
        cout << "2. Agregar horario a una asignatura" << endl;
        cout << "3. Consultar asignatura (Arbol Radix)" << endl;
        cout << "4. Eliminar asignatura" << endl;
        cout << "5. Imprimir asignaturas (Radix Sort)" << endl;
        cout << "6. Ver arbol radix grafico (NRC)" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEnteroRango("Opcion: ", 0, 6);
        switch (opcion){
            case 1: ingresarAsignatura(asignaturas); break;
            case 2: agregarHorarioAsignatura(asignaturas); break;
            case 3: consultarAsignatura(asignaturas); break;
            case 4: eliminarAsignatura(asignaturas); break;
            case 5: imprimirAsignaturas(asignaturas); break;
            case 6: dibujarArbolAsignaturas(asignaturas); break;
        }
        if (opcion != 0) guardarTodo(asignaturas, docentes, registros);
    } while (opcion != 0);
}

void menuDocentes(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas, Lista_Doble<Registro>& registros){
    int opcion;
    do {
        encabezado("GESTION DE DOCENTES");
        cout << "1. Ingresar docente" << endl;
        cout << "2. Consultar docente (Arbol Radix)" << endl;
        cout << "3. Eliminar docente" << endl;
        cout << "4. Imprimir docentes" << endl;
        cout << "5. Asignar asignatura a un docente (NRC ordenados)" << endl;
        cout << "6. Ver tabla hash de correos" << endl;
        cout << "7. Ver arbol radix grafico (cedulas)" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEnteroRango("Opcion: ", 0, 7);
        switch (opcion){
            case 1: ingresarDocente(docentes, asignaturas); break;
            case 2: consultarDocente(docentes); break;
            case 3: eliminarDocente(docentes, asignaturas); break;
            case 4: imprimirDocentes(docentes); break;
            case 5: asignarAsignatura(docentes, asignaturas); break;
            case 6: mostrarTablaCorreos(docentes); break;
            case 7: dibujarArbolDocentes(docentes); break;
        }
        if (opcion != 0) guardarTodo(asignaturas, docentes, registros);
    } while (opcion != 0);
}

int main(){
    Lista_Doble<Asignatura> asignaturas;
    Lista_Doble<Docente> docentes;
    Lista_Doble<Registro> registros;

    cargarTodo(asignaturas, docentes, registros);

    int opcion;
    do {
        mostrarMenuPrincipal();
        opcion = leerEnteroRango("Opcion: ", 0, 6);
        switch (opcion){
            case 1: menuAsignaturas(asignaturas, docentes, registros); break;
            case 2: menuDocentes(docentes, asignaturas, registros); break;
            case 3: registrarEntrada(docentes, registros); guardarTodo(asignaturas, docentes, registros); break;
            case 4: registrarSalida(docentes, registros); guardarTodo(asignaturas, docentes, registros); break;
            case 5: imprimirRegistros(registros); break;
            case 6: menuCalendario(); break;
        }
    } while (opcion != 0);

    guardarTodo(asignaturas, docentes, registros);
    cout << "Datos guardados. Hasta luego" << endl;
    return 0;
}
