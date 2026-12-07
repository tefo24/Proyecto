#include "Archivos.h"
#include "Validaciones.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

const string ARCHIVO_ASIGNATURAS = "asignaturas.txt";
const string ARCHIVO_DOCENTES = "docentes.txt";
const string ARCHIVO_REGISTROS = "registros.txt";

static bool aEntero(string texto, int& resultado){
    bool negativo = false;
    if (!texto.empty() && texto[0] == '-'){
        negativo = true;
        texto = texto.substr(1);
    }
    if (!soloNumeros(texto) || texto.size() > 9){
        return false;
    }
    resultado = stoi(texto);
    if (negativo) resultado = -resultado;
    return true;
}

static string tiempoATexto(Tiempo t){
    if (t.getHora() == -1){
        return "-1";
    }
    Fecha f = t.getFecha();
    return to_string(f.getDia()) + "," + to_string(f.getMes()) + "," + to_string(f.getAnio()) + "," +
           to_string(t.getHora()) + "," + to_string(t.getMinuto()) + "," + to_string(t.getSegundo());
}

static bool textoATiempo(string texto, Tiempo& t){
    stringstream ss(texto);
    string dTxt, mTxt, aTxt, hTxt, miTxt, sTxt;
    getline(ss, dTxt, ',');
    getline(ss, mTxt, ',');
    getline(ss, aTxt, ',');
    getline(ss, hTxt, ',');
    getline(ss, miTxt, ',');
    getline(ss, sTxt, ',');
    int d, m, a, h, mi, s;
    if (!aEntero(dTxt, d) || !aEntero(mTxt, m) || !aEntero(aTxt, a) ||
        !aEntero(hTxt, h) || !aEntero(miTxt, mi) || !aEntero(sTxt, s)){
        return false;
    }
    t = Tiempo(h, mi, s);
    t.setFecha(Fecha(d, m, a));
    return true;
}

void guardarAsignaturas(Lista_Doble<Asignatura>& asignaturas){
    ofstream archivo(ARCHIVO_ASIGNATURAS);
    if (!archivo.is_open()){
        cout << "No se pudo crear " << ARCHIVO_ASIGNATURAS << endl;
        return;
    }
    int cantidad = 0;
    for (Nodo<Asignatura>* nodo = asignaturas.getCabeza(); nodo != nullptr; nodo = nodo->getSiguiente()){
        Asignatura& a = nodo->getDato();
        int total = 0;
        for (Nodo<Horario>* h = a.getHorarios().getCabeza(); h != nullptr; h = h->getSiguiente()){
            total++;
        }
        archivo << a.getNrc() << ";" << a.getNombre() << ";" << total;
        for (Nodo<Horario>* h = a.getHorarios().getCabeza(); h != nullptr; h = h->getSiguiente()){
            Horario& ho = h->getDato();
            archivo << ";" << ho.getId_Horario() << "," << ho.getFranja() << "," << ho.getDia();
        }
        archivo << endl;
        cantidad++;
    }
    archivo.close();
    cout << "Asignaturas guardadas: " << cantidad << endl;
}

void cargarAsignaturas(Lista_Doble<Asignatura>& asignaturas){
    ifstream archivo(ARCHIVO_ASIGNATURAS);
    if (!archivo.is_open()){
        cout << "No existe " << ARCHIVO_ASIGNATURAS << " (se empieza con la lista vacia)" << endl;
        return;
    }
    asignaturas = Lista_Doble<Asignatura>();
    string linea;
    int cantidad = 0;
    while (getline(archivo, linea)){
        if (linea.empty()) continue;
        stringstream ss(linea);
        string nrcTxt, nombre, totalTxt;
        getline(ss, nrcTxt, ';');
        getline(ss, nombre, ';');
        getline(ss, totalTxt, ';');
        int nrc, total;
        if (!aEntero(nrcTxt, nrc) || !aEntero(totalTxt, total) || nombre.empty()){
            cout << "Linea invalida en " << ARCHIVO_ASIGNATURAS << " (se ignora)" << endl;
            continue;
        }
        Asignatura asignatura(nrc, formatoNombre(nombre));
        for (int i = 0; i < total; i++){
            string bloque;
            if (!getline(ss, bloque, ';')) break;
            stringstream sh(bloque);
            string idTxt, franjaTxt, dia;
            getline(sh, idTxt, ',');
            getline(sh, franjaTxt, ',');
            getline(sh, dia, ',');
            int id, franja;
            if (aEntero(idTxt, id) && aEntero(franjaTxt, franja)){
                asignatura.agregarHorario(Horario(id, dia, franja));
            }
        }
        asignaturas.insertarFinal(asignatura);
        cantidad++;
    }
    archivo.close();
    cout << "Asignaturas cargadas: " << cantidad << endl;
}

void guardarDocentes(Lista_Doble<Docente>& docentes){
    ofstream archivo(ARCHIVO_DOCENTES);
    if (!archivo.is_open()){
        cout << "No se pudo crear " << ARCHIVO_DOCENTES << endl;
        return;
    }
    int cantidad = 0;
    for (Nodo<Docente>* nodo = docentes.getCabeza(); nodo != nullptr; nodo = nodo->getSiguiente()){
        Docente& d = nodo->getDato();
        archivo << d.getCedula() << ";" << d.getNombre() << ";" << d.getApellido() << ";";
        bool primera = true;
        for (Nodo<Asignatura>* a = d.getAsignaturas().getCabeza(); a != nullptr; a = a->getSiguiente()){
            if (!primera) archivo << ",";
            archivo << a->getDato().getNrc();
            primera = false;
        }
        archivo << ";" << d.getCorreo() << endl;
        cantidad++;
    }
    archivo.close();
    cout << "Docentes guardados: " << cantidad << endl;
}

void cargarDocentes(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas){
    ifstream archivo(ARCHIVO_DOCENTES);
    if (!archivo.is_open()){
        cout << "No existe " << ARCHIVO_DOCENTES << " (se empieza con la lista vacia)" << endl;
        return;
    }
    docentes = Lista_Doble<Docente>();
    string linea;
    int cantidad = 0;
    while (getline(archivo, linea)){
        if (linea.empty()) continue;
        stringstream ss(linea);
        string cedula, nombre, apellido, nrcs, correo;
        getline(ss, cedula, ';');
        getline(ss, nombre, ';');
        getline(ss, apellido, ';');
        getline(ss, nrcs, ';');
        getline(ss, correo, ';');
        if (!validarCedula(cedula) || !soloLetras(nombre) || !soloLetras(apellido)){
            cout << "Linea invalida en " << ARCHIVO_DOCENTES << " (se ignora)" << endl;
            continue;
        }
        Docente docente(cedula, formatoNombre(nombre), formatoNombre(apellido), correo);
        stringstream sn(nrcs);
        string nrcTxt;
        while (getline(sn, nrcTxt, ',')){
            int nrc;
            if (!aEntero(nrcTxt, nrc)) continue;
            Nodo<Asignatura>* encontrada = asignaturas.buscar(Asignatura(nrc, ""));
            if (encontrada != nullptr){
                for (Nodo<Horario>* h = encontrada->getDato().getHorarios().getCabeza(); h != nullptr; h = h->getSiguiente()){
                    h->getDato().ocupar();
                }
                docente.getAsignaturas().insertarFinal(encontrada->getDato());
            }
        }
        docentes.insertarFinal(docente);
        cantidad++;
    }
    archivo.close();
    cout << "Docentes cargados: " << cantidad << endl;
}

void guardarRegistros(Lista_Doble<Registro>& registros){
    ofstream archivo(ARCHIVO_REGISTROS);
    if (!archivo.is_open()){
        cout << "No se pudo crear " << ARCHIVO_REGISTROS << endl;
        return;
    }
    int cantidad = 0;
    for (Nodo<Registro>* nodo = registros.getCabeza(); nodo != nullptr; nodo = nodo->getSiguiente()){
        Registro& r = nodo->getDato();
        archivo << r.getCedula() << ";" << r.getNrc() << ";" << r.getId_Horario() << ";"
                << tiempoATexto(r.getHora_Entrada()) << ";" << tiempoATexto(r.getHora_Salida()) << endl;
        cantidad++;
    }
    archivo.close();
    cout << "Registros guardados: " << cantidad << endl;
}

void cargarRegistros(Lista_Doble<Registro>& registros){
    ifstream archivo(ARCHIVO_REGISTROS);
    if (!archivo.is_open()){
        cout << "No existe " << ARCHIVO_REGISTROS << " (se empieza con la lista vacia)" << endl;
        return;
    }
    registros = Lista_Doble<Registro>();
    string linea;
    int cantidad = 0;
    while (getline(archivo, linea)){
        if (linea.empty()) continue;
        stringstream ss(linea);
        string cedula, nrcTxt, idTxt, entradaTxt, salidaTxt;
        getline(ss, cedula, ';');
        getline(ss, nrcTxt, ';');
        getline(ss, idTxt, ';');
        getline(ss, entradaTxt, ';');
        getline(ss, salidaTxt, ';');
        int nrc, id;
        Tiempo entrada;
        if (!validarCedula(cedula) || !aEntero(nrcTxt, nrc) || !aEntero(idTxt, id) || !textoATiempo(entradaTxt, entrada)){
            cout << "Linea invalida en " << ARCHIVO_REGISTROS << " (se ignora)" << endl;
            continue;
        }
        Registro registro(cedula, nrc, id);
        registro.registrarEntrada(entrada);
        Tiempo salida;
        if (salidaTxt != "-1" && textoATiempo(salidaTxt, salida)){
            registro.registrarSalida(salida);
        }
        registros.insertarFinal(registro);
        cantidad++;
    }
    archivo.close();
    cout << "Registros cargados: " << cantidad << endl;
}

void guardarTodo(Lista_Doble<Asignatura>& asignaturas, Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros){
    guardarAsignaturas(asignaturas);
    guardarDocentes(docentes);
    guardarRegistros(registros);
}

void cargarTodo(Lista_Doble<Asignatura>& asignaturas, Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros){
    cargarAsignaturas(asignaturas);
    cargarDocentes(docentes, asignaturas);
    cargarRegistros(registros);
}
