#include "Gestion.h"
#include "Validaciones.h"
#include "Archivos.h"
#include "RadixSort.h"
#include "ArbolRadix.h"
#include "Calendario.h"
#include "TablaHash.h"
#include <iomanip>
#include <iostream>
using namespace std;

const int TAMANIO_HASH = 13;


// Los NRC se conservan como int en Asignatura, pero el indice
// utiliza su representacion de cuatro digitos.
static string claveNrc(int nrc){
    string clave = to_string(nrc);
    while (clave.size() < 4){
        clave = "0" + clave;
    }
    return clave;
}

static Nodo<Asignatura>* buscarAsignaturaRadix(Lista_Doble<Asignatura>& lista, int nrc){
    ArbolRadix<Asignatura> arbol;
    Nodo<Asignatura>* aux = lista.getCabeza();
    while (aux != nullptr){
        arbol.insertar(claveNrc(aux->getDato().getNrc()), aux);
        aux = aux->getSiguiente();
    }
    return arbol.buscar(claveNrc(nrc));
}

static Nodo<Docente>* buscarDocenteRadix(Lista_Doble<Docente>& lista, string cedula){
    ArbolRadix<Docente> arbol;
    Nodo<Docente>* aux = lista.getCabeza();
    while (aux != nullptr){
        arbol.insertar(aux->getDato().getCedula(), aux);
        aux = aux->getSiguiente();
    }
    return arbol.buscar(cedula);
}


// ================= ARBOL RADIX GRAFICO (graphics.h / WinBGIm) =================
// Si el compilador no tiene graphics.h, el resto del proyecto compila igual
// y la opcion solo muestra un aviso.
#if defined(__has_include)
#if __has_include(<graphics.h>)
#define HAY_GRAPHICS
#endif
#endif

#ifdef HAY_GRAPHICS
#include <graphics.h>

const int ANCHO_HOJA = 120;   // espacio horizontal por cada hoja
const int ALTO_NIVEL = 100;   // distancia vertical entre niveles
const int MARGEN = 40;

// Cantidad de hojas del subarbol: define el ancho que ocupa.
template <typename T>
static int contarHojasRadix(NodoRadix<T>* nodo){
    if (nodo->hijo == nullptr) return 1;
    int total = 0;
    for (NodoRadix<T>* h = nodo->hijo; h != nullptr; h = h->hermano)
        total += contarHojasRadix(h);
    return total;
}

// Altura del subarbol en niveles.
template <typename T>
static int profundidadRadix(NodoRadix<T>* nodo){
    int mayor = 0;
    for (NodoRadix<T>* h = nodo->hijo; h != nullptr; h = h->hermano){
        int p = profundidadRadix(h);
        if (p > mayor) mayor = p;
    }
    return mayor + 1;
}

// Hijo con el menor prefijo mayor que el anterior: dibuja los hijos
// ordenados sin copiarlos a otra estructura.
template <typename T>
static NodoRadix<T>* siguienteHijoRadix(NodoRadix<T>* padre, NodoRadix<T>* anterior){
    NodoRadix<T>* mejor = nullptr;
    for (NodoRadix<T>* h = padre->hijo; h != nullptr; h = h->hermano){
        if (anterior != nullptr && !(anterior->prefijo < h->prefijo)) continue;
        if (mejor == nullptr || h->prefijo < mejor->prefijo) mejor = h;
    }
    return mejor;
}

static void textoCentrado(int x, int y, string texto){
    outtextxy(x, y, const_cast<char*>(texto.c_str()));
}

// Recorrido recursivo: cada nodo queda centrado sobre las hojas de su subarbol.
template <typename T>
static void dibujarNodoRadix(NodoRadix<T>* nodo, bool esRaiz, string clave, int nivel, int inicio,
                             string (T::*etiqueta)(), string (T::*extra)()){
    int x = MARGEN + inicio * ANCHO_HOJA + contarHojasRadix(nodo) * ANCHO_HOJA / 2;
    int y = MARGEN + 30 + nivel * ALTO_NIVEL;
    string texto = esRaiz ? "raiz" : nodo->prefijo;
    int radio = 10 + 4 * (int)texto.size();
    if (radio < 22) radio = 22;

    // Primero las aristas y los hijos, luego el circulo encima.
    int posicion = inicio;
    NodoRadix<T>* hijo = siguienteHijoRadix(nodo, (NodoRadix<T>*)nullptr);
    while (hijo != nullptr){
        int hojas = contarHojasRadix(hijo);
        int hx = MARGEN + posicion * ANCHO_HOJA + hojas * ANCHO_HOJA / 2;
        setcolor(LIGHTGRAY);
        line(x, y, hx, y + ALTO_NIVEL);
        dibujarNodoRadix(hijo, false, clave + hijo->prefijo, nivel + 1, posicion, etiqueta, extra);
        posicion += hojas;
        hijo = siguienteHijoRadix(nodo, hijo);
    }

    // Paleta: raiz amarilla, prefijo compartido hueco (celeste) y nodo con dato verde.
    int borde, relleno, letra;
    if (esRaiz){
        borde = YELLOW; relleno = YELLOW; letra = BLACK;
    }else if (nodo->dato != nullptr){
        borde = LIGHTGREEN; relleno = LIGHTGREEN; letra = BLACK;
    }else{
        borde = LIGHTCYAN; relleno = BLACK; letra = LIGHTCYAN;
    }
    setcolor(borde);
    setfillstyle(SOLID_FILL, relleno);
    fillellipse(x, y, radio, radio);
    setcolor(letra);
    textoCentrado(x, y, texto);

    if (nodo->dato != nullptr){
        T& elemento = nodo->dato->getDato();
        string nombre = (elemento.*etiqueta)();
        if (extra != nullptr) nombre += " " + (elemento.*extra)();
        // La fuente de graphics.h mide 8 px por letra: se recorta para no encimar.
        if (nombre.size() > 14) nombre = nombre.substr(0, 13) + ".";
        setcolor(WHITE);
        textoCentrado(x, y + radio + 12, clave);
        setcolor(LIGHTGRAY);
        textoCentrado(x, y + radio + 26, nombre);
    }
}

template <typename T>
static void mostrarArbolGrafico(ArbolRadix<T>& arbol, string titulo,
                                string (T::*etiqueta)(), string (T::*extra)()){
    NodoRadix<T>* raiz = arbol.getRaiz();
    int ancho = 2 * MARGEN + contarHojasRadix(raiz) * ANCHO_HOJA;
    int alto = 2 * MARGEN + 80 + profundidadRadix(raiz) * ALTO_NIVEL;
    if (ancho < 560) ancho = 560;
    initwindow(ancho, alto, const_cast<char*>(titulo.c_str()));
    setbkcolor(BLACK);
    cleardevice();
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    setcolor(WHITE);
    textoCentrado(ancho / 2, 15, titulo);
    dibujarNodoRadix(raiz, true, "", 0, 0, etiqueta, extra);

    // Leyenda
    int ly = alto - 40;
    setcolor(YELLOW);     setfillstyle(SOLID_FILL, YELLOW);     fillellipse(MARGEN, ly, 7, 7);
    setcolor(LIGHTCYAN);  setfillstyle(SOLID_FILL, BLACK);      fillellipse(MARGEN + 110, ly, 7, 7);
    setcolor(LIGHTGREEN); setfillstyle(SOLID_FILL, LIGHTGREEN); fillellipse(MARGEN + 300, ly, 7, 7);
    settextjustify(LEFT_TEXT, CENTER_TEXT);
    setcolor(WHITE);
    outtextxy(MARGEN + 14, ly, const_cast<char*>("Raiz"));
    outtextxy(MARGEN + 124, ly, const_cast<char*>("Prefijo compartido"));
    outtextxy(MARGEN + 314, ly, const_cast<char*>("Nodo con dato"));
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    setcolor(DARKGRAY);
    textoCentrado(ancho / 2, alto - 12, "Presione una tecla en esta ventana para cerrar");
    getch();
    closegraph();
}
#endif

void dibujarArbolAsignaturas(Lista_Doble<Asignatura>& asignaturas){
    if (asignaturas.estaVacia()){
        cout << "No hay asignaturas registradas" << endl;
        return;
    }
#ifdef HAY_GRAPHICS
    ArbolRadix<Asignatura> arbol;
    Nodo<Asignatura>* aux = asignaturas.getCabeza();
    while (aux != nullptr){
        arbol.insertar(claveNrc(aux->getDato().getNrc()), aux);
        aux = aux->getSiguiente();
    }
    cout << "Abriendo ventana del arbol (presione una tecla en ella para cerrar)..." << endl;
    mostrarArbolGrafico<Asignatura>(arbol, "Arbol Radix de asignaturas (NRC)",
                        &Asignatura::getNombre, (string (Asignatura::*)())nullptr);
#else
    cout << "Este compilador no tiene graphics.h instalado." << endl;
#endif
}

void dibujarArbolDocentes(Lista_Doble<Docente>& docentes){
    if (docentes.estaVacia()){
        cout << "No hay docentes registrados" << endl;
        return;
    }
#ifdef HAY_GRAPHICS
    ArbolRadix<Docente> arbol;
    Nodo<Docente>* aux = docentes.getCabeza();
    while (aux != nullptr){
        arbol.insertar(aux->getDato().getCedula(), aux);
        aux = aux->getSiguiente();
    }
    cout << "Abriendo ventana del arbol (presione una tecla en ella para cerrar)..." << endl;
    mostrarArbolGrafico<Docente>(arbol, "Arbol Radix de docentes (cedula)",
                        &Docente::getNombre, &Docente::getApellido);
#else
    cout << "Este compilador no tiene graphics.h instalado." << endl;
#endif
}

// Lee DD/MM/AAAA mediante punteros, sin arreglos ni corchetes.
static bool leerFechaHorario(Fecha& fecha){
    while (true){
        string texto = leerTexto("Fecha de clase (DD/MM/AAAA, 0 para cancelar): ");
        if (texto == "0") return false;
        if (texto.size() != 10){
            cout << "Use el formato DD/MM/AAAA." << endl;
            continue;
        }
        const char* p = texto.c_str();
        int dia = 0, mes = 0, anio = 0;
        bool formato = true;
        for (int i = 0; i < 10; i++, p++){
            if (i == 2 || i == 5){
                if (*p != '/') formato = false;
            }else if (*p < '0' || *p > '9'){
                formato = false;
            }else if (i < 2){
                dia = dia * 10 + (*p - '0');
            }else if (i < 5){
                mes = mes * 10 + (*p - '0');
            }else{
                anio = anio * 10 + (*p - '0');
            }
        }
        Fecha temporal(dia, mes, anio);
        if (!formato || !temporal.esValida()){
            cout << "Fecha invalida. Use DD/MM/AAAA." << endl;
        }else if (!temporal.estaEnPeriodo()){
            cout << "Fuera del periodo 21/09/2026 - 29/01/2027." << endl;
        }else if (temporal < temporal.fechaActual()){
            cout << "Esa fecha ya paso. Ingrese una fecha desde hoy." << endl;
        }else{
            fecha = temporal;
            return true;
        }
    }
}

bool franjaRepetida(Asignatura& asignatura, Fecha fecha, int franja){
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        Horario& horario = aux->getDato();
        if (horario.getFranja() == franja && horario.coincideFecha(fecha))
            return true;
        aux = aux->getSiguiente();
    }
    return false;
}

static int contarFranjasAsignatura(Asignatura& asignatura, Fecha fecha){
    int total = 0;
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        if (aux->getDato().coincideFecha(fecha)) total++;
        aux = aux->getSiguiente();
    }
    return total;
}

// La fecha se solicita antes de mostrar las siete franjas.
static bool pedirHorarioFecha(Asignatura& asignatura, int id){
    Calendario calendario;
    while (true){
        Fecha fecha;
        if (!leerFechaHorario(fecha)) return false;
        if (!calendario.esLaboral(fecha)){
            cout << "No hay clases: " << calendario.motivoNoLaboral(fecha) << endl;
            continue;
        }
        if (contarFranjasAsignatura(asignatura, fecha) >= 3){
            cout << "Esta asignatura ya tiene tres franjas en esa fecha." << endl;
            continue;
        }
        cout << "Franjas para " << fecha.obtenerDiaSemana() << " ";
        fecha.imprimir();
        cout << endl;
        for (int i = 1; i <= 7; i++){
            int inicio = 7 + (i - 1) * 2;
            cout << i << ". " << setfill('0') << setw(2) << inicio
                 << ":00 - " << setw(2) << inicio + 2 << ":00" << setfill(' ');
            if (franjaRepetida(asignatura, fecha, i))
                cout << " (OCUPADA)";
            else
                cout << " (DISPONIBLE)";
            cout << endl;
        }
        int franja = leerEnteroRango("Seleccione franja (0 para otra fecha): ", 0, 7);
        while (franja != 0 && franjaRepetida(asignatura, fecha, franja)){
            cout << "Esa franja ya esta ocupada." << endl;
            franja = leerEnteroRango("Seleccione otra franja (0 para otra fecha): ", 0, 7);
        }
        if (franja == 0) continue;
        asignatura.agregarHorario(Horario(id, fecha, franja));
        return true;
    }
}

static bool horarioChoca(Asignatura& asignatura, Horario nuevo){
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        if (aux->getDato().seCruza(nuevo))
            return true;
        aux = aux->getSiguiente();
    }
    return false;
}

static bool pedirHorarioSemanal(Asignatura& asignatura, int id){
    string dia = leerDia();
    Horario primero(id, dia, 1);
    // Revisar todos los dias de esa semana del periodo, no solo el primero.
    Fecha fecha = primero.getFecha();
    while (fecha.estaEnPeriodo()){
        if (contarFranjasAsignatura(asignatura, fecha) >= 3){
            cout << "Esta asignatura ya tiene tres franjas el " << dia << " ";
            fecha.imprimir();
            cout << ", no se puede agregar un horario semanal." << endl;
            return false;
        }
        fecha = fecha.sumarDias(7);
    }
    cout << "Franjas para todos los " << dia << endl;
    for (int i = 1; i <= 7; i++){
        int inicio = 7 + (i - 1) * 2;
        cout << i << ". " << setfill('0') << setw(2) << inicio
             << ":00 - " << setw(2) << inicio + 2 << ":00" << setfill(' ');
        if (horarioChoca(asignatura, Horario(id, dia, i)))
            cout << " (OCUPADA)";
        else
            cout << " (DISPONIBLE)";
        cout << endl;
    }
    int franja = leerEnteroRango("Seleccione franja (0 para cancelar): ", 0, 7);
    while (franja != 0 && horarioChoca(asignatura, Horario(id, dia, franja))){
        cout << "Esa franja ya esta ocupada." << endl;
        franja = leerEnteroRango("Seleccione otra franja (0 para cancelar): ", 0, 7);
    }
    if (franja == 0) return false;
    asignatura.agregarHorario(Horario(id, dia, franja));
    return true;
}

static bool pedirHorario(Asignatura& asignatura, int id){
    cout << "\nTIPO DE HORARIO" << endl;
    cout << "1. Todas las semanas (elegir dia)" << endl;
    cout << "2. Una fecha especifica" << endl;
    cout << "0. Cancelar" << endl;
    int tipo = leerEnteroRango("Opcion: ", 0, 2);
    if (tipo == 0) return false;
    if (tipo == 1) return pedirHorarioSemanal(asignatura, id);
    return pedirHorarioFecha(asignatura, id);
}

void ingresarAsignatura(Lista_Doble<Asignatura>& asignaturas){
    string nombre = leerSoloLetras("Nombre de la asignatura (0 para cancelar): ");
    if (nombre == "0") return;
    nombre = formatoNombre(nombre);
    Asignatura asignatura(0, nombre);
    asignatura.seleccionarDepartamento();
    // No consumir un NRC cuando se cancela antes de registrar la asignatura.
    if (!pedirHorario(asignatura, 1)){
        cout << "Registro cancelado." << endl;
        return;
    }
    int id = 2;
    while (leerEnteroRango("Agregar otro horario? 1. Si  0. No: ", 0, 1) == 1){
        if (!pedirHorario(asignatura, id)) break;
        id++;
    }
    int nrc;
    if (!reservarNrc(asignaturas, nrc)) return;
    asignatura.setNrc(nrc);
    // ID = NRC * 1000 + numero de horario: no se repite entre asignaturas.
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        aux->getDato().setId_Horario(nrc * 1000 + aux->getDato().getId_Horario());
        aux = aux->getSiguiente();
    }
    cout << "NRC generado: " << claveNrc(nrc) << endl;
    asignaturas.insertarFinal(asignatura);
    cout << "Asignatura registrada correctamente" << endl;
}

void agregarHorarioAsignatura(Lista_Doble<Asignatura>& asignaturas){
    int nrc = leerNRC();
    if (nrc == 0) return;
    Nodo<Asignatura>* nodo = buscarAsignaturaRadix(asignaturas, nrc);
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
    int id = nrc * 1000 + 1;
    while (asignatura.getHorarios().buscar(Horario(id, "", 0)) != nullptr){
        id++;
    }
    if (pedirHorario(asignatura, id))
        cout << "Horario agregado correctamente" << endl;
    else
        cout << "Operacion cancelada." << endl;
}

void consultarAsignatura(Lista_Doble<Asignatura>& asignaturas){
    int nrc = leerNRC();
    if (nrc == 0) return;
    Nodo<Asignatura>* nodo = buscarAsignaturaRadix(asignaturas, nrc);
    if (nodo == nullptr){
        cout << "La asignatura no existe" << endl;
        return;
    }
    nodo->getDato().imprimir();
}

void eliminarAsignatura(Lista_Doble<Asignatura>& asignaturas){
    int nrc = leerNRC();
    if (nrc == 0) return;
    Nodo<Asignatura>* nodo = buscarAsignaturaRadix(asignaturas, nrc);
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
    if (!conservarUltimoNrc(asignaturas))
        return;
    asignaturas.eliminar(Asignatura(nrc, ""));
    cout << "Asignatura eliminada" << endl;
}

void imprimirAsignaturas(Lista_Doble<Asignatura>& asignaturas){
    if (asignaturas.estaVacia()){
        cout << "No hay asignaturas registradas" << endl;
        return;
    }
    RadixSort<Asignatura> radix;
    radix.ordenar(asignaturas, &Asignatura::getNrc);
    asignaturas.imprimir();
}

static bool comprobarAsignacion(Docente& docente, Asignatura& asignatura, bool mostrarError){
    return docente.puedeAsignar(asignatura, mostrarError);
}

bool puedeAsignar(Docente& docente, Asignatura& asignatura){
    return comprobarAsignacion(docente, asignatura, true);
}

static bool mostrarNrcDisponibles(Lista_Doble<Asignatura>& asignaturas, Docente& docente){
    RadixSort<Asignatura> radix;
    if (!radix.ordenar(asignaturas, &Asignatura::getNrc)) {
        cout << "Error: existe un NRC negativo" << endl;
        return false;
    }

    bool hayDisponibles = false;
    cout << "\nNRC DISPONIBLES (ordenados por Radix Sort)" << endl;
    Nodo<Asignatura>* aux = asignaturas.getCabeza();
    while (aux != nullptr){
        Asignatura& asignatura = aux->getDato();
        if (!asignatura.getHorarios().estaVacia() &&
            comprobarAsignacion(docente, asignatura, false)){
            cout << setfill('0') << setw(4) << asignatura.getNrc()
                 << setfill(' ') << " - " << asignatura.getNombre()
                 << " | " << asignatura.getDepartamento() << endl;
            asignatura.getHorarios().imprimir();
            hayDisponibles = true;
        }
        aux = aux->getSiguiente();
    }
    if (!hayDisponibles){
        cout << "No hay NRC compatibles con el horario del docente" << endl;
    }
    return hayDisponibles;
}

static void ocuparHorarios(Asignatura& asignatura){
    Nodo<Horario>* aux = asignatura.getHorarios().getCabeza();
    while (aux != nullptr){
        aux->getDato().ocupar();
        aux = aux->getSiguiente();
    }
}

static void cargarCorreos(TablaHash& tabla, Lista_Doble<Docente>& docentes){
    Nodo<Docente>* aux = docentes.getCabeza();
    while (aux != nullptr){
        tabla.insertar(aux->getDato().getCorreo());
        aux = aux->getSiguiente();
    }
}

void mostrarTablaCorreos(Lista_Doble<Docente>& docentes){
    if (docentes.estaVacia()){
        cout << "No hay docentes registrados" << endl;
        return;
    }
    TablaHash correos(TAMANIO_HASH);
    cargarCorreos(correos, docentes);
    cout << "\nTABLA HASH DE CORREOS (" << TAMANIO_HASH << " cubetas, encadenamiento)" << endl;
    correos.imprimir();
}

string generarCorreo(string primerNombre, string segundoNombre, string primerApellido, Lista_Doble<Docente>& docentes){
    string base = sinTildes(primerNombre).substr(0, 1);
    if (!segundoNombre.empty()){
        base += sinTildes(segundoNombre).substr(0, 1);
    }
    base += sinTildes(primerApellido);
    TablaHash correos(TAMANIO_HASH);
    cargarCorreos(correos, docentes);
    string correo = base + "@espe.edu.ec";
    int numero = 1;
    while (correos.contiene(correo)){
        correo = base + to_string(numero) + "@espe.edu.ec";
        numero++;
    }
    return correo;
}

void ingresarDocente(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas){
    string cedula = leerCedula();
    if (cedula == "0") return;
    if (buscarDocenteRadix(docentes, cedula) != nullptr){
        cout << "Ya existe un docente con esa cedula" << endl;
        return;
    }
    string primerNombre = leerNombreIndividual("Primer nombre (0 para cancelar): ");
    if (primerNombre == "0") return;
    string segundoNombre = leerSoloLetrasOpcional("Segundo nombre (ENTER para omitir, 0 para cancelar): ");
    if (segundoNombre == "0") return;
    string primerApellido = leerNombreIndividual("Primer apellido (0 para cancelar): ");
    if (primerApellido == "0") return;
    string segundoApellido = leerSoloLetrasOpcional("Segundo apellido (ENTER para omitir, 0 para cancelar): ");
    if (segundoApellido == "0") return;
    string nombre = primerNombre;
    if (segundoNombre != ""){
        nombre = nombre + " " + segundoNombre;
    }
    nombre = formatoNombre(nombre);
    string apellido = primerApellido;
    if (!segundoApellido.empty()){
        apellido += " " + segundoApellido;
    }
    apellido = formatoNombre(apellido);
    string correo = generarCorreo(primerNombre, segundoNombre, primerApellido, docentes);
    Docente docente(cedula, nombre, apellido, correo);
    cout << "Correo asignado: " << correo << endl;

    int cantidad = leerEnteroRango("Cuantas asignaturas desea asignar (0 para ninguna): ", 0, 9999);
    for (int i = 1; i <= cantidad; i++){
        if (!mostrarNrcDisponibles(asignaturas, docente)){
            break;
        }
        cout << "(0 para terminar de asignar; el docente se guarda igual)" << endl;
        int nrc = leerNRC();
        if (nrc == 0) break;
        Nodo<Asignatura>* encontrada = buscarAsignaturaRadix(asignaturas, nrc);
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
    if (cedula == "0") return;
    Nodo<Docente>* nodo = buscarDocenteRadix(docentes, cedula);
    if (nodo == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    nodo->getDato().imprimir();
}

void eliminarDocente(Lista_Doble<Docente>& docentes, Lista_Doble<Asignatura>& asignaturas){
    string cedula = leerCedula();
    if (cedula == "0") return;
    Nodo<Docente>* nodo = buscarDocenteRadix(docentes, cedula);
    if (nodo == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    Nodo<Asignatura>* aux = nodo->getDato().getAsignaturas().getCabeza();
    while (aux != nullptr){
        Nodo<Asignatura>* original = buscarAsignaturaRadix(asignaturas, aux->getDato().getNrc());
        if (original != nullptr){
            Nodo<Horario>* h = original->getDato().getHorarios().getCabeza();
            while (h != nullptr){
                Horario& ocupado = h->getDato();
                // Al liberar una asignatura, conservar su fecha exacta.
                if (ocupado.esSemanal()){
                    Horario libre(ocupado.getId_Horario(), ocupado.getDia(), ocupado.getFranja());
                    h->setDato(libre);
                }else{
                    Horario libre(ocupado.getId_Horario(), ocupado.getFecha(), ocupado.getFranja());
                    h->setDato(libre);
                }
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
    if (cedula == "0") return;
    Nodo<Docente>* nodoDocente = buscarDocenteRadix(docentes, cedula);
    if (nodoDocente == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    if (!mostrarNrcDisponibles(asignaturas, nodoDocente->getDato())){
        return;
    }
    int nrc = leerNRC();
    if (nrc == 0) return;
    Nodo<Asignatura>* encontrada = buscarAsignaturaRadix(asignaturas, nrc);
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

void registrarEntrada(Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros){
    string cedula = leerCedula();
    if (cedula == "0") return;
    Nodo<Docente>* nodoDocente = buscarDocenteRadix(docentes, cedula);
    if (nodoDocente == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    Docente& docente = nodoDocente->getDato();
    docente.imprimirDatosPersonales();
    cout << "   Correo  : " << docente.getCorreo() << endl;

    Tiempo ahora;
    ahora = ahora.horaActual();
    Fecha hoy = ahora.getFecha();
    if (!hoy.estaEnPeriodo() || hoy.esFinDeSemana()){
        cout << "No se puede registrar asistencia en esta fecha." << endl;
        return;
    }
    // Lista temporal de candidatos, sin copiar objetos ni usar arreglos.
    struct Candidato {
        Asignatura* asignatura;
        Horario* horario;
    };
    Lista_Doble<Candidato> disponibles;
    RadixSort<Asignatura> radix;
    radix.ordenar(docente.getAsignaturas(), &Asignatura::getNrc);
    Nodo<Asignatura>* a = docente.getAsignaturas().getCabeza();
    int cantidad = 0;
    while (a != nullptr){
        Asignatura& asignatura = a->getDato();
        Calendario calendario;
        Nodo<Horario>* h = asignatura.getHorarios().getCabeza();
        while (h != nullptr){
            Horario& horario = h->getDato();
            if (horario.permiteEntrada(ahora, calendario)){
                Registro prueba(cedula, asignatura.getNrc(), horario.getId_Horario());
                if (prueba.registrarEntrada(ahora, horario, calendario) && registros.buscar(prueba) == nullptr){
                    Candidato candidato;
                    candidato.asignatura = &asignatura;
                    candidato.horario = &horario;
                    disponibles.insertarFinal(candidato);
                    cantidad++;
                    cout << cantidad << ". NRC " << asignatura.getNrcTexto()
                         << " - " << asignatura.getNombre() << endl;
                    horario.imprimir();
                }
            }
            h = h->getSiguiente();
        }
        a = a->getSiguiente();
    }
    if (cantidad == 0){
        cout << "No tiene clases disponibles para registrar entrada ahora."
             << " Verifique fecha, feriados, horario o si ya registro asistencia." << endl;
        return;
    }
    int opcion = leerEnteroRango("Seleccione la clase (0 para cancelar): ", 0, cantidad);
    if (opcion == 0) return;
    Nodo<Candidato>* elegido = disponibles.getCabeza();
    for (int i = 1; i < opcion; i++) elegido = elegido->getSiguiente();
    Asignatura& asignatura = *elegido->getDato().asignatura;
    Horario& horario = *elegido->getDato().horario;
    Calendario calendario;
    ahora = ahora.horaActual();
    Registro registro(cedula, asignatura.getNrc(), horario.getId_Horario());
    if (!registro.registrarEntrada(ahora, horario, calendario)){
        cout << "El plazo de entrada ha terminado o la fecha ya no es valida." << endl;
        return;
    }
    if (registros.buscar(registro) != nullptr){
        cout << "Ya registro la entrada de esta clase hoy." << endl;
        return;
    }
    registros.insertarFinal(registro);
    cout << "Entrada registrada: ";
    ahora.imprimir();
    cout << " NRC: " << asignatura.getNrcTexto() << endl;
}

void registrarSalida(Lista_Doble<Docente>& docentes, Lista_Doble<Registro>& registros){
    string cedula = leerCedula();
    if (cedula == "0") return;
    Nodo<Docente>* nodoDocente = buscarDocenteRadix(docentes, cedula);
    if (nodoDocente == nullptr){
        cout << "El docente no existe" << endl;
        return;
    }
    Docente& docente = nodoDocente->getDato();
    Tiempo ahora;
    ahora = ahora.horaActual();
    bool pendienteHoy = false;
    Nodo<Registro>* aux = registros.getCabeza();
    while (aux != nullptr){
        Registro& r = aux->getDato();
        if (r.getCedula() == cedula && r.tieneEntrada() && !r.tieneSalida() &&
            r.getHora_Entrada().getFecha() == ahora.getFecha()){
            pendienteHoy = true;
            Nodo<Asignatura>* nodoAsignatura = buscarAsignaturaRadix(docente.getAsignaturas(), r.getNrc());
            if (nodoAsignatura != nullptr){
                Asignatura& asignatura = nodoAsignatura->getDato();
                Nodo<Horario>* nodoHorario = asignatura.getHorarios().buscar(Horario(r.getId_Horario(), "", 0));
                if (nodoHorario != nullptr){
                    Calendario calendario;
                    if (r.registrarSalida(ahora, nodoHorario->getDato(), calendario)){
                        cout << "Salida registrada: ";
                        ahora.imprimir();
                        cout << " NRC: " << asignatura.getNrcTexto() << endl;
                        return;
                    }
                }
            }
        }
        aux = aux->getSiguiente();
    }
    if (pendienteHoy)
        cout << "Salida no permitida: verifique la fecha y el plazo de 10 minutos antes o despues del fin." << endl;
    else
        cout << "No tiene una entrada de hoy pendiente de salida." << endl;
}

void imprimirRegistros(Lista_Doble<Registro>& registros){
    if (registros.estaVacia()){
        cout << "No hay registros" << endl;
        return;
    }
    registros.imprimir();
}
