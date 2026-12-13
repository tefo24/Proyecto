#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <string>

bool soloNumeros(std::string texto);
bool soloLetras(std::string texto);
bool soloPalabra(std::string texto);
bool validarCedula(std::string cedula);
int leerEntero(std::string mensaje);
int leerEnteroRango(std::string mensaje, int min, int max);
std::string leerTexto(std::string mensaje);
std::string leerSoloLetras(std::string mensaje);
std::string leerNombreIndividual(std::string mensaje);
std::string leerSoloLetrasOpcional(std::string mensaje);
std::string leerDia();
std::string leerCedula();
int leerNRC();
std::string formatoNombre(std::string texto);
std::string sinTildes(std::string texto);

#endif
