#include "Validaciones.h"
#include <iostream>
#include <cstdlib>

using namespace std;

// Lee una letra ASCII o una letra espanola codificada en UTF-8.
// Avanza el puntero hasta el siguiente caracter completo.
static bool leerLetra(const char*& it,
                      const char* fin, unsigned int& letra){
    if (it == fin) return false;
    unsigned char c = *it++;
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')){
        letra = c;
        return true;
    }
    if (c != 0xC3 || it == fin) return false;
    unsigned char b = *it++;
    switch (b){
        case 0x81: case 0x89: case 0x8D: case 0x93:
        case 0x9A: case 0x9C: case 0x91:
        case 0xA1: case 0xA9: case 0xAD: case 0xB3:
        case 0xBA: case 0xBC: case 0xB1:
            letra = 0x40 + b;
            return true;
        default: return false;
    }
}

bool soloNumeros(string texto){
    if (texto.empty()) return false;
    const char* p = texto.c_str();
    const char* fin = p + texto.size();
    while (p != fin){
        if (*p < '0' || *p > '9') return false;
        p++;
    }
    return true;
}

// Para asignaturas y nombres completos guardados en archivos.
bool soloLetras(string texto){
    bool hayLetra = false;
    const char* it = texto.c_str();
    const char* fin = it + texto.size();
    while (it != fin){
        if (*it == ' '){ ++it; continue; }
        unsigned int letra;
        if (!leerLetra(it, fin, letra)) return false;
        hayLetra = true;
    }
    return hayLetra;
}

// Para un nombre o apellido individual: no admite espacios.
bool soloPalabra(string texto){
    return soloLetras(texto) && texto.find(' ') == string::npos;
}

bool validarCedula(string cedula){
    if (cedula.size() != 10 || !soloNumeros(cedula)) return false;
    const char* p = cedula.c_str();
    int provincia = (*p - '0') * 10 + (*(p + 1) - '0');
    if (provincia < 1 || provincia > 24 || *(p + 2) >= '6') return false;
    int suma = 0;
    for (int i = 0; i < 9; i++){
        int producto = (*p - '0');
        if (i % 2 == 0) producto *= 2;
        if (producto > 9) producto -= 9;
        suma += producto;
        p++;
    }
    int verificador = (10 - suma % 10) % 10;
    return verificador == *p - '0';
}

static string leerLinea(string mensaje){
    cout << mensaje;
    string entrada;
    if (!getline(cin, entrada)){
        cout << "\nFin de entrada.\n";
        exit(EXIT_SUCCESS);
    }
    return entrada;
}

int leerEntero(string mensaje){
    while (true){
        string entrada = leerLinea(mensaje);
        if (soloNumeros(entrada) && entrada.size() <= 9)
            return atoi(entrada.c_str());
        cout << "Error: ingrese solo numeros (maximo 9 digitos).\n";
    }
}

int leerEnteroRango(string mensaje, int min, int max){
    while (true){
        int n = leerEntero(mensaje);
        if (n >= min && n <= max) return n;
        cout << "Error: ingrese un numero entre " << min << " y " << max << ".\n";
    }
}

string leerTexto(string mensaje){
    while (true){
        string entrada = leerLinea(mensaje);
        if (entrada.find_first_not_of(" \t\r\n") != string::npos) return entrada;
        cout << "Error: el texto no puede estar vacio.\n";
    }
}

// En todas las lecturas de datos, escribir 0 cancela la operacion:
// las funciones de texto devuelven "0" y leerNRC devuelve 0.
string leerSoloLetras(string mensaje){
    while (true){
        string entrada = leerLinea(mensaje);
        if (entrada == "0" || soloLetras(entrada)) return entrada;
        cout << "Error: solo se permiten letras y espacios.\n";
    }
}

string leerNombreIndividual(string mensaje){
    while (true){
        string entrada = leerLinea(mensaje);
        if (entrada == "0" || soloPalabra(entrada)) return entrada;
        cout << "Error: ingrese una palabra, solo letras, sin espacios.\n";
    }
}

string leerSoloLetrasOpcional(string mensaje){
    while (true){
        string entrada = leerLinea(mensaje);
        if (entrada.empty() || entrada == "0" || soloPalabra(entrada)) return entrada;
        cout << "Error: ingrese una palabra o presione ENTER para omitir.\n";
    }
}

string leerCedula(){
    while (true){
        string entrada = leerLinea("Cedula (10 digitos, 0 para cancelar): ");
        if (entrada == "0" || validarCedula(entrada)) return entrada;
        cout << "Error: cedula ecuatoriana no valida.\n";
    }
}

int leerNRC(){
    while (true){
        string entrada = leerLinea("NRC (0001-9999, 0 para cancelar): ");
        if (soloNumeros(entrada) && entrada.size() <= 4)
            return atoi(entrada.c_str());
        cout << "Error: ingrese un NRC entre 0001 y 9999.\n";
    }
}

static unsigned int minuscula(unsigned int c){
    if ((c >= 'A' && c <= 'Z') || (c >= 0xC0 && c <= 0xDE)) return c + 32;
    return c;
}

static void agregarLetra(string& texto, unsigned int c){
    if (c < 128) texto += static_cast<char>(c);
    else {
        texto += static_cast<char>(0xC3);
        texto += static_cast<char>(c - 0x40);
    }
}

string formatoNombre(string texto){
    string resultado;
    bool inicio = true;
    const char* it = texto.c_str();
    const char* fin = it + texto.size();
    while (it != fin){
        if (*it == ' '){ resultado += *it++; inicio = true; continue; }
        const char* anterior = it;
        unsigned int c;
        if (!leerLetra(it, fin, c)){
            // Conserva caracteres ajenos al nombre si se recibe texto no validado.
            it = anterior;
            resultado += *it++;
            inicio = false;
            continue;
        }
        c = minuscula(c);
        if (inicio && ((c >= 'a' && c <= 'z') || (c >= 0xE0 && c <= 0xFE))) c -= 32;
        agregarLetra(resultado, c);
        inicio = false;
    }
    return resultado;
}

// Normaliza letras para generar correos institucionales ASCII.
string sinTildes(string texto){
    string resultado;
    const char* it = texto.c_str();
    const char* fin = it + texto.size();
    while (it != fin){
        unsigned int c;
        if (!leerLetra(it, fin, c)) continue;
        c = minuscula(c);
        switch (c){
            case 0xE1: c = 'a'; break;
            case 0xE9: c = 'e'; break;
            case 0xED: c = 'i'; break;
            case 0xF3: c = 'o'; break;
            case 0xFA: case 0xFC: c = 'u'; break;
            case 0xF1: c = 'n'; break;
        }
        resultado += static_cast<char>(c);
    }
    return resultado;
}

string leerDia(){
    cout << endl;
    cout << "1. Lunes" << endl;
    cout << "2. Martes" << endl;
    cout << "3. Miercoles" << endl;
    cout << "4. Jueves" << endl;
    cout << "5. Viernes" << endl;
    int opcion = leerEnteroRango("Escoja el dia (1-5): ", 1, 5);
    switch (opcion){
        case 1: return "Lunes";
        case 2: return "Martes";
        case 3: return "Miercoles";
        case 4: return "Jueves";
        default: return "Viernes";
    }
}
