#include "Gestion.h"
#include "Validaciones.h"
#include <iostream>
using namespace std;

const int TOLERANCIA = 10;

bool franjaRepetida(Asignatura& asignatura, string dia, int franja){
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        if (aux->getDato().getDia() == dia && aux->getDato().getFranja() == franja){
            return true;
        }
        aux = aux->getSiguiente();
    }
    return false;
}

static void pedirHorario(Asignatura& asignatura, int id){
    Horario menu;
    string dia = leerDia();
    menu.mostrarFranjas();
    int franja = leerEnteroRango("Escoja la franja: ", 1, 7);
    while (franjaRepetida(asignatura, dia, franja)){
        cout << "Esa franja ya esta registrada el " << dia << " para esta asignatura, escoja otra" << endl;
        dia = leerDia();
        menu.mostrarFranjas();
        franja = leerEnteroRango("Escoja la franja: ", 1, 7);
    }
    asignatura.agregarHorario(Horario(id, dia, franja));
}

void ingresarAsignatura(Lista_Doble<Asignatura>& asignaturas){
    int nrc = leerNRC();
    if (asignaturas.buscar(Asignatura(nrc, "")) != nullptr){
        cout << "La asignatura ya existe" << endl;
        return;
    }
    string nombre = formatoNombre(leerSoloLetras("Nombre de la asignatura: "));
    Asignatura asignatura(nrc, nombre);
    int cantidad = leerEnteroRango("Cuantos dias a la semana tiene clases (1-3): ", 1, 3);
    for (int i = 1; i <= cantidad; i++){
        cout << "--- Horario " << i << " ---" << endl;
        pedirHorario(asignatura, nrc * 10 + i);
    }
    asignaturas.insertarFinal(asignatura);
    cout << "Asignatura registrada correctamente" << endl;
}

void agregarHorarioAsignatura(Lista_Doble<Asignatura>& asignaturas){
    int nrc = leerNRC();
    Nodo<Asignatura>* nodo = asignaturas.buscar(Asignatura(nrc, ""));
    if (nodo == nullptr){
        cout << "La asignatura no existe" << endl;
        return;
    }
    Asignatura& asignatura = nodo->getDato();
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        if (aux->getDato().estaOcupado()){
            cout << "La asignatura ya tiene docente asignado, no se pueden agregar horarios" << endl;
            return;
        }
        aux = aux->getSiguiente();
    }
    int id = nrc * 10 + 1;
    while (asignatura.getHorarios().buscar(Horario(id, "", 0)) != nullptr){
        id++;
    }
    pedirHorario(asignatura, id);
    cout << "Horario agregado correctamente" << endl;
}

void consultarAsignatura(Lista_Doble<Asignatura>& asignaturas){
    int nrc = leerNRC();
    Nodo<Asignatura>* nodo = asignaturas.buscar(Asignatura(nrc, ""));
    if (nodo == nullptr){
        cout << "La asignatura no existe" << endl;
        return;
    }
    nodo->getDato().imprimir();
}

void eliminarAsignatura(Lista_Doble<Asignatura>& asignaturas){
    int nrc = leerNRC();
    Nodo<Asignatura>* nodo = asignaturas.buscar(Asignatura(nrc, ""));
    if (nodo == nullptr){
        cout << "La asignatura no existe" << endl;
        return;
    }
    Nodo<Horario>* aux = nodo->getDato().getHorarios().getCabeza();
    while (aux != nullptr){
        if (aux->getDato().estaOcupado()){
            cout << "La asignatura tiene docente asignado, no se puede eliminar" << endl;
            return;
        }
        aux = aux->getSiguiente();
    }
    asignaturas.eliminar(Asignatura(nrc, ""));
    cout << "Asignatura eliminada" << endl;
}

void imprimirAsignaturas(Lista_Doble<Asignatura>& asignaturas){
    if (asignaturas.estaVacia()){
        cout << "No hay asignaturas registradas" << endl;
        return;
    }
    asignaturas.imprimir();
}

bool puedeAsignar(Docente& docente, Asignatura& asignatura){
    if (docente.getAsignaturas().buscar(asignatura) != nullptr){
        cout << "Esa asignatura ya esta asignada a este docente" << endl;
        return false;
    }
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        Horario& h = aux->getDato();
        if (h.estaOcupado()){
            cout << "La asignatura ya tiene otro docente asignado" << endl;
            return false;
        }
        if (docente.franjaOcupada(h.getDia(), h.getFranja())){
            cout << "Choque de horario: el docente ya tiene la franja " << h.getFranja() << " el " << h.getDia() << endl;
            return false;
        }
        int nuevas = 0;
        Nodo<Horario>* otro = asignatura.getHorarios().getCabeza();
        while (otro != nullptr){
            if (otro->getDato().getDia() == h.getDia()){
                nuevas++;
            }
            otro = otro->getSiguiente();
        }
        if (docente.contarFranjasDia(h.getDia()) + nuevas > 3){
            cout << "El docente superaria 3 franjas el " << h.getDia() << endl;
            return false;
        }
        aux = aux->getSiguiente();
    }
    return true;
}

static void ocuparHorarios(Asignatura& asignatura){
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        aux->getDato().ocupar();
        aux = aux->getSiguiente();
    }
}

bool existeCorreo(Lista_Doble<Docente>& docentes, string correo){
    Nodo<Docente>* aux = docentes.getCabeza();
    while (aux != nullptr){
        if (aux->getDato().getCorreo() == correo){
            return true;
        }
        aux = aux->getSiguiente();
    }
    return false;
}

string generarCorreo(string primerNombre, string segundoNombre, string primerApellido, Lista_Doble<Docente>& docentes){
    string base = "";
    base += primerNombre[0];
    if (segundoNombre != ""){
        base += segundoNombre[0];
    }
    for (size_t i = 0; i < primerApellido.size(); i++){
        if (primerApellido[i] != ' '){
            base += primerApellido[i];
        }
    }
    for (size_t i = 0; i < base.size(); i++){
        if (base[i] >= 'A' && base[i] <= 'Z'){
            base[i] = base[i] + 32;
        }
    }
    string correo = base + "@espe.edu.ec";
    int numero = 1;
    while (existeCorreo(docentes, correo)){
        correo = base + to_string(numero) + "@espe.edu.ec";
        numero++;
    }
    return correo;
}

void ingresarDocente(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas){
    if (asignaturas.estaVacia()){
        cout << "Primero registre asignaturas" << endl;
        return;
    }
    string cedula = leerCedula();
    if (docentes.buscar(Docente(cedula, "", "", "")) != nullptr){
        cout << "Ya existe un docente con esa cedula" << endl;
        return;
    }
    string primerNombre = leerSoloLetras("Primer nombre: ");
    string segundoNombre = leerSoloLetrasOpcional("Segundo nombre: ");
    string primerApellido = leerSoloLetras("Primer apellido: ");
    string segundoApellido = leerSoloLetras("Segundo apellido: ");
    string nombre = primerNombre;
    if (segundoNombre != ""){
        nombre = nombre + " " + segundoNombre;
    }
    nombre = formatoNombre(nombre);
    string apellido = formatoNombre(primerApellido + " " + segundoApellido);
    string correo = generarCorreo(primerNombre, segundoNombre, primerApellido, docentes);
    Docente docente(cedula, nombre, apellido, correo);
    cout << "Correo asignado: " << correo << endl;

    int cantidad = leerEnteroRango("Cuantas asignaturas dicta (1-5): ", 1, 5);
    for (int i = 1; i <= cantidad; i++){
        int nrc = leerNRC();
        Nodo<Asignatura>* encontrada = asignaturas.buscar(Asignatura(nrc, ""));
        if (encontrada == nullptr){
            cout << "La asignatura no existe" << endl;
            int opcion = leerEnteroRango("1. Intentar otro NRC  2. Omitir: ", 1, 2);
            if (opcion == 1){
                i--;
            }
        }else if (!puedeAsignar(docente, encontrada->getDato())){
            int opcion = leerEnteroRango("1. Intentar otro NRC  2. Omitir: ", 1, 2);
            if (opcion == 1){
                i--;
            }
        }else{
            ocuparHorarios(encontrada->getDato());
            docente.getAsignaturas().insertarFinal(encontrada->getDato());
        }
    }
    docentes.insertarFinal(docente);
    cout << "Docente ingresado correctamente" << endl;
}

void consultarDocente(Lista_Doble<Docente>& docentes){
    string cedula = leerCedula();
    Nodo<Docente>* nodo = docentes.buscar(Docente(cedula, "", "", ""));
    if (nodo == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    nodo->getDato().imprimir();
}

void eliminarDocente(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas){
    string cedula = leerCedula();
    Nodo<Docente>* nodo = docentes.buscar(Docente(cedula, "", "", ""));
    if (nodo == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    Nodo<Asignatura>* aux = nodo->getDato().getAsignaturas().getCabeza();
    while (aux != nullptr){
        Nodo<Asignatura>* original = asignaturas.buscar(aux->getDato());
        if (original != nullptr){
            Nodo<Horario>* h = original->getDato().getHorarios().getCabeza();
            while (h != nullptr){
                Horario libre(h->getDato().getId_Horario(), h->getDato().getDia(), h->getDato().getFranja());
                h->setDato(libre);
                h = h->getSiguiente();
            }
        }
        aux = aux->getSiguiente();
    }
    docentes.eliminar(Docente(cedula, "", "", ""));
    cout << "Docente eliminado" << endl;
}

void imprimirDocentes(Lista_Doble<Docente>& docentes){
    if (docentes.estaVacia()){
        cout << "No hay docentes registrados" << endl;
        return;
    }
    docentes.imprimir();
}

void asignarAsignatura(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas){
    string cedula = leerCedula();
    Nodo<Docente>* nodoDocente = docentes.buscar(Docente(cedula, "", "", ""));
    if (nodoDocente == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    int nrc = leerNRC();
    Nodo<Asignatura>* encontrada = asignaturas.buscar(Asignatura(nrc, ""));
    if (encontrada == nullptr){
        cout << "La asignatura no existe" << endl;
        return;
    }
    if (!puedeAsignar(nodoDocente->getDato(), encontrada->getDato())){
        return;
    }
    ocuparHorarios(encontrada->getDato());
    nodoDocente->getDato().getAsignaturas().insertarFinal(encontrada->getDato());
    cout << "Asignatura asignada correctamente" << endl;
}

static int enMinutos(Tiempo t){
    return t.getHora() * 60 + t.getMinuto();
}

void registrarEntrada(Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros){
    string cedula = leerCedula();
    Nodo<Docente>* nodoDocente = docentes.buscar(Docente(cedula, "", "", ""));
    if (nodoDocente == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    Docente& docente = nodoDocente->getDato();
    docente.imprimirDatosPersonales();
    cout << "   Correo  : " << docente.getCorreo() << endl;

    Nodo<Registro>* auxRegistro = registros.getCabeza();
    while (auxRegistro != nullptr){
        Registro& r = auxRegistro->getDato();
        if (r.getCedula() == cedula && r.getHora_Entrada().getHora() != -1 && r.getHora_Salida().getHora() == -1){
            cout << "Primero registre la salida del NRC " << r.getNrc() << endl;
            return;
        }
        auxRegistro = auxRegistro->getSiguiente();
    }

    Registro nuevo;
    nuevo.setCedula(cedula);
    int nrc = nuevo.seleccionarAsignatura(docente);
    if (nrc == -1) return;
    Nodo<Asignatura>* nodoAsignatura = docente.getAsignaturas().buscar(Asignatura(nrc, ""));
    int id = nuevo.seleccionarHorario(nodoAsignatura->getDato());
    if (id == -1) return;
    Horario& horario = nodoAsignatura->getDato().getHorarios().buscar(Horario(id, "", 0))->getDato();

    if (!nuevo.validarFecha(horario)) return;

    Tiempo ahora;
    ahora = ahora.horaActual();
    int inicio = enMinutos(horario.getHora_Inicio());
    if (enMinutos(ahora) < inicio - TOLERANCIA || enMinutos(ahora) > inicio + TOLERANCIA){
        cout << "Solo puede registrar la entrada entre 10 minutos antes y 10 minutos despues del inicio de la clase" << endl;
        return;
    }

    Registro registro(cedula, nrc, id);
    registro.registrarEntrada(ahora);
    if (registros.buscar(registro) != nullptr){
        cout << "Ya registro la entrada de esta clase hoy" << endl;
        return;
    }
    registros.insertarFinal(registro);
    cout << "Entrada registrada: ";
    ahora.imprimir();
    cout << " NRC: " << nrc << endl;
}

void registrarSalida(Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros){
    string cedula = leerCedula();
    Nodo<Docente>* nodoDocente = docentes.buscar(Docente(cedula, "", "", ""));
    if (nodoDocente == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    Docente& docente = nodoDocente->getDato();

    Registro* abierto = nullptr;
    Nodo<Registro>* auxRegistro = registros.getCabeza();
    while (auxRegistro != nullptr){
        Registro& r = auxRegistro->getDato();
        if (r.getCedula() == cedula && r.getHora_Entrada().getHora() != -1 && r.getHora_Salida().getHora() == -1){
            abierto = &r;
            break;
        }
        auxRegistro = auxRegistro->getSiguiente();
    }
    if (abierto == nullptr){
        cout << "No tiene una entrada pendiente de salida" << endl;
        return;
    }

    int fin = -1;
    Nodo<Asignatura>* nodoAsignatura = docente.getAsignaturas().buscar(Asignatura(abierto->getNrc(), ""));
    if (nodoAsignatura != nullptr){
        Nodo<Horario>* nodoHorario = nodoAsignatura->getDato().getHorarios().buscar(Horario(abierto->getId_Horario(), "", 0));
        if (nodoHorario != nullptr){
            fin = enMinutos(nodoHorario->getDato().getHora_Fin());
        }
    }

    Tiempo ahora;
    ahora = ahora.horaActual();
    if (fin != -1 && enMinutos(ahora) < fin - TOLERANCIA){
        cout << "Aun no puede registrar la salida, faltan mas de 10 minutos para el fin de la clase" << endl;
        return;
    }
    abierto->registrarSalida(ahora);
    if (fin != -1 && enMinutos(ahora) > fin + TOLERANCIA){
        cout << "Salida registrada FUERA DE PLAZO: ";
    }else{
        cout << "Salida registrada: ";
    }
    ahora.imprimir();
    cout << " NRC: " << abierto->getNrc() << endl;
}

void imprimirRegistros(Lista_Doble<Registro>& registros){
    if (registros.estaVacia()){
        cout << "No hay registros" << endl;
        return;
    }
    registros.imprimir();
}
