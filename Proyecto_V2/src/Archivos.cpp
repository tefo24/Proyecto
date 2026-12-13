#include "Archivos.h"
#include "Validaciones.h"
#include "Calendario.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

const string ARCHIVO_ASIGNATURAS = "asignaturas.txt";
const string ARCHIVO_DOCENTES = "docentes.txt";
const string ARCHIVO_REGISTROS = "registros.txt";

static bool aEntero(string texto, int& resultado){
    bool negativo = false;
    if (!texto.empty() && texto.front() == '-'){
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

// Reserva el siguiente NRC antes de entregarlo. Los NRC eliminados no se reutilizan.
static bool obtenerUltimoNrc(Lista_Doble<Asignatura>& asignaturas, int& ultimo){
    ultimo = 0;
    ifstream contador("ultimo_nrc.txt");
    if (contador.is_open()){
        string texto;
        string extra;
        if (!(contador >> texto) || !aEntero(texto, ultimo) ||
            ultimo < 0 || ultimo > 9999 || (contador >> extra)){
            cout << "Contador NRC invalido. Revise ultimo_nrc.txt" << endl;
            return false;
        }
        contador.close();
    }
    Nodo<Asignatura>* aux = asignaturas.getCabeza();
    while (aux != nullptr){
        if (aux->getDato().getNrc() > ultimo)
            ultimo = aux->getDato().getNrc();
        aux = aux->getSiguiente();
    }
    // Protege tambien los identificadores que aun existen en el historial.
    ifstream historial(ARCHIVO_REGISTROS);
    string linea;
    while (getline(historial, linea)){
        stringstream ss(linea);
        string cedula, texto;
        int anterior;
        if (getline(ss, cedula, ';') && getline(ss, texto, ';') &&
            aEntero(texto, anterior) && anterior > ultimo)
            ultimo = anterior;
    }
    return true;
}

static bool guardarUltimoNrc(int ultimo){
    ofstream salida("ultimo_nrc.txt");
    if (!salida.is_open()){
        cout << "No se pudo guardar el contador NRC" << endl;
        return false;
    }
    salida << ultimo << endl;
    salida.close();
    if (salida.fail()){
        cout << "Error al guardar el contador NRC" << endl;
        return false;
    }
    return true;
}

bool conservarUltimoNrc(Lista_Doble<Asignatura>& asignaturas){
    int ultimo;
    if (!obtenerUltimoNrc(asignaturas, ultimo))
        return false;
    if (ultimo > 9999){
        cout << "Existe un NRC anterior fuera del rango de cuatro digitos" << endl;
        return false;
    }
    return guardarUltimoNrc(ultimo);
}

bool reservarNrc(Lista_Doble<Asignatura>& asignaturas, int& nrc){
    nrc = 0;
    int ultimo;
    if (!obtenerUltimoNrc(asignaturas, ultimo))
        return false;
    if (ultimo >= 9999){
        cout << "No quedan NRC disponibles de cuatro digitos" << endl;
        return false;
    }
    if (!guardarUltimoNrc(ultimo + 1))
        return false;
    nrc = ultimo + 1;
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
    Fecha fecha(d, m, a);
    Tiempo temporal(h, mi, s);
    if (!fecha.esValida() || !temporal.esValida() || !ss.eof())
        return false;
    temporal.setFecha(fecha);
    t = temporal;
    return true;
}

// Formato antiguo: id,franja,dia (horario semanal).
// Formato nuevo: id,franja,dia,diaFecha,mes,anio (fecha unica).
static bool leerHorarioGuardado(string bloque, Horario& horario){
    stringstream sh(bloque);
    string idTxt, franjaTxt, dia;
    int id, franja;
    if (!getline(sh, idTxt, ',') || !getline(sh, franjaTxt, ',') ||
        !getline(sh, dia, ',') || !aEntero(idTxt, id) ||
        !aEntero(franjaTxt, franja) || id <= 0 || franja < 1 || franja > 7)
        return false;

    if (sh.eof()){
        horario = Horario(id, dia, franja);
    }else{
        string dTxt, mTxt, aTxt;
        int d, m, a;
        if (!getline(sh, dTxt, ',') || !getline(sh, mTxt, ',') ||
            !getline(sh, aTxt, ',') || !sh.eof() ||
            !aEntero(dTxt, d) || !aEntero(mTxt, m) || !aEntero(aTxt, a))
            return false;
        Fecha fecha(d, m, a);
        if (!fecha.estaEnPeriodo() || fecha.esFinDeSemana() ||
            fecha.obtenerDiaSemana() != dia)
            return false;
        horario = Horario(id, fecha, franja);
    }
    return horario.coincideFecha(horario.getFecha());
}

static bool horarioDuplicado(Asignatura& asignatura, Horario& horario){
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        Horario& anterior = aux->getDato();
        if (anterior.getId_Horario() == horario.getId_Horario() ||
            anterior.seCruza(horario))
            return true;
        aux = aux->getSiguiente();
    }
    return false;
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
        archivo << a.getNrcTexto() << ";" << a.getNombre() << ";" << total;
        for (Nodo<Horario>* h = a.getHorarios().getCabeza(); h != nullptr; h = h->getSiguiente()){
            Horario& ho = h->getDato();
            archivo << ";" << ho.getId_Horario() << "," << ho.getFranja() << "," << ho.getDia();
            if (!ho.esSemanal()){
                Fecha f = ho.getFecha();
                archivo << "," << f.getDia() << "," << f.getMes() << "," << f.getAnio();
            }
        }
        archivo << ";" << a.getSede() << ";" << a.getDepartamento() << endl;
        cantidad++;
    }
    archivo.close();
    if (archivo.fail()){
        cout << "Error al guardar asignaturas" << endl;
        return;
    }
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
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;
        stringstream ss(linea);
        string nrcTxt, nombre, totalTxt;
        getline(ss, nrcTxt, ';');
        getline(ss, nombre, ';');
        getline(ss, totalTxt, ';');
        int nrc, total;
        if (!aEntero(nrcTxt, nrc) || !aEntero(totalTxt, total) || nombre.empty() ||
            nrc < 1 || nrc > 9999 || total < 0 ||
            asignaturas.buscar(Asignatura(nrc, "")) != nullptr){
            cout << "Linea invalida en " << ARCHIVO_ASIGNATURAS << " (se ignora)" << endl;
            continue;
        }
        Asignatura asignatura(nrc, formatoNombre(nombre));
        bool valido = true;
        for (int i = 0; i < total; i++){
            string bloque;
            Horario horario;
            if (!getline(ss, bloque, ';') || !leerHorarioGuardado(bloque, horario) ||
                horarioDuplicado(asignatura, horario)){
                valido = false;
                break;
            }
            asignatura.agregarHorario(horario);
        }
        if (!valido){
            cout << "Horarios invalidos o repetidos en NRC " << nrcTxt << " (se ignora la asignatura)" << endl;
            continue;
        }
        string sede, departamento;
        if (getline(ss, sede, ';') && !sede.empty())
            asignatura.setSede(sede);
        if (getline(ss, departamento, ';') && !departamento.empty())
            asignatura.setDepartamento(departamento);

        // Los registros antiguos pueden no tener sede definida.
        if (sede == "Matriz" || sede == "Latacunga" || sede == "Santo Domingo"){
            Calendario calendario(sede);
            Nodo<Horario>* h = asignatura.getHorarios().getCabeza();
            while (h != nullptr){
                Horario& horario = h->getDato();
                if (!horario.esSemanal() && !horario.esValido(calendario)){
                    valido = false;
                    break;
                }
                h = h->getSiguiente();
            }
        }
        if (!valido){
            cout << "Fecha no laboral en NRC " << nrcTxt << " (se ignora la asignatura)" << endl;
            continue;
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
    if (archivo.fail()){
        cout << "Error al guardar docentes" << endl;
        return;
    }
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
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;
        stringstream ss(linea);
        string cedula, nombre, apellido, nrcs, correo;
        getline(ss, cedula, ';');
        getline(ss, nombre, ';');
        getline(ss, apellido, ';');
        getline(ss, nrcs, ';');
        getline(ss, correo, ';');
        if (!validarCedula(cedula) || !soloLetras(nombre) || !soloLetras(apellido) ||
            docentes.buscar(Docente(cedula, "", "", "")) != nullptr){
            cout << "Linea invalida en " << ARCHIVO_DOCENTES << " (se ignora)" << endl;
            continue;
        }
        Docente docente(cedula, formatoNombre(nombre), formatoNombre(apellido), correo);
        stringstream sn(nrcs);
        string nrcTxt;
        while (getline(sn, nrcTxt, ',')){
            int nrc;
            if (!aEntero(nrcTxt, nrc)){
                cout << "NRC invalido en docente " << cedula << endl;
                continue;
            }
            Nodo<Asignatura>* encontrada = asignaturas.buscar(Asignatura(nrc, ""));
            if (encontrada != nullptr && docente.puedeAsignar(encontrada->getDato(), false)){
                for (Nodo<Horario>* h = encontrada->getDato().getHorarios().getCabeza(); h != nullptr; h = h->getSiguiente()){
                    h->getDato().ocupar();
                }
                docente.getAsignaturas().insertarFinal(encontrada->getDato());
            }else{
                cout << "Asignacion omitida: docente " << cedula << ", NRC " << nrcTxt
                     << " (no existe, ocupado o incompatible con la carga horaria)" << endl;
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
    if (archivo.fail()){
        cout << "Error al guardar registros" << endl;
        return;
    }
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
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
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
        if (!validarCedula(cedula) || !aEntero(nrcTxt, nrc) || !aEntero(idTxt, id) || nrc < 1 || nrc > 9999 || id <= 0 || !textoATiempo(entradaTxt, entrada)){
            cout << "Linea invalida en " << ARCHIVO_REGISTROS << " (se ignora)" << endl;
            continue;
        }
        Registro registro(cedula, nrc, id);
        registro.registrarEntrada(entrada);
        Tiempo salida;
        if (salidaTxt != "-1"){
            if (!textoATiempo(salidaTxt, salida)){
                cout << "Salida invalida en " << ARCHIVO_REGISTROS << " (se ignora el registro)" << endl;
                continue;
            }
            Fecha fEntrada = entrada.getFecha();
            Fecha fSalida = salida.getFecha();
            if (fSalida < fEntrada || (fEntrada == fSalida && salida.enMinutos() < entrada.enMinutos())){
                cout << "Salida anterior a la entrada (se ignora el registro)" << endl;
                continue;
            }
            registro.registrarSalida(salida);
        }
        if (registros.buscar(registro) != nullptr){
            cout << "Registro de asistencia duplicado (se ignora)" << endl;
            continue;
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
