#include "Calendario.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
using namespace std;

Calendario::Calendario() {
    generarDias();
}

void Calendario::generarDias() {
    Fecha fecha(21, 9, 2026);
    while (fecha.estaEnPeriodo()) {
        dias.insertarFinal(fecha);
        fecha = fecha.sumarDias(1);
    }
}

// Lunes = 0, domingo = 6, como en el calendario original.
int Calendario::diaSemana(Fecha fecha) {
    string nombre = fecha.obtenerDiaSemana();
    if (nombre == "Lunes") return 0;
    if (nombre == "Martes") return 1;
    if (nombre == "Miercoles") return 2;
    if (nombre == "Jueves") return 3;
    if (nombre == "Viernes") return 4;
    if (nombre == "Sabado") return 5;
    return 6;
}
Fecha Calendario::trasladar(Fecha fecha) {
    switch (diaSemana(fecha)) {
        case 1: return fecha.sumarDias(-1);
        case 2: return fecha.sumarDias(2);
        case 3: return fecha.sumarDias(1);
        case 5: return fecha.sumarDias(-1);
        case 6: return fecha.sumarDias(1);
        default: return fecha;
    }
}

string Calendario::nombreFeriadoNacional(Fecha fecha) {
    int a = fecha.getAnio();
    if (fecha == Fecha(1, 1, a)) return "Anio Nuevo";
    if (fecha == trasladar(Fecha(9, 10, a))) return "Independencia de Guayaquil";
    if (fecha == Fecha(25, 12, a)) return "Navidad";

    Fecha difuntos(2, 11, a);
    Fecha cuenca(3, 11, a);
    switch (diaSemana(difuntos)) {
        case 0: case 3: break;
        case 1: cuenca = cuenca.sumarDias(-2); break;
        case 2: difuntos = difuntos.sumarDias(2); break;
        case 4: cuenca = cuenca.sumarDias(-2); break;
        case 5: difuntos = difuntos.sumarDias(-1);
                cuenca = cuenca.sumarDias(1); break;
        case 6: difuntos = difuntos.sumarDias(2); break;
    }
    if (fecha == difuntos) return "Dia de los Difuntos";
    if (fecha == cuenca) return "Independencia de Cuenca";
    return "";
}

string Calendario::nombreFeriado(Fecha fecha) {
    if (!fecha.estaEnPeriodo()) return "";
    string nacional = nombreFeriadoNacional(fecha);
    if (!nacional.empty()) return nacional;

    if (fecha == Fecha(7, 12, 2026))
        return "Fundacion de Quito";
    return "";
}

bool Calendario::esReceso(Fecha fecha) {
    if (fecha.getAnio() != 2026 || fecha.getMes() != 12)
        return false;

    int dia = fecha.getDia();
    return dia == 24 || (dia >= 28 && dia <= 31);
}

bool Calendario::esFeriado(Fecha fecha) {
    if (!fecha.estaEnPeriodo())
        return false;
    return !nombreFeriado(fecha).empty();
}

string Calendario::motivoNoLaboral(Fecha fecha) {
    if (!fecha.esValida())
        return "Fecha invalida";
    if (!fecha.estaEnPeriodo())
        return "Fuera del periodo academico";

    string motivo = nombreFeriado(fecha);
    if (!motivo.empty())
        return motivo;
    if (fecha == Fecha(20, 11, 2026))
        return "Suspension nacional - Decreto 507";
    if (fecha.esFinDeSemana())
        return "Fin de semana";
    if (esReceso(fecha))
        return "Receso academico";
    return "";
}

bool Calendario::esLaboral(Fecha fecha) {
    return motivoNoLaboral(fecha).empty();
}

const char* Calendario::nombreMes(int mes) {
    switch (mes) {
        case 1: return "ENERO"; case 2: return "FEBRERO";
        case 3: return "MARZO"; case 4: return "ABRIL";
        case 5: return "MAYO"; case 6: return "JUNIO";
        case 7: return "JULIO"; case 8: return "AGOSTO";
        case 9: return "SEPTIEMBRE"; case 10: return "OCTUBRE";
        case 11: return "NOVIEMBRE"; case 12: return "DICIEMBRE";
        default: return "";
    }
}

// Vista mensual del calendario original, limitada al periodo academico.
void Calendario::imprimir() {
    Nodo<Fecha>* aux = dias.getCabeza();
    while (aux != nullptr) {
        Fecha fecha = aux->getDato();
        int mes = fecha.getMes();
        int anio = fecha.getAnio();
        cout << "\n====== " << nombreMes(mes) << " " << anio << " ======\n";
        cout << " Lun  Mar  Mie  Jue  Vie  Sab  Dom\n";
        int columna = diaSemana(fecha);
        for (int i = 0; i < columna; i++) cout << "     ";
        while (aux != nullptr && aux->getDato().getMes() == mes &&
               aux->getDato().getAnio() == anio) {
            fecha = aux->getDato();
            cout << setw(3) << fecha.getDia();
            if (esFeriado(fecha)) cout << "* ";
            else if (!esLaboral(fecha)) cout << "- ";
            else cout << "  ";
            columna++;
            if (columna == 7) { cout << '\n'; columna = 0; }
            aux = aux->getSiguiente();
        }
        if (columna != 0) cout << '\n';
    }
    cout << "* = Feriado; - = Otro dia no laboral.\n";
    cout << "Total de dias laborales: " << contarLaborales() << endl;
}

// tipo 1: laborales, 2: feriados, 3: todos los no laborables.
void Calendario::imprimirDias(int tipo) {

    Nodo<Fecha>* aux = dias.getCabeza();

    int total = 0;
    while (aux != nullptr) {
        Fecha fecha = aux->getDato();
        bool mostrar = false;
        if (tipo == 1)
            mostrar = esLaboral(fecha);
        else if (tipo == 2)
            mostrar = esFeriado(fecha);
        else if (tipo == 3)
            mostrar = !esLaboral(fecha);

        if (mostrar) {
            fecha.imprimir();
            cout << " - " << fecha.obtenerDiaSemana();
            if (tipo != 1)
                cout << " - " << motivoNoLaboral(fecha);
            cout << endl;
            total++;
        }

        aux = aux->getSiguiente();
    }
    cout << "Total: " << total << endl;
}

void Calendario::imprimirLaborales() {
    imprimirDias(1);
}

void Calendario::imprimirFeriados() {
    imprimirDias(2);
}

void Calendario::imprimirNoLaborales() {
    imprimirDias(3);
}

int Calendario::contarLaborales() {
    int total = 0;
    Nodo<Fecha>* aux = dias.getCabeza();
    while (aux != nullptr) {
        if (esLaboral(aux->getDato()))
            total++;
        aux = aux->getSiguiente();
    }
    return total;
}

void menuCalendario() {
    Calendario calendario;
    int opcion;
    do {
        cout << "\n CALENDARIO ACADEMICO SII - 2026 (Matriz)" << endl;
        cout << "Periodo: 21/09/2026 - 29/01/2027\n";
        cout << "1. Imprimir laborales\n";
        cout << "2. Imprimir feriados\n";
        cout << "3. Imprimir no laborables\n";
        cout << "4. Consultar una fecha\n";
        cout << "5. Ver calendario mensual\n";
        cout << "0. Volver\n";
        opcion = leerEnteroRango("Opcion: ", 0, 5);
        switch (opcion) {
            case 1: calendario.imprimirLaborales(); break;
            case 2: calendario.imprimirFeriados(); break;
            case 3: calendario.imprimirNoLaborales(); break;
            case 5: calendario.imprimir(); break;
            case 4: {
                int dia = leerEnteroRango("Dia (0 para cancelar): ", 0, 31);
                if (dia == 0) break;
                int mes = leerEnteroRango("Mes: ", 1, 12);
                int anio = leerEnteroRango("Anio: ", 2026, 2027);
                Fecha fecha(dia, mes, anio);
                if (calendario.esLaboral(fecha))
                    cout << "Dia laboral.\n";
                else
                    cout << calendario.motivoNoLaboral(fecha) << endl;
                break;
            }
        }
    } while (opcion != 0);
}
