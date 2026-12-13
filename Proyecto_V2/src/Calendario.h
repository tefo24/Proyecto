#ifndef CALENDARIO_H
#define CALENDARIO_H

#include "Fecha.h"
#include "Lista_Doble.h"
#include <string>

class Calendario {
private:
    Lista_Doble<Fecha> dias;

    void generarDias();
    int diaSemana(Fecha fecha);
    Fecha trasladar(Fecha fecha);
    std::string nombreFeriadoNacional(Fecha fecha);
    const char* nombreMes(int mes);
    std::string nombreFeriado(Fecha fecha);
    bool esReceso(Fecha fecha);
    void imprimirDias(int tipo);

public:
    Calendario();
    bool esFeriado(Fecha fecha);
    bool esLaboral(Fecha fecha);
    std::string motivoNoLaboral(Fecha fecha);
    void imprimir();
    void imprimirLaborales();
    void imprimirFeriados();
    void imprimirNoLaborales();
    int contarLaborales();
};

void menuCalendario();

#endif
