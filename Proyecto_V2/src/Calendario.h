#ifndef CALENDARIO_H
#define CALENDARIO_H

#include "Fecha.h"
#include "Lista_Doble.h"
#include <string>

class Calendario {
private:
    Lista_Doble<Fecha> dias;
    std::string sede;

    void generarDias();
    int diaSemana(Fecha fecha);
    Fecha pascua(int anio);
    Fecha trasladar(Fecha fecha);
    std::string nombreFeriadoNacional(Fecha fecha);
    const char* nombreMes(int mes);
    std::string nombreFeriado(Fecha fecha);
    bool esReceso(Fecha fecha);
    bool esSedeValida();
    void imprimirDias(int tipo, bool inverso);

public:
    Calendario(std::string sede);
    bool esFeriado(Fecha fecha);
    bool esLaboral(Fecha fecha);
    std::string motivoNoLaboral(Fecha fecha);
    void imprimir();
    void imprimirLaborales();
    void imprimirLaboralesInverso();
    void imprimirFeriados();
    void imprimirFeriadosInverso();
    void imprimirNoLaborales();
    void imprimirNoLaboralesInverso();
    int contarLaborales();
};

void menuCalendario();

#endif
