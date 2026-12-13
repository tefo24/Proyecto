#include "Calendario.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
using namespace std;

Calendario::Calendario(string sede) {
    this->sede = sede;
    generarDias();
}

void Calendario::generarDias() {
    Fecha fecha(21, 9, 2026);
    while (fecha.estaEnPeriodo()) {
        dias.insertarFinal(fecha);
        fecha = fecha.sumarDias(1);
    }
}

bool Calendario::esSedeValida() {
    return sede == "Matriz" || sede == "Latacunga" ||
           sede == "Santo Domingo";
}

// Lunes = 0, domingo = 6, como en el calendario original.
int Calendario::diaSemana(Fecha fecha) {
    int total = 5; // El 01/01/2000 fue sabado.
    for (int a = 2000; a < fecha.getAnio(); a++) {
        Fecha primero(1, 1, a);
        total += primero.esBisiesto() ? 366 : 365;
    }
    for (int m = 1; m < fecha.getMes(); m++) {
        Fecha primero(1, m, fecha.getAnio());
        total += primero.diasDelMes();
    }
    total += fecha.getDia() - 1;
    return total % 7;
}

// Algoritmo de Gauss para el intervalo 1900-2099.
Fecha Calendario::pascua(int anio) {
    int a = anio % 19;
    int b = anio % 4;
    int c = anio % 7;
    int d = (19 * a + 24) % 30;
    int e = (2 * b + 4 * c + 6 * d + 5) % 7;
    int dia = 22 + d + e;
    int mes = 3;
    if (dia > 31) {
        dia -= 31;
        mes = 4;
    }
    if (d == 29 && e == 6) dia = 19;
    if (d == 28 && e == 6 && a > 10) dia = 18;
    return Fecha(dia, mes, anio);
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
    Fecha p = pascua(a);
    if (fecha == Fecha(1, 1, a)) return "Anio Nuevo";
    if (fecha == p.sumarDias(-48)) return "Lunes de Carnaval";
    if (fecha == p.sumarDias(-47)) return "Martes de Carnaval";
    if (fecha == p.sumarDias(-2)) return "Viernes Santo";
    if (fecha == trasladar(Fecha(1, 5, a))) return "Dia del Trabajo";
    if (fecha == trasladar(Fecha(24, 5, a))) return "Batalla de Pichincha";
    if (fecha == trasladar(Fecha(10, 8, a))) return "Primer Grito de Independencia";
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

    if (sede == "Santo Domingo" && fecha == Fecha(6, 11, 2026))
        return "Provincializacion de Santo Domingo";
    if (sede == "Latacunga" && fecha == Fecha(13, 11, 2026))
        return "Independencia de Latacunga";
    if (sede == "Matriz" && fecha == Fecha(7, 12, 2026))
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
    if (!esSedeValida() || !fecha.estaEnPeriodo())
        return false;
    return !nombreFeriado(fecha).empty();
}

string Calendario::motivoNoLaboral(Fecha fecha) {
    if (!fecha.esValida())
        return "Fecha invalida";
    if (!fecha.estaEnPeriodo())
        return "Fuera del periodo academico";
    if (!esSedeValida())
        return "Sede invalida";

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
    if (!esSedeValida()) {
        cout << "Sede invalida.\n";
        return;
    }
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
void Calendario::imprimirDias(int tipo, bool inverso) {
    if (!esSedeValida()) {
        cout << "Sede invalida.\n";
        return;
    }

    Nodo<Fecha>* aux;
    if (inverso)
        aux = dias.getCola();
    else
        aux = dias.getCabeza();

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

        if (inverso)
            aux = aux->getAnterior();
        else
            aux = aux->getSiguiente();
    }
    cout << "Total: " << total << endl;
}

void Calendario::imprimirLaborales() {
    imprimirDias(1, false);
}

void Calendario::imprimirLaboralesInverso() {
    imprimirDias(1, true);
}

void Calendario::imprimirFeriados() {
    imprimirDias(2, false);
}

void Calendario::imprimirFeriadosInverso() {
    imprimirDias(2, true);
}

void Calendario::imprimirNoLaborales() {
    imprimirDias(3, false);
}

void Calendario::imprimirNoLaboralesInverso() {
    imprimirDias(3, true);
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
    cout << "\n CALENDARIO ACADEMICO SII - 2026\n";
    cout << "1. Matriz\n2. Latacunga\n3. Santo Domingo\n0. Volver\n";
    int opcionSede = leerEnteroRango("Sede: ", 0, 3);
    if (opcionSede == 0)
        return;

    string sede;
    switch (opcionSede) {
        case 1: sede = "Matriz"; break;
        case 2: sede = "Latacunga"; break;
        case 3: sede = "Santo Domingo"; break;
    }

    Calendario calendario(sede);
    int opcion;
    do {
        cout << "\n CALENDARIO - " << sede << endl;
        cout << "Periodo: 21/09/2026 - 29/01/2027\n";
        cout << "1. Imprimir laborales\n";
        cout << "2. Imprimir feriados\n";
        cout << "3. Imprimir laborales en orden inverso\n";
        cout << "4. Imprimir feriados en orden inverso\n";
        cout << "5. Imprimir no laborables\n";
        cout << "6. Imprimir no laborables en orden inverso\n";
        cout << "7. Consultar una fecha\n";
        cout << "8. Ver calendario mensual\n";
        cout << "0. Volver\n";
        opcion = leerEnteroRango("Opcion: ", 0, 8);
        switch (opcion) {
            case 1: calendario.imprimirLaborales(); break;
            case 2: calendario.imprimirFeriados(); break;
            case 3: calendario.imprimirLaboralesInverso(); break;
            case 4: calendario.imprimirFeriadosInverso(); break;
            case 5: calendario.imprimirNoLaborales(); break;
            case 6: calendario.imprimirNoLaboralesInverso(); break;
            case 8: calendario.imprimir(); break;
            case 7: {
                int dia = leerEnteroRango("Dia: ", 1, 31);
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
