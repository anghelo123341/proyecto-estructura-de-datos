// ================================================================
//   SISTEMA DE TRIAGE Y GESTION DE EMERGENCIAS HOSPITALARIAS
//   Estructuras de datos manuales: Cola, Pila, Lista Enlazada
//   DESCRIPCION GENERAL:
//   Este programa simula el sistema de gestión de un hospital.
//   Maneja tres módulos principales:
//     1) Cola FIFO  ? Sala de espera / Triage de pacientes
//     2) Pila LIFO  ? Almacén de suministros médicos
//     3) Lista Enlazada ? Historial clínico de pacientes
//   Toda la memoria se gestiona manualmente con new/delete.
// ================================================================

// ----------------------------------------------------------------
//  DIRECTIVAS DE INCLUSIÓN (Bibliotecas del sistema)
// ----------------------------------------------------------------
#include <iostream>   // Habilita cin y cout para entrada/salida estándar por consola
#include <cstring>    // Habilita funciones de cadenas C como strlen() para medir texto
#include <cstdlib>    // Habilita system() para limpiar la pantalla del SO
#include <iomanip>    // Habilita setw() y left para alinear columnas en tablas

using namespace std;  // Permite usar cout, cin, etc. sin escribir "std::" cada vez

// ================================================================
//  DEFINICIONES DE COLORES ANSI
//  Los códigos ANSI son secuencias de escape que el terminal
//  interpreta para cambiar el color del texto o el fondo.
//  Formato: "\033[" + código + "m"
//  Se usan con cout para "pintar" la salida en la consola.
// ================================================================
#define RESET     "\033[0m"    // Apaga todos los colores y regresa al color predeterminado
#define NEGRITA   "\033[1m"    // Activa el estilo negrita (texto más grueso)
#define ROJO      "\033[1;31m" // Negrita + color rojo (usado en errores críticos)
#define VERDE     "\033[1;32m" // Negrita + color verde (usado en mensajes de éxito)
#define AMARILLO  "\033[1;33m" // Negrita + color amarillo (usado en advertencias)
#define AZUL      "\033[1;34m" // Negrita + color azul (usado en etiquetas de campos)
#define MAGENTA   "\033[1;35m" // Negrita + color magenta (usado en menús y prompts)
#define CYAN      "\033[1;36m" // Negrita + color cian (usado en encabezados y líneas)
#define BLANCO    "\033[1;37m" // Negrita + blanco brillante (usado en datos importantes)
#define FONDO_AZ  "\033[44m"   // Fondo azul  ? nivel MODERADO (Triage nivel 3)
#define FONDO_CY  "\033[46m"   // Fondo cian  ? reservado para uso futuro
#define FONDO_RJ  "\033[41m"   // Fondo rojo  ? niveles CRITICO y GRAVE (Triage 1 y 2)
#define FONDO_VD  "\033[42m"   // Fondo verde ? niveles LEVE y MINIMO (Triage 4 y 5)


// ================================================================
//  UTILIDADES VISUALES
//  Funciones de bajo nivel que dibujan elementos estéticos:
//  líneas, banners, etiquetas y mensajes de estado.
//  Son llamadas desde casi todas las demás funciones del sistema.
// ================================================================

// ----------------------------------------------------------------
// void limpiar()
// Limpia la pantalla de la consola detectando el sistema operativo.
// En Windows usa "cls"; en Linux/Mac usa "clear".
// Se llama al inicio de cada sección para dar sensación de menú limpio.
// ----------------------------------------------------------------
void limpiar() {
#ifdef _WIN32
    system("cls");    // Comando de limpieza para sistemas Windows
#else
    system("clear");  // Comando de limpieza para sistemas Unix (Linux/Mac)
#endif
}

// ----------------------------------------------------------------
// void pausar()
// Detiene el flujo del programa hasta que el usuario presione ENTER.
// Usa cin.ignore() para descartar el '\n' residual que queda en el
// buffer del teclado después de un cin >> (entrada numérica).
// Luego cin.get() espera activamente la siguiente pulsación.
// ----------------------------------------------------------------
void pausar() {
    cout << AMARILLO << "\n  Presione ENTER para continuar..." << RESET;
    cin.ignore(1000, '\n'); // Descarta hasta 1000 caracteres o hasta encontrar '\n'
    cin.get();              // Bloquea el programa hasta que el usuario presione Enter
}

// ----------------------------------------------------------------
// void lineaDoble(int ancho = 62)
// Dibuja una línea horizontal con caracteres "=" en color CYAN.
// El parámetro 'ancho' define cuántos caracteres de ancho tendrá.
// Por defecto usa 62 caracteres para encajar en la pantalla estándar.
// Se usa para encabezados y secciones de alta importancia.
// ----------------------------------------------------------------
void lineaDoble(int ancho = 62) {
    cout << CYAN << "  "; // Sangría de 2 espacios antes de la línea
    for (int i = 0; i < ancho; i++) cout << "="; // Imprime '=' tantas veces como 'ancho'
    cout << RESET << "\n"; // Apaga el color y salta de línea
}

// ----------------------------------------------------------------
// void lineaSimple(int ancho = 62)
// Dibuja una línea horizontal con caracteres "-" en color AZUL.
// Más sutil que lineaDoble(); se usa como separador entre filas
// de tablas o dentro de secciones secundarias.
// ----------------------------------------------------------------
void lineaSimple(int ancho = 62) {
    cout << AZUL << "  ";
    for (int i = 0; i < ancho; i++) cout << "-"; // Imprime guiones '-'
    cout << RESET << "\n";
}

// ----------------------------------------------------------------
// void lineaPunteada(int ancho = 62)
// Dibuja una línea decorativa alternando "." y " " en color MAGENTA.
// El operador ternario "i % 2 == 0 ? "." : " "" alterna posiciones
// pares con punto e impares con espacio para crear efecto punteado.
// ----------------------------------------------------------------
void lineaPunteada(int ancho = 62) {
    cout << MAGENTA << "  ";
    for (int i = 0; i < ancho; i++) cout << (i % 2 == 0 ? "." : " "); // Alternancia visual
    cout << RESET << "\n";
}

// ----------------------------------------------------------------
// void centrar(const char* texto, int ancho = 62)
// Calcula el número de espacios necesarios para que el texto
// aparezca centrado dentro de un bloque de 'ancho' caracteres.
// Fórmula: espacios = (ancho - longitud_texto) / 2
// Se usa en el banner principal del sistema.
// ----------------------------------------------------------------
void centrar(const char* texto, int ancho = 62) {
    int len     = strlen(texto);          // Mide la longitud del texto con strlen de <cstring>
    int espacios = (ancho - len) / 2;    // Calcula el margen izquierdo para centrar
    cout << "  ";                         // Sangría base del borde izquierdo
    for (int i = 0; i < espacios; i++) cout << " "; // Imprime los espacios de relleno
    cout << texto << "\n";               // Imprime el texto ya centrado
}

// ----------------------------------------------------------------
// void banner()
// Dibuja el encabezado principal del sistema al ingresar al menú.
// Llama a limpiar() para limpiar pantalla, luego compone el logo
// del hospital con lineaDoble() y centrar() usando colores CYAN y BLANCO.
// Se llama cada vez que se regresa al menú principal.
// ----------------------------------------------------------------
void banner() {
    limpiar(); // Primero limpia la pantalla para un menú sin basura visual
    cout << "\n";
    lineaDoble(); // Línea superior de dobles "="
    // Cada bloque "||" actúa como marco decorativo lateral del banner
    cout << CYAN << "  ||" << BLANCO;
    centrar("HOSPITAL CENTRAL - SISTEMA DE EMERGENCIAS");
    cout << CYAN << "  ||" << BLANCO;
    centrar("Triage  |  Suministros  |  Historial Clinico");
    cout << CYAN << "  ||" << BLANCO;
    centrar("Estructuras de Datos Manuales - C++");
    lineaDoble(); // Línea inferior de cierre del banner
    cout << RESET;
}

// ----------------------------------------------------------------
// void encabezadoSeccion(const char* icono, const char* titulo, const char* subtitulo)
// Limpia la pantalla y dibuja un encabezado estructurado para cada
// módulo del sistema. Muestra un icono (ej: "[T]"), el título en
// BLANCO NEGRITA y opcionalmente un subtítulo en AZUL.
// La condición subtitulo[0] != '\0' verifica que el string no esté vacío
// antes de intentar imprimirlo.
// ----------------------------------------------------------------
void encabezadoSeccion(const char* icono, const char* titulo, const char* subtitulo = "") {
    limpiar(); // Limpia pantalla antes de mostrar la nueva sección
    cout << "\n";
    lineaDoble();
    // Icono en CYAN + Título en BLANCO NEGRITA
    cout << CYAN << "  " << icono << "  " << BLANCO << NEGRITA << titulo << RESET << "\n";
    if (subtitulo[0] != '\0') { // Solo imprime subtítulo si no es cadena vacía
        cout << AZUL << "        " << subtitulo << RESET << "\n";
    }
    lineaDoble();
    cout << "\n";
}

// ----------------------------------------------------------------
// void etiqueta(const char* campo, const char* valor)
// Imprime una fila de información con dos columnas:
//   Columna izquierda: nombre del campo (en AZUL, ancho fijo 22)
//   Columna derecha: valor de texto (en BLANCO)
// setw(22) de <iomanip> reserva exactamente 22 caracteres de ancho
// para el campo, y left alinea el texto hacia la izquierda.
// ----------------------------------------------------------------
void etiqueta(const char* campo, const char* valor) {
    cout << "  " << AZUL << left << setw(22) << campo << RESET  // Campo con ancho fijo
         << BLANCO << valor << RESET << "\n";                    // Valor sin restricción de ancho
}

// ----------------------------------------------------------------
// void etiquetaInt(const char* campo, int valor)
// Igual que etiqueta() pero recibe un entero (int) como valor.
// Imprime el número directamente en BLANCO alineado a la izquierda.
// Se usa para IDs, edades, cantidades y niveles numéricos.
// ----------------------------------------------------------------
void etiquetaInt(const char* campo, int valor) {
    cout << "  " << AZUL << left << setw(22) << campo << RESET
         << BLANCO << valor << RESET << "\n";
}

// ----------------------------------------------------------------
// void mensajeExito(const char* msg)
// Imprime un mensaje de confirmación verde con prefijo "[OK]".
// Enmarcado entre dos lineaSimple(50) para destacarlo visualmente.
// Se llama después de operaciones que finalizaron correctamente
// (registrar, eliminar, actualizar, desencolar, etc.).
// ----------------------------------------------------------------
void mensajeExito(const char* msg) {
    cout << "\n";
    lineaSimple(50);                                               // Línea superior decorativa
    cout << VERDE << "  [OK]  " << msg << RESET << "\n";         // Mensaje verde con ícono
    lineaSimple(50);                                               // Línea inferior decorativa
}

// ----------------------------------------------------------------
// void mensajeError(const char* msg)
// Imprime un mensaje de error rojo con prefijo "[!!]".
// Se usa cuando el usuario comete un error de entrada: ID duplicado,
// campo vacío, rango inválido, cola/pila vacía al intentar sacar, etc.
// ----------------------------------------------------------------
void mensajeError(const char* msg) {
    cout << "\n";
    lineaSimple(50);
    cout << ROJO << "  [!!]  " << msg << RESET << "\n";  // Mensaje rojo de alerta
    lineaSimple(50);
}

// ----------------------------------------------------------------
// void mensajeAdvertencia(const char* msg)
// Imprime un mensaje de advertencia amarillo con prefijo "[**]".
// Nivel intermedio entre error y éxito. Se usa cuando la estructura
// está vacía pero no es un error del usuario (p. ej.: sala vacía).
// ----------------------------------------------------------------
void mensajeAdvertencia(const char* msg) {
    cout << "\n";
    lineaSimple(50);
    cout << AMARILLO << "  [**]  " << msg << RESET << "\n"; // Mensaje amarillo de aviso
    lineaSimple(50);
}

// ----------------------------------------------------------------
// void mensajeInfo(const char* msg)
// Imprime un mensaje informativo en AZUL con prefijo "[..]".
// De bajo perfil visual; se usa para notificaciones secundarias
// que no requieren confirmación del usuario.
// ----------------------------------------------------------------
void mensajeInfo(const char* msg) {
    cout << "\n  " << AZUL << "[..] " << msg << RESET << "\n";
}

// ----------------------------------------------------------------
// void badgeNivel(int nivel)
// Imprime una etiqueta de color sólido (fondo) que indica el
// nivel de gravedad del paciente según el sistema de Triage:
//   Nivel 1 ? FONDO ROJO   ? "CRITICO"  (atención inmediata)
//   Nivel 2 ? FONDO ROJO   ? "GRAVE"    (atención urgente)
//   Nivel 3 ? FONDO AZUL   ? "MODERADO" (puede esperar un poco)
//   Nivel 4 ? FONDO VERDE  ? "LEVE"     (no urgente)
//   Nivel 5 ? FONDO VERDE  ? "MINIMO"   (consulta no urgente)
// El texto se imprime en BLANCO sobre el fondo de color.
// ----------------------------------------------------------------
void badgeNivel(int nivel) {
    switch (nivel) {
        case 1: cout << FONDO_RJ << BLANCO << " CRITICO  " << RESET; break; // Emergencia máxima
        case 2: cout << FONDO_RJ << BLANCO << " GRAVE    " << RESET; break; // Emergencia alta
        case 3: cout << FONDO_AZ << BLANCO << " MODERADO " << RESET; break; // Urgencia media
        case 4: cout << FONDO_VD << BLANCO << " LEVE      " << RESET; break; // Urgencia baja
        case 5: cout << FONDO_VD << BLANCO << " MINIMO   " << RESET; break; // Sin urgencia
    }
}

// ----------------------------------------------------------------
// void barraProgreso(int valor, int total)
// Dibuja una barra de progreso ASCII de 20 bloques en la consola.
// Calcula el porcentaje como: (valor * 100) / total
// Calcula los bloques '#' a pintar como: (valor * 20) / total
// Los '#' ya alcanzados se imprimen en VERDE, los restantes en AZUL.
// Se usa para mostrar la ocupación de la cola de pacientes.
// Guarda contra división por cero verificando que total != 0.
// ----------------------------------------------------------------
void barraProgreso(int valor, int total) {
    if (total == 0) {                                         // Protección contra división por cero
        cout << AZUL << "  [Sin datos]" << RESET << "\n";
        return;
    }
    int porcentaje = (valor * 100) / total;                  // Porcentaje de ocupación
    int bloques    = (valor * 20) / total;                   // Bloques llenos (escala 20)
    cout << "  [";
    for (int i = 0; i < 20; i++) {
        if (i < bloques) cout << VERDE << "#" << RESET;     // Bloque ocupado en verde
        else              cout << AZUL  << "-" << RESET;    // Bloque libre en azul
    }
    cout << "] " << BLANCO << porcentaje << "%" << RESET << "\n"; // Porcentaje al lado
}


// ================================================================
//  ESTRUCTURAS DE DATOS
//  Definición de los nodos y contenedores que forman las tres
//  estructuras de datos manuales del sistema.
//  No se usa ninguna clase de la STL (vector, list, stack, queue).
// ================================================================

// ----------------------------------------------------------------
// struct Paciente
// Nodo individual de la Cola FIFO de la sala de triage.
// Cada paciente es un nodo dinámico con sus datos y un puntero
// 'siguiente' que lo encadena con el próximo en la fila.
// Los arreglos de caracteres son estáticos (tamaño fijo en compilación).
// ----------------------------------------------------------------
struct Paciente {
    int       id;               
    char      nombre[80];       
    int       edad;            
    int       nivelEmergencia;  
    char      sintomas[150];    
    Paciente* siguiente;        // Puntero al siguiente nodo en la cola (NULL si es el último)
};

// ----------------------------------------------------------------
// struct ColaPacientes
// Contenedor que controla la Cola FIFO de pacientes.
// Mantiene punteros al frente (quien se atiende primero)
// y al final (donde llega el último paciente).
// 'cantidad' permite saber el tamaño sin recorrer toda la cola.
// ----------------------------------------------------------------
struct ColaPacientes {
    Paciente* frente;   // Puntero al primer paciente (próximo a ser atendido)
    Paciente* final;    // Puntero al último paciente (recién llegado a la fila)
    int       cantidad; // Contador de nodos activos en la cola
};

// ----------------------------------------------------------------
// struct Suministro
// Nodo individual de la Pila LIFO del almacén de insumos médicos.
// Cada suministro tiene los datos del lote y un puntero 'siguiente'
// que apunta al nodo que se encuentra inmediatamente debajo en la pila.
// ----------------------------------------------------------------
struct Suministro {
    int         idLote;              // Identificador único del lote (1 - 99999)
    char        nombreInsumo[80];    // Nombre del insumo médico (máx. 79 caracteres)
    int         cantidad;            // Unidades disponibles en el lote
    char        fechaVencimiento[20];// Fecha de vencimiento en formato texto (ej: "2025-12-31")
    Suministro* siguiente;           // Puntero al nodo debajo en la pila (NULL si es el fondo)
};

// ----------------------------------------------------------------
// struct PilaSuministros
// Contenedor que controla la Pila LIFO del almacén.
// Solo se accede por la 'cima' (único punto de entrada y salida LIFO).
// 'cantidad' permite saber cuántos lotes hay sin recorrer la pila.
// ----------------------------------------------------------------
struct PilaSuministros {
    Suministro* cima;     // Puntero al nodo superior (el último en entrar, primero en salir)
    int         cantidad; // Contador de nodos activos en la pila
};

// ----------------------------------------------------------------
// struct Historial
// Nodo individual de la Lista Enlazada Simple de historiales clínicos.
// Registra el diagnóstico y tratamiento de un paciente atendido.
// Puede haber múltiples historiales para distintos pacientes.
// ----------------------------------------------------------------
struct Historial {
    int        idHistorial;         // Identificador único del registro clínico
    int        idPaciente;          // ID del paciente al que corresponde el historial
    char       nombrePaciente[80];  // Nombre del paciente referenciado
    char       diagnostico[200];    // Diagnóstico médico (máx. 199 caracteres)
    char       tratamiento[200];    // Tratamiento indicado (máx. 199 caracteres)
    char       medicoResponsable[80];// Nombre del médico que atendió
    Historial* siguiente;           // Puntero al siguiente historial en la lista
};

// ----------------------------------------------------------------
// struct ListaHistoriales
// Contenedor que controla la Lista Enlazada de historiales clínicos.
// La inserción siempre se hace al inicio (en la 'cabeza') para O(1).
// Permite recorrido secuencial desde cabeza hasta el último nodo.
// ----------------------------------------------------------------
struct ListaHistoriales {
    Historial* cabeza;   // Puntero al primer historial de la lista (el más reciente)
    int        cantidad; // Contador de registros guardados en la lista
};


// ================================================================
//  PROTOTIPOS DE FUNCIONES
//  Declaraciones previas necesarias porque C++ requiere conocer
//  la firma de una función antes de usarla en otra función.
//  Las implementaciones completas vienen más adelante.
// ================================================================

// -- Inicializadores --
void inicializarCola(ColaPacientes& c);
void inicializarPila(PilaSuministros& p);
void inicializarLista(ListaHistoriales& l);

// -- Verificadores de estado vacío --
bool colaVacia(const ColaPacientes& c);
bool pilaVacia(const PilaSuministros& p);
bool listaVacia(const ListaHistoriales& l);

// -- Verificadores de duplicados por ID --
bool idPacienteExiste(const ColaPacientes& c, int id);
bool idLoteExiste(const PilaSuministros& p, int id);
bool idHistorialExiste(const ListaHistoriales& l, int id);

// -- Funciones de entrada validada --
int  leerEnteroValido(const char* prompt, int minVal, int maxVal);
void leerCadena(const char* prompt, char* buffer, int tam);

// -- Operaciones sobre la Cola de Pacientes --
void encolarPaciente(ColaPacientes& c);
void desencolarPaciente(ColaPacientes& c);
void mostrarCola(const ColaPacientes& c);
void buscarPaciente(const ColaPacientes& c);
int  contarPacientes(const ColaPacientes& c);
void liberarCola(ColaPacientes& c);

// -- Operaciones sobre la Pila de Suministros --
void apilarSuministro(PilaSuministros& p);
void desapilarSuministro(PilaSuministros& p);
void mostrarPila(const PilaSuministros& p);
void verTope(const PilaSuministros& p);
void liberarPila(PilaSuministros& p);

// -- Operaciones sobre la Lista de Historiales --
void insertarHistorial(ListaHistoriales& l);
void buscarHistorialPorID(const ListaHistoriales& l);
void mostrarHistoriales(const ListaHistoriales& l);
void eliminarHistorial(ListaHistoriales& l);
void actualizarDiagnostico(ListaHistoriales& l);
void liberarLista(ListaHistoriales& l);

// -- Funciones de menú e interfaz --
void menuPrincipal(ColaPacientes& c, PilaSuministros& p, ListaHistoriales& l);
void menuTriage(ColaPacientes& c);
void menuSuministros(PilaSuministros& p);
void menuHistorial(ListaHistoriales& l);
void menuReportes(const ColaPacientes& c, const PilaSuministros& p, const ListaHistoriales& l);


// ================================================================
//  VALIDACIONES E INPUTS
//  Funciones que controlan y filtran todo lo que el usuario escribe.
//  Garantizan que nunca llegue un dato corrupto a las estructuras.
// ================================================================

// ----------------------------------------------------------------
// int leerEnteroValido(const char* prompt, int minVal, int maxVal)
// Solicita un número entero al usuario dentro del rango [minVal, maxVal].
// Si el usuario escribe letras o un número fuera del rango:
//   1) cin.clear() ? resetea las banderas de error de cin
//   2) cin.ignore(1000, '\n') ? limpia los caracteres basura del buffer
//   3) Muestra mensajeError() y vuelve a pedir el dato
// Al obtener un valor válido, limpia el '\n' con cin.ignore() y retorna.
// Retorno: El entero validado dentro del rango permitido.
// ----------------------------------------------------------------
int leerEnteroValido(const char* prompt, int minVal, int maxVal) {
    int valor;
    while (true) {
        cout << MAGENTA << "  >> " << prompt << RESET; // Prompt en magenta con flecha ">>"
        if (cin >> valor && valor >= minVal && valor <= maxVal) {
            // Si cin leyó correctamente Y el valor está en el rango permitido
            cin.ignore(); // Elimina el '\n' para no contaminar la próxima lectura de cadena
            return valor; // Dato limpio y válido: se retorna
        }
        // Manejo de error: entrada inválida (letras, fuera de rango, etc.)
        cin.clear();            // Resetea las banderas de error (failbit, badbit)
        cin.ignore(1000, '\n'); // Descarta hasta 1000 caracteres del buffer hasta '\n'
        mensajeError("Valor invalido. Intente nuevamente.");
    }
}

// ----------------------------------------------------------------
// void leerCadena(const char* prompt, char* buffer, int tam)
// Solicita una cadena de texto al usuario usando cin.getline().
// getline() permite leer espacios en blanco (a diferencia de cin >>).
// Si el usuario presiona Enter sin escribir nada, buffer[0] == '\0'
// y la función muestra error y repite. Garantiza que el campo no quede vacío.
// Parámetro 'tam': tamaño máximo del buffer (coincide con el arreglo del struct).
// ----------------------------------------------------------------
void leerCadena(const char* prompt, char* buffer, int tam) {
    while (true) {
        cout << MAGENTA << "  >> " << prompt << RESET;
        cin.getline(buffer, tam); // Lee la línea completa incluyendo espacios
        if (buffer[0] != '\0') return; // Si el primer carácter no es el terminador, hay texto válido
        mensajeError("El campo no puede estar vacio. Intente nuevamente.");
    }
}


// ================================================================
//  INICIALIZADORES
//  Funciones que ponen a cero las estructuras al inicio del programa.
//  Usan paso por referencia (&) para modificar los objetos reales,
//  no copias. Todos los punteros se establecen a NULL y contadores a 0.
// ================================================================

// Inicializa la Cola: frente y final apuntan a NULL, contador = 0
void inicializarCola(ColaPacientes& c)    { c.frente = NULL; c.final = NULL; c.cantidad = 0; }

// Inicializa la Pila: la cima apunta a NULL, contador = 0
void inicializarPila(PilaSuministros& p)  { p.cima = NULL; p.cantidad = 0; }

// Inicializa la Lista: la cabeza apunta a NULL, contador = 0
void inicializarLista(ListaHistoriales& l){ l.cabeza = NULL; l.cantidad = 0; }


// ================================================================
//  VERIFICADORES DE ESTADO Y DUPLICADOS
// ================================================================

// ----------------------------------------------------------------
// bool colaVacia / pilaVacia / listaVacia
// Retornan 'true' si la estructura no tiene ningún nodo.
// La forma más eficiente de verificar vacío es comparar el puntero
// principal con NULL (frente para cola, cima para pila, cabeza para lista).
// ----------------------------------------------------------------
bool colaVacia(const ColaPacientes& c)    { return c.frente == NULL; } // Cola vacía si no hay frente
bool pilaVacia(const PilaSuministros& p)  { return p.cima   == NULL; } // Pila vacía si no hay cima
bool listaVacia(const ListaHistoriales& l){ return l.cabeza  == NULL; } // Lista vacía si no hay cabeza

// ----------------------------------------------------------------
// bool idPacienteExiste(const ColaPacientes& c, int id)
// Recorre secuencialmente la cola desde el frente hasta el final.
// Compara el campo 'id' de cada nodo con el ID buscado.
// Si encuentra coincidencia retorna true (duplicado detectado).
// Si llega a NULL sin encontrarlo, retorna false (ID disponible).
// Complejidad: O(n) en el peor caso.
// ----------------------------------------------------------------
bool idPacienteExiste(const ColaPacientes& c, int id) {
    Paciente* actual = c.frente;           // Empieza desde el primer paciente de la fila
    while (actual != NULL) {
        if (actual->id == id) return true; // ID ya existe ? duplicado
        actual = actual->siguiente;        // Avanza al siguiente nodo
    }
    return false; // Recorrió todo sin encontrar el ID ? es nuevo
}

// ----------------------------------------------------------------
// bool idLoteExiste(const PilaSuministros& p, int id)
// Recorre la pila desde la cima hacia el fondo buscando el idLote.
// Mismo algoritmo de búsqueda secuencial que idPacienteExiste.
// ----------------------------------------------------------------
bool idLoteExiste(const PilaSuministros& p, int id) {
    Suministro* actual = p.cima;            // Empieza desde el tope de la pila
    while (actual != NULL) {
        if (actual->idLote == id) return true; // Lote duplicado encontrado
        actual = actual->siguiente;             // Desciende al nodo debajo
    }
    return false;
}

// ----------------------------------------------------------------
// bool idHistorialExiste(const ListaHistoriales& l, int id)
// Recorre la lista desde la cabeza buscando el idHistorial.
// Protege contra la inserción de registros clínicos con ID repetido.
// ----------------------------------------------------------------
bool idHistorialExiste(const ListaHistoriales& l, int id) {
    Historial* actual = l.cabeza;                    // Empieza desde el primer historial
    while (actual != NULL) {
        if (actual->idHistorial == id) return true;  // Historial duplicado
        actual = actual->siguiente;
    }
    return false;
}

// ----------------------------------------------------------------
// int contarPacientes(const ColaPacientes& c)
// Retorna el contador interno de la cola sin recorrerla.
// Complejidad O(1) porque 'cantidad' se mantiene actualizado
// en cada encolar/desencolar.
// ----------------------------------------------------------------
int contarPacientes(const ColaPacientes& c) { return c.cantidad; }


// ================================================================
//  MODULO: COLA DE PACIENTES (SALA DE TRIAGE)
//  Implementación completa de la Cola FIFO.
//  Principio FIFO: First In, First Out.
//  El primero que llega es el primero en ser atendido.
// ================================================================

// ----------------------------------------------------------------
// void encolarPaciente(ColaPacientes& cola)
// PROPÓSITO: Registrar un nuevo paciente al final de la cola de espera.
// PASOS:
//   1) Muestra el encabezado de la sección.
//   2) Lee y valida el ID (verifica duplicados).
//   3) Lee edad y nivel de emergencia con rangos.
//   4) Reserva memoria dinámica con 'new'.
//   5) Copia los datos al nuevo nodo.
//   6) Si la cola está vacía ? el nuevo es frente Y final.
//      Si ya hay pacientes ? el último nodo apunta al nuevo, y final = nuevo.
//   7) Incrementa el contador y muestra confirmación.
// COMPLEJIDAD: O(n) por la búsqueda de duplicados + O(1) para insertar al final.
// ----------------------------------------------------------------
void encolarPaciente(ColaPacientes& cola) {
    encabezadoSeccion("[+]", "REGISTRAR PACIENTE", "Sala de Triage  >  Cola FIFO");

    // Solicita y valida el ID único del paciente (rango 1 a 99999)
    int id = leerEnteroValido("ID del paciente      : ", 1, 99999);
    if (idPacienteExiste(cola, id)) { // Verifica que no haya un paciente con el mismo ID
        mensajeError("ID ya registrado en la cola.");
        pausar(); return; // Sale de la función sin agregar nada
    }

    int edad  = leerEnteroValido("Edad                 : ", 0, 130);   // Edad válida 0-130
    int nivel = leerEnteroValido("Nivel emergencia (1-5): ", 1, 5);    // Nivel Triage 1-5

    // ---- Reserva de memoria dinámica ----
    Paciente* nuevo = new Paciente; // Pide al SO un bloque de memoria del tamaño de Paciente
    if (nuevo == NULL) {            // Control defensivo: si new falla en hardware dañado
        mensajeError("ERROR CRITICO: Sin memoria RAM disponible.");
        pausar(); return;
    }

    // ---- Carga de datos al nodo recién creado ----
    nuevo->id              = id;     // Operador '->' para acceder a campos a través del puntero
    nuevo->edad            = edad;
    nuevo->nivelEmergencia = nivel;
    nuevo->siguiente       = NULL;   // El último de la fila no tiene sucesor todavía

    // Lee cadenas de texto con espacios (cin.getline interno)
    leerCadena("Nombre completo      : ", nuevo->nombre,   80);
    leerCadena("Sintomas principales : ", nuevo->sintomas, 150);

    // ---- Lógica de inserción FIFO al final de la cola ----
    if (colaVacia(cola)) {
        // Cola vacía: el nuevo nodo es simultáneamente frente y final
        cola.frente = nuevo;
        cola.final  = nuevo;
    } else {
        // Cola con elementos: el último nodo enlaza su 'siguiente' al recién llegado
        cola.final->siguiente = nuevo; // El ex-último ahora apunta al nuevo
        cola.final            = nuevo; // El nuevo se convierte en el nuevo final
    }
    cola.cantidad++; // Incrementa el contador interno de pacientes en espera

    // ---- Confirmación visual ----
    cout << "\n";
    lineaDoble(50);
    cout << VERDE << "  PACIENTE ENCOLADO EXITOSAMENTE\n" << RESET;
    cout << BLANCO << "  ID: " << id << "  |  " << nuevo->nombre << "  |  Nivel: ";
    badgeNivel(nivel); // Muestra el badge de color según el nivel de emergencia
    cout << "\n";
    lineaDoble(50);
    pausar();
}

// ----------------------------------------------------------------
// void desencolarPaciente(ColaPacientes& cola)
// PROPÓSITO: Atender y eliminar al primer paciente de la cola (el del frente).
// PASOS:
//   1) Verifica que la cola no esté vacía.
//   2) Guarda la dirección del nodo del frente en un puntero temporal.
//   3) Muestra los datos del paciente que está siendo atendido.
//   4) Avanza el frente al siguiente nodo: cola.frente = cola.frente->siguiente.
//   5) Si el frente queda NULL, también limpia el final (cola completamente vacía).
//   6) Libera la memoria del nodo atendido con delete.
//   7) Asigna NULL al puntero temporal para evitar puntero colgante.
//   8) Decrementa el contador.
// COMPLEJIDAD: O(1) — siempre saca del frente, sin recorrer.
// ----------------------------------------------------------------
void desencolarPaciente(ColaPacientes& cola) {
    encabezadoSeccion("[>]", "ATENDER PACIENTE", "Sala de Triage  >  Desencolar (FIFO)");

    if (colaVacia(cola)) { // Verificación: no se puede atender si no hay pacientes
        mensajeAdvertencia("La sala de espera esta vacia. No hay pacientes.");
        pausar(); return;
    }

    // Guarda la dirección del nodo a eliminar para poder liberarlo después
    Paciente* nodoAtendido = cola.frente;

    // Muestra los datos del paciente antes de eliminarlo
    lineaSimple();
    cout << CYAN << "  PACIENTE SIENDO ATENDIDO:\n\n" << RESET;
    etiquetaInt("  ID Paciente    :", nodoAtendido->id);
    etiqueta   ("  Nombre         :", nodoAtendido->nombre);
    etiquetaInt("  Edad           :", nodoAtendido->edad);
    cout << "  " << AZUL << left << setw(22) << "  Nivel            :" << RESET << " ";
    badgeNivel(nodoAtendido->nivelEmergencia); // Badge colorido de gravedad
    cout << "\n";
    etiqueta   ("  Sintomas       :", nodoAtendido->sintomas);
    lineaSimple();

    // ---- Avance del frente: lógica FIFO ----
    cola.frente = cola.frente->siguiente; // El frente ahora es el segundo en la fila

    if (cola.frente == NULL) {
        // Si el frente quedó en NULL, la cola quedó completamente vacía
        cola.final = NULL; // También limpiamos el final para evitar puntero inválido
    }

    // ---- Liberación de memoria física ----
    delete nodoAtendido;   // Devuelve el bloque de memoria al sistema operativo
    nodoAtendido = NULL;   // Puntero colgante ? lo ponemos a NULL por seguridad
    cola.cantidad--;       // Un paciente menos en la sala de espera

    mensajeExito("Paciente atendido y removido de la cola. Memoria liberada.");
    pausar();
}

// ----------------------------------------------------------------
// void mostrarCola(const ColaPacientes& cola)
// PROPÓSITO: Mostrar todos los pacientes en la cola en formato de tabla.
// Usa un puntero auxiliar 'actual' para recorrer sin modificar la cola.
// Muestra posición, ID, nombre, edad, nivel (con badge) y síntomas.
// Los encabezados de columna usan setw() para alineación perfecta.
// COMPLEJIDAD: O(n) — recorre todos los nodos.
// ----------------------------------------------------------------
void mostrarCola(const ColaPacientes& cola) {
    encabezadoSeccion("[=]", "COLA DE ESPERA", "Sala de Triage  >  Estado actual");

    if (colaVacia(cola)) {
        mensajeAdvertencia("La sala de espera esta vacia.");
        pausar(); return;
    }

    // Muestra el total de pacientes en espera
    cout << BLANCO << "  Pacientes en espera: " << CYAN << cola.cantidad << RESET << "\n\n";

    // ---- Cabecera de la tabla con ancho fijo por columna ----
    lineaSimple(62);
    cout << "  " << CYAN
         << left << setw(6)  << "POS"       // Columna posición (6 chars)
         << left << setw(7)  << "ID"        // Columna ID (7 chars)
         << left << setw(22) << "NOMBRE"    // Columna nombre (22 chars)
         << left << setw(6)  << "EDAD"      // Columna edad (6 chars)
         << left << setw(12) << "NIVEL"     // Columna nivel (12 chars)
         << "SINTOMAS\n" << RESET;          // Columna síntomas (sin límite)
    lineaSimple(62);

    // ---- Recorrido secuencial con puntero auxiliar ----
    Paciente* actual = cola.frente; // Copia temporal del frente (NO modifica la cola)
    int pos = 1;                    // Contador de posición visible para el usuario
    while (actual != NULL) {
        cout << "  "
             << AMARILLO << left << setw(6)  << pos++          << RESET // Nro. de posición
             << BLANCO   << left << setw(7)  << actual->id     << RESET // ID del paciente
             <<             left << setw(22) << actual->nombre          // Nombre
             <<             left << setw(6)  << actual->edad            // Edad
             << "  ";
        badgeNivel(actual->nivelEmergencia); // Badge de color del nivel de emergencia
        cout << "  " << actual->sintomas << "\n"; // Síntomas al final de la fila
        actual = actual->siguiente; // Avanza al siguiente nodo (enlace de cadena)
    }
    lineaSimple(62);
    pausar();
}

// ----------------------------------------------------------------
// void buscarPaciente(const ColaPacientes& cola)
// PROPÓSITO: Buscar un paciente en la cola por su ID y mostrar su ficha.
// Recorre secuencialmente con un puntero auxiliar comparando IDs.
// Si lo encuentra muestra los datos y su posición en la fila.
// Si no lo encuentra al llegar a NULL, muestra mensaje de error.
// COMPLEJIDAD: O(n) en el peor caso (está al final o no existe).
// ----------------------------------------------------------------
void buscarPaciente(const ColaPacientes& cola) {
    encabezadoSeccion("[?]", "BUSCAR PACIENTE", "Sala de Triage  >  Busqueda por ID");

    if (colaVacia(cola)) {
        mensajeAdvertencia("La cola esta vacia. No hay pacientes.");
        pausar(); return;
    }

    int id = leerEnteroValido("ID del paciente a buscar: ", 1, 99999);

    Paciente* actual  = cola.frente; // Puntero auxiliar de recorrido
    int posicion = 1;                // Rastreamos la posición para informar al usuario
    while (actual != NULL) {
        if (actual->id == id) { // Criterio de búsqueda: coincidencia de ID
            cout << "\n";
            lineaDoble(50);
            cout << VERDE << "  PACIENTE ENCONTRADO  (posicion " << posicion << " en cola)\n" << RESET;
            lineaDoble(50);
            etiquetaInt("  ID             :", actual->id);
            etiqueta   ("  Nombre         :", actual->nombre);
            etiquetaInt("  Edad           :", actual->edad);
            cout << "  " << AZUL << left << setw(22) << "  Nivel            :" << RESET << " ";
            badgeNivel(actual->nivelEmergencia);
            cout << "\n";
            etiqueta   ("  Sintomas       :", actual->sintomas);
            lineaDoble(50);
            pausar(); return; // Encontrado: salimos inmediatamente de la función
        }
        actual = actual->siguiente; // No coincide: avanza al siguiente
        posicion++;                 // Incrementa el contador de posición
    }

    // Si el while terminó sin encontrar, el ID no existe en la cola
    mensajeError("Paciente no encontrado en la cola de espera.");
    pausar();
}

// ----------------------------------------------------------------
// void liberarCola(ColaPacientes& cola)
// PROPÓSITO: Liberar toda la memoria dinámica de la cola al cerrar el programa.
// Recorre la cola desde el frente, guardando el siguiente antes de borrar.
// Al terminar pone el final en NULL y el contador en 0.
// Se llama OBLIGATORIAMENTE al final de main() para evitar memory leaks.
// ----------------------------------------------------------------
void liberarCola(ColaPacientes& cola) {
    while (!colaVacia(cola)) {
        Paciente* temp  = cola.frente;           // Guarda referencia del nodo a borrar
        cola.frente     = cola.frente->siguiente; // Avanza el frente antes de borrar
        delete temp;                             // Libera el nodo guardado
        temp = NULL;                             // Limpia el puntero temporal
    }
    cola.final = NULL; cola.cantidad = 0; // Restablece el estado inicial
}


// ================================================================
//  MODULO: PILA DE SUMINISTROS (ALMACEN MEDICO)
//  Implementación completa de la Pila LIFO.
//  Principio LIFO: Last In, First Out.
//  El último suministro en ingresar es el primero en retirarse.
//  Único punto de acceso: la CIMA.
// ================================================================

// ----------------------------------------------------------------
// void apilarSuministro(PilaSuministros& pila)
// PROPÓSITO: Agregar un nuevo suministro médico encima de la pila (cima).
// PASOS:
//   1) Muestra encabezado de la sección de almacén.
//   2) Lee y valida el ID de lote (verifica duplicados).
//   3) Lee la cantidad de unidades.
//   4) Reserva memoria dinámica con new.
//   5) Copia datos al nuevo nodo.
//   6) El 'siguiente' del nuevo nodo apunta a la cima actual (se inserta arriba).
//   7) La cima del sistema se actualiza al nuevo nodo.
//   8) Incrementa contador y confirma.
// COMPLEJIDAD: O(n) búsqueda duplicado + O(1) inserción en cima.
// ----------------------------------------------------------------
void apilarSuministro(PilaSuministros& pila) {
    encabezadoSeccion("[+]", "REGISTRAR SUMINISTRO", "Almacen  >  Pila LIFO");

    int id = leerEnteroValido("ID del lote           : ", 1, 99999);
    if (idLoteExiste(pila, id)) { // Verifica que el ID del lote no esté repetido
        mensajeError("Ya existe un suministro con ese ID de lote.");
        pausar(); return;
    }
    int cant = leerEnteroValido("Cantidad de unidades  : ", 1, 99999);

    // ---- Reserva de memoria dinámica para el nuevo suministro ----
    Suministro* nuevo = new Suministro;
    if (nuevo == NULL) {
        mensajeError("ERROR CRITICO: Sin memoria RAM disponible.");
        pausar(); return;
    }

    // ---- Carga de datos ----
    nuevo->idLote   = id;
    nuevo->cantidad = cant;
    leerCadena("Nombre del insumo     : ", nuevo->nombreInsumo,     80);
    leerCadena("Fecha vencimiento     : ", nuevo->fechaVencimiento, 20);

    // ---- Lógica de inserción LIFO: siempre en la cima ----
    nuevo->siguiente = pila.cima; // El nuevo apunta al que antes era la cima (lo "empuja" abajo)
    pila.cima        = nuevo;     // La cima ahora es el nuevo suministro recién apilado
    pila.cantidad++;              // Un suministro más en el almacén

    // ---- Confirmación visual ----
    cout << "\n";
    lineaDoble(50);
    cout << VERDE << "  SUMINISTRO APILADO EN LA CIMA\n" << RESET;
    cout << BLANCO << "  Lote: " << id << "  |  " << nuevo->nombreInsumo
                   << "  |  Cant: " << cant << "\n";
    lineaDoble(50);
    pausar();
}

// ----------------------------------------------------------------
// void desapilarSuministro(PilaSuministros& pila)
// PROPÓSITO: Retirar el suministro que está en la cima de la pila (LIFO).
// PASOS:
//   1) Verifica que la pila no esté vacía.
//   2) Guarda la dirección de la cima en puntero temporal.
//   3) Muestra los datos del suministro que se retira.
//   4) La nueva cima pasa a ser el nodo que estaba debajo: pila.cima = pila.cima->siguiente.
//   5) Libera la memoria del nodo retirado con delete.
//   6) Decrementa el contador.
// COMPLEJIDAD: O(1) — siempre saca de la cima directamente.
// ----------------------------------------------------------------
void desapilarSuministro(PilaSuministros& pila) {
    encabezadoSeccion("[<]", "RETIRAR SUMINISTRO", "Almacen  >  Desapilar (LIFO)");

    if (pilaVacia(pila)) {
        mensajeAdvertencia("El almacen esta vacio. No hay suministros disponibles.");
        pausar(); return;
    }

    // Guarda referencia a la cima actual (nodo a eliminar)
    Suministro* nodoRetirado = pila.cima;

    // Muestra datos del suministro antes de eliminarlo
    lineaSimple();
    cout << CYAN << "  SUMINISTRO SIENDO RETIRADO:\n\n" << RESET;
    etiquetaInt("  ID Lote        :", nodoRetirado->idLote);
    etiqueta   ("  Insumo         :", nodoRetirado->nombreInsumo);
    etiquetaInt("  Cantidad       :", nodoRetirado->cantidad);
    etiqueta   ("  Vencimiento    :", nodoRetirado->fechaVencimiento);
    lineaSimple();

    // ---- Descenso de la cima: lógica LIFO ----
    pila.cima = pila.cima->siguiente; // La nueva cima es el nodo que estaba inmediatamente debajo

    // ---- Liberación de memoria ----
    delete nodoRetirado;   // Devuelve el bloque al SO
    nodoRetirado = NULL;   // Evita puntero colgante
    pila.cantidad--;       // Un lote menos en el inventario

    mensajeExito("Suministro retirado. Memoria liberada correctamente.");
    pausar();
}

// ----------------------------------------------------------------
// void mostrarPila(const PilaSuministros& pila)
// PROPÓSITO: Listar todos los suministros del almacén desde la cima hasta el fondo.
// Usa puntero auxiliar para recorrer sin modificar la pila.
// Agrega la etiqueta "<<CIMA" a la primera posición para identificarla.
// COMPLEJIDAD: O(n) — recorre todos los nodos de la pila.
// ----------------------------------------------------------------
void mostrarPila(const PilaSuministros& pila) {
    encabezadoSeccion("[=]", "INVENTARIO DEL ALMACEN", "Almacen  >  Estado de la pila");

    if (pilaVacia(pila)) {
        mensajeAdvertencia("El almacen esta vacio.");
        pausar(); return;
    }

    cout << BLANCO << "  Suministros almacenados: " << CYAN << pila.cantidad << RESET << "\n\n";

    // ---- Cabecera de tabla formateada ----
    lineaSimple(62);
    cout << "  " << CYAN
         << left << setw(5)  << "POS"         // Posición en la pila
         << left << setw(8)  << "LOTE"        // ID del lote
         << left << setw(24) << "INSUMO"      // Nombre del insumo
         << left << setw(8)  << "CANT"        // Cantidad de unidades
         << "VENCIMIENTO\n" << RESET;         // Fecha de vencimiento
    lineaSimple(62);

    // ---- Recorrido desde la cima hacia el fondo ----
    Suministro* actual = pila.cima; // Puntero auxiliar que no modifica la pila
    int pos = 1;
    while (actual != NULL) {
        // Marcador visual: solo el primero (pos==1) es la cima activa
        const char* tag = (pos == 1) ? " <<CIMA" : ""; // Etiqueta condicional
        cout << "  "
             << AMARILLO << left << setw(5)  << pos++               << RESET  // Posición
             << BLANCO   << left << setw(8)  << actual->idLote      << RESET  // ID lote
             <<             left << setw(24) << actual->nombreInsumo          // Insumo
             << VERDE    << left << setw(8)  << actual->cantidad    << RESET   // Cantidad en verde
             << actual->fechaVencimiento                                       // Vencimiento
             << CYAN << tag << RESET << "\n"; // Marca CIMA en cian si corresponde
        actual = actual->siguiente; // Desciende al nodo de abajo
    }
    lineaSimple(62);
    pausar();
}

// ----------------------------------------------------------------
// void verTope(const PilaSuministros& pila)
// PROPÓSITO: Mostrar los datos del suministro en la cima SIN retirarlo.
// Esta operación se llama "peek" en teoría de pilas.
// Acceso en O(1): solo inspecciona pila.cima sin ningún recorrido.
// ----------------------------------------------------------------
void verTope(const PilaSuministros& pila) {
    encabezadoSeccion("[*]", "SUMINISTRO EN LA CIMA", "Almacen  >  Ultimo en entrar");

    if (pilaVacia(pila)) {
        mensajeAdvertencia("El almacen esta vacio.");
        pausar(); return;
    }

    // Inspección directa del tope sin moverlo ni eliminarlo
    Suministro* tope = pila.cima; // Solo una referencia de lectura; no modifica la pila
    lineaDoble(50);
    cout << VERDE << "  TOPE DE LA PILA:\n\n" << RESET;
    etiquetaInt("  ID Lote        :", tope->idLote);
    etiqueta   ("  Insumo         :", tope->nombreInsumo);
    etiquetaInt("  Cantidad       :", tope->cantidad);
    etiqueta   ("  Vencimiento    :", tope->fechaVencimiento);
    lineaDoble(50);
    pausar();
}

// ----------------------------------------------------------------
// void liberarPila(PilaSuministros& pila)
// PROPÓSITO: Liberar toda la memoria de la pila al cerrar el programa.
// Repite desapilar manualmente hasta que la pila quede vacía.
// OBLIGATORIO llamar en main() para evitar fugas de memoria.
// ----------------------------------------------------------------
void liberarPila(PilaSuministros& pila) {
    while (!pilaVacia(pila)) {
        Suministro* temp = pila.cima;          // Guarda referencia a eliminar
        pila.cima        = pila.cima->siguiente; // La cima baja al nodo de abajo
        delete temp;                            // Libera el nodo guardado
        temp = NULL;                            // Limpia puntero temporal
    }
    pila.cantidad = 0; // Contador a cero (la cima ya está en NULL por el while)
}


// ================================================================
//  MODULO: LISTA DE HISTORIALES CLINICOS
//  Implementación completa de la Lista Enlazada Simple.
//  Inserción siempre al INICIO (cabeza) en O(1).
//  Búsqueda, eliminación y actualización en O(n).
// ================================================================

// ----------------------------------------------------------------
// void insertarHistorial(ListaHistoriales& lista)
// PROPÓSITO: Registrar un nuevo historial clínico al inicio de la lista.
// PASOS:
//   1) Verifica que el ID del historial no esté duplicado.
//   2) Lee todos los datos del historial con validación.
//   3) Reserva memoria con new.
//   4) El 'siguiente' del nuevo apunta a la cabeza actual.
//   5) La cabeza se actualiza al nuevo nodo (inserción en O(1)).
//   6) Incrementa contador.
// Insertar al inicio es más eficiente que al final porque no requiere
// recorrer toda la lista para encontrar el último nodo.
// ----------------------------------------------------------------
void insertarHistorial(ListaHistoriales& lista) {
    encabezadoSeccion("[+]", "REGISTRAR HISTORIAL CLINICO", "Historial  >  Insercion al inicio");

    int id = leerEnteroValido("ID del historial      : ", 1, 99999);
    if (idHistorialExiste(lista, id)) { // Bloquea IDs repetidos
        mensajeError("Ya existe un historial con ese ID.");
        pausar(); return;
    }
    int idPac = leerEnteroValido("ID del paciente       : ", 1, 99999); // ID del paciente referenciado

    // ---- Reserva de memoria para el nuevo nodo ----
    Historial* nuevo = new Historial;
    if (nuevo == NULL) {
        mensajeError("ERROR CRITICO: Sin memoria RAM disponible.");
        pausar(); return;
    }

    // ---- Carga de datos ----
    nuevo->idHistorial = id;
    nuevo->idPaciente  = idPac;
    leerCadena("Nombre del paciente   : ", nuevo->nombrePaciente,    80);
    leerCadena("Diagnostico           : ", nuevo->diagnostico,      200);
    leerCadena("Tratamiento           : ", nuevo->tratamiento,      200);
    leerCadena("Medico responsable    : ", nuevo->medicoResponsable,  80);

    // ---- Inserción al inicio de la lista (O(1)) ----
    nuevo->siguiente = lista.cabeza; // El nuevo apunta a lo que antes era el primer historial
    lista.cabeza     = nuevo;        // La cabeza de la lista ahora apunta al nuevo historial
    lista.cantidad++;                // Un registro más en el sistema

    mensajeExito("Historial clinico registrado exitosamente al inicio de la lista.");
    pausar();
}

// ----------------------------------------------------------------
// void buscarHistorialPorID(const ListaHistoriales& lista)
// PROPÓSITO: Localizar y mostrar un historial clínico por su ID único.
// Recorrido secuencial desde la cabeza. Si coincide el ID, muestra
// la ficha completa y su posición en la lista. Si no existe, muestra error.
// COMPLEJIDAD: O(n) en el peor caso.
// ----------------------------------------------------------------
void buscarHistorialPorID(const ListaHistoriales& lista) {
    encabezadoSeccion("[?]", "BUSCAR HISTORIAL CLINICO", "Historial  >  Busqueda secuencial");

    if (listaVacia(lista)) {
        mensajeAdvertencia("No hay historiales registrados.");
        pausar(); return;
    }

    int id = leerEnteroValido("ID del historial a buscar: ", 1, 99999);

    Historial* actual = lista.cabeza; // Puntero auxiliar de recorrido
    int posicion = 1;
    while (actual != NULL) {
        if (actual->idHistorial == id) { // Criterio de coincidencia
            cout << "\n";
            lineaDoble(50);
            cout << VERDE << "  HISTORIAL ENCONTRADO  (posicion " << posicion << ")\n" << RESET;
            lineaDoble(50);
            etiquetaInt("  ID Historial   :", actual->idHistorial);
            etiquetaInt("  ID Paciente    :", actual->idPaciente);
            etiqueta   ("  Nombre         :", actual->nombrePaciente);
            etiqueta   ("  Diagnostico    :", actual->diagnostico);
            etiqueta   ("  Tratamiento    :", actual->tratamiento);
            etiqueta   ("  Medico         :", actual->medicoResponsable);
            lineaDoble(50);
            pausar(); return; // Encontrado: termina la función inmediatamente
        }
        actual = actual->siguiente; // Avanza al siguiente historial
        posicion++;
    }

    mensajeError("Historial no encontrado en la lista.");
    pausar();
}

// ----------------------------------------------------------------
// void mostrarHistoriales(const ListaHistoriales& lista)
// PROPÓSITO: Listar todos los historiales clínicos almacenados.
// Recorre toda la lista mostrando cada historial con formato de tarjeta.
// COMPLEJIDAD: O(n) — recorre todos los nodos.
// ----------------------------------------------------------------
void mostrarHistoriales(const ListaHistoriales& lista) {
    encabezadoSeccion("[=]", "TODOS LOS HISTORIALES CLINICOS", "Historial  >  Lista completa");

    if (listaVacia(lista)) {
        mensajeAdvertencia("No hay historiales registrados.");
        pausar(); return;
    }

    cout << BLANCO << "  Total de historiales: " << CYAN << lista.cantidad << RESET << "\n\n";

    Historial* actual = lista.cabeza; // Puntero auxiliar (no modifica la lista)
    int pos = 1;
    while (actual != NULL) {
        lineaSimple(62);
        // Encabezado de cada tarjeta con número de historial e ID
        cout << CYAN << "  HISTORIAL #" << pos++
             << "  [ID: " << actual->idHistorial << "]" << RESET << "\n";
        lineaSimple(62);
        etiquetaInt("  ID Paciente    :", actual->idPaciente);
        etiqueta   ("  Nombre         :", actual->nombrePaciente);
        etiqueta   ("  Diagnostico    :", actual->diagnostico);
        etiqueta   ("  Tratamiento    :", actual->tratamiento);
        etiqueta   ("  Medico         :", actual->medicoResponsable);
        actual = actual->siguiente; // Enlace al siguiente historial de la cadena
    }
    lineaSimple(62);
    pausar();
}

// ----------------------------------------------------------------
// void eliminarHistorial(ListaHistoriales& lista)
// PROPÓSITO: Eliminar un historial clínico de la lista por su ID.
// Usa el patrón clásico de eliminación en lista enlazada:
//   - Puntero 'actual' para recorrer.
//   - Puntero 'anterior' para mantener el nodo previo.
// CASOS:
//   A) El nodo a eliminar es la CABEZA:
//      ? lista.cabeza = actual->siguiente
//   B) El nodo está en el MEDIO o FINAL:
//      ? anterior->siguiente = actual->siguiente (puenteo del nodo)
// Después de cualquier caso: delete actual, contador--.
// COMPLEJIDAD: O(n) en el peor caso.
// ----------------------------------------------------------------
void eliminarHistorial(ListaHistoriales& lista) {
    encabezadoSeccion("[-]", "ELIMINAR HISTORIAL CLINICO", "Historial  >  Eliminacion por ID");

    if (listaVacia(lista)) {
        mensajeAdvertencia("No hay historiales para eliminar.");
        pausar(); return;
    }

    int id = leerEnteroValido("ID del historial a eliminar: ", 1, 99999);

    Historial* actual   = lista.cabeza; // Puntero de recorrido
    Historial* anterior = NULL;         // Puntero al nodo previo (NULL al inicio = estamos en cabeza)

    while (actual != NULL) {
        if (actual->idHistorial == id) { // Nodo objetivo encontrado

            if (anterior == NULL) {
                // CASO A: Es la cabeza ? la nueva cabeza es el siguiente nodo
                lista.cabeza = actual->siguiente;
            } else {
                // CASO B: Está en medio o al final ? puenteamos al eliminado
                anterior->siguiente = actual->siguiente; // Une el anterior con el sucesor del eliminado
            }

            // ---- Liberación de memoria del nodo eliminado ----
            delete actual;
            actual = NULL;
            lista.cantidad--;

            mensajeExito("Historial eliminado. Memoria liberada correctamente.");
            pausar(); return;
        }

        anterior = actual;           // El actual se convierte en el "anterior" de la próxima iteración
        actual   = actual->siguiente; // Avanzamos al siguiente nodo
    }

    // Si el while terminó sin retornar: el ID no existe en la lista
    mensajeError("No se encontro ningun historial con ese ID.");
    pausar();
}

// ----------------------------------------------------------------
// void actualizarDiagnostico(ListaHistoriales& lista)
// PROPÓSITO: Modificar el diagnóstico y tratamiento de un historial existente.
// Busca el historial por ID y sobreescribe directamente los campos
// 'diagnostico' y 'tratamiento' del nodo usando leerCadena().
// No necesita liberar ni crear nodos: modifica in-place.
// COMPLEJIDAD: O(n) para encontrar el nodo.
// ----------------------------------------------------------------
void actualizarDiagnostico(ListaHistoriales& lista) {
    encabezadoSeccion("[~]", "ACTUALIZAR DIAGNOSTICO", "Historial  >  Modificar registro");

    if (listaVacia(lista)) {
        mensajeAdvertencia("No hay historiales registrados.");
        pausar(); return;
    }

    int id = leerEnteroValido("ID del historial a actualizar: ", 1, 99999);

    Historial* actual = lista.cabeza;
    while (actual != NULL) {
        if (actual->idHistorial == id) { // Historial encontrado
            // Muestra los valores actuales antes de modificar
            cout << AMARILLO << "\n  Diagnostico actual : " << RESET << actual->diagnostico << "\n";
            cout << AMARILLO <<   "  Tratamiento actual : " << RESET << actual->tratamiento << "\n\n";

            // Sobreescribe directamente los arreglos de caracteres del nodo
            leerCadena("Nuevo diagnostico  : ", actual->diagnostico, 200);
            leerCadena("Nuevo tratamiento  : ", actual->tratamiento, 200);

            mensajeExito("Historial actualizado exitosamente.");
            pausar(); return;
        }
        actual = actual->siguiente;
    }

    mensajeError("No se encontro ningun historial con ese ID.");
    pausar();
}

// ----------------------------------------------------------------
// void liberarLista(ListaHistoriales& lista)
// PROPÓSITO: Liberar toda la memoria de la lista al cerrar el programa.
// Recorre desde la cabeza, guarda el nodo actual, avanza, luego borra.
// OBLIGATORIO llamar en main() para evitar fugas de memoria.
// ----------------------------------------------------------------
void liberarLista(ListaHistoriales& lista) {
    Historial* actual = lista.cabeza;
    while (actual != NULL) {
        Historial* temp = actual;    // Guarda referencia al nodo actual
        actual = actual->siguiente;  // Avanza ANTES de borrar (si borramos primero perdemos el enlace)
        delete temp;                 // Libera el nodo guardado
        temp = NULL;                 // Limpia el puntero temporal
    }
    lista.cabeza = NULL; lista.cantidad = 0; // Resetea el estado de la lista
}


// ================================================================
//  CAPA DE MENÚS DE INTERFAZ
//  Funciones que muestran las opciones al usuario y despachan las
//  acciones según la selección. Usan bucles do-while para que el
//  menú se repita hasta que el usuario elija "0" para salir.
// ================================================================

// ----------------------------------------------------------------
// void menuTriage(ColaPacientes& cola)
// PROPÓSITO: Submenú del módulo de Triage. Gestiona la Cola FIFO.
// Opciones:
//   1 ? encolarPaciente()     (agregar al final)
//   2 ? desencolarPaciente()  (atender al primero)
//   3 ? mostrarCola()         (ver lista de espera)
//   4 ? buscarPaciente()      (buscar por ID)
//   5 ? contarPacientes()     (total + barra de progreso)
//   0 ? regresa al menú principal
// ----------------------------------------------------------------
void menuTriage(ColaPacientes& cola) {
    int op;
    do {
        encabezadoSeccion("[T]", "GESTION DE TRIAGE", "Cola FIFO  >  Sala de Espera");
        cout << MAGENTA
             << "  [1]  Registrar nuevo paciente\n"
             << "  [2]  Atender paciente (desencolar)\n"
             << "  [3]  Ver cola de espera\n"
             << "  [4]  Buscar paciente por ID\n"
             << "  [5]  Contar pacientes en espera\n"
             << "\n  [0]  Volver al menu principal\n\n" << RESET;
        lineaSimple(40);
        op = leerEnteroValido("Opcion: ", 0, 5); // Solo acepta 0-5, recurrente hasta valor válido
        switch (op) {
            case 1: encolarPaciente(cola);    break; // Alta de paciente en cola
            case 2: desencolarPaciente(cola); break; // Atender primer paciente
            case 3: mostrarCola(cola);        break; // Ver todos en espera
            case 4: buscarPaciente(cola);     break; // Buscar por ID
            case 5:
                // Muestra el total de pacientes con barra gráfica de ocupación
                encabezadoSeccion("[#]", "CONTEO DE PACIENTES", "");
                cout << "\n  " << AZUL << "Pacientes en cola de espera: "
                     << CYAN << contarPacientes(cola) << RESET << "\n";
                barraProgreso(contarPacientes(cola), 20); // Escala estimada a 20 cupos máximos
                pausar(); break;
        }
    } while (op != 0); // Repite el menú hasta que el usuario elija salir
}

// ----------------------------------------------------------------
// void menuSuministros(PilaSuministros& pila)
// PROPÓSITO: Submenú del módulo de Almacén. Gestiona la Pila LIFO.
// Opciones:
//   1 ? apilarSuministro()     (agregar en la cima)
//   2 ? desapilarSuministro()  (retirar de la cima)
//   3 ? mostrarPila()          (ver inventario completo)
//   4 ? verTope()              (peek: ver cima sin retirar)
//   0 ? regresa al menú principal
// ----------------------------------------------------------------
void menuSuministros(PilaSuministros& pila) {
    int op;
    do {
        encabezadoSeccion("[S]", "GESTION DE SUMINISTROS", "Pila LIFO  >  Almacen");
        cout << MAGENTA
             << "  [1]  Registrar suministro (apilar)\n"
             << "  [2]  Retirar suministro (desapilar)\n"
             << "  [3]  Ver inventario completo\n"
             << "  [4]  Ver suministro en la cima\n"
             << "\n  [0]  Volver al menu principal\n\n" << RESET;
        lineaSimple(40);
        op = leerEnteroValido("Opcion: ", 0, 4); // Solo acepta 0-4
        switch (op) {
            case 1: apilarSuministro(pila);    break; // Agrega suministro a la cima
            case 2: desapilarSuministro(pila); break; // Retira el suministro de la cima
            case 3: mostrarPila(pila);         break; // Lista todos los insumos
            case 4: verTope(pila);             break; // Muestra solo la cima (peek)
        }
    } while (op != 0);
}

// ----------------------------------------------------------------
// void menuHistorial(ListaHistoriales& lista)
// PROPÓSITO: Submenú del módulo de Historial Clínico. Gestiona la Lista Enlazada.
// Opciones:
//   1 ? insertarHistorial()       (agregar al inicio de la lista)
//   2 ? buscarHistorialPorID()    (buscar por ID)
//   3 ? mostrarHistoriales()      (listar todos)
//   4 ? eliminarHistorial()       (borrar por ID)
//   5 ? actualizarDiagnostico()   (modificar diagnóstico y tratamiento)
//   0 ? regresa al menú principal
// ----------------------------------------------------------------
void menuHistorial(ListaHistoriales& lista) {
    int op;
    do {
        encabezadoSeccion("[H]", "GESTION DE HISTORIAL CLINICO", "Lista Enlazada  >  Registros");
        cout << MAGENTA
             << "  [1]  Registrar nuevo historial\n"
             << "  [2]  Buscar historial por ID\n"
             << "  [3]  Ver todos los historiales\n"
             << "  [4]  Eliminar historial\n"
             << "  [5]  Actualizar diagnostico\n"
             << "\n  [0]  Volver al menu principal\n\n" << RESET;
        lineaSimple(40);
        op = leerEnteroValido("Opcion: ", 0, 5);
        switch (op) {
            case 1: insertarHistorial(lista);    break; // Alta de historial al inicio
            case 2: buscarHistorialPorID(lista); break; // Búsqueda por ID
            case 3: mostrarHistoriales(lista);   break; // Listado completo
            case 4: eliminarHistorial(lista);    break; // Baja por ID
            case 5: actualizarDiagnostico(lista);break; // Modificación de campos
        }
    } while (op != 0);
}

// ----------------------------------------------------------------
// void menuReportes(...)
// PROPÓSITO: Mostrar un reporte consolidado en tiempo real de los
// tres módulos del sistema sin modificar ninguna estructura.
// Recibe todos los contenedores como const& (solo lectura).
// Secciones del reporte:
//   1) Cola FIFO  ? cantidad de pacientes, barra de progreso, vista previa de 3 primeros.
//   2) Pila LIFO  ? total de lotes e insumo en la cima actual.
//   3) Lista Enlazada ? total de historiales y último registrado (cabeza).
// ----------------------------------------------------------------
void menuReportes(const ColaPacientes& cola, const PilaSuministros& pila, const ListaHistoriales& lista) {
    encabezadoSeccion("[R]", "REPORTE GENERAL DEL SISTEMA", "Estado en tiempo real");

    lineaDoble(60);
    cout << CYAN << "  RESUMEN EJECUTIVO\n" << RESET;
    lineaDoble(60);

    // ---- SECCIÓN 1: Sala de Triage (Cola FIFO) ----
    cout << "\n  " << BLANCO << "SALA DE TRIAGE (Cola FIFO):\n" << RESET;
    cout << "  Pacientes en espera  : ";
    if (colaVacia(cola)) {
        cout << AMARILLO << "0 [VACIA]\n" << RESET; // Sin pacientes
    } else {
        cout << VERDE << cola.cantidad << RESET << "\n";
        barraProgreso(cola.cantidad, 20); // Barra visual de ocupación

        // Muestra los primeros 3 pacientes de la cola como vista previa
        Paciente* p = cola.frente; // Puntero auxiliar para recorrer sin modificar
        int i = 1;
        while (p != NULL && i <= 3) { // Máximo 3 pacientes en la vista previa
            cout << "    " << AZUL << "#" << i++ << " " << RESET
                 << p->nombre << "  ";
            badgeNivel(p->nivelEmergencia); // Badge de color de gravedad
            cout << "\n";
            p = p->siguiente;
        }
        // Si hay más de 3, informa cuántos quedan sin mostrar
        if (cola.cantidad > 3)
            cout << AZUL << "    ... y " << cola.cantidad - 3 << " mas en fila.\n" << RESET;
    }

    lineaSimple(60);

    // ---- SECCIÓN 2: Almacén de Insumos (Pila LIFO) ----
    cout << "\n  " << BLANCO << "ALMACEN DE INSUMOS (Pila LIFO):\n" << RESET;
    cout << "  Lotes apilados       : ";
    if (pilaVacia(pila)) {
        cout << AMARILLO << "0 [VACIO]\n" << RESET; // Sin suministros
    } else {
        cout << VERDE << pila.cantidad << RESET << "\n";
        // Acceso directo a la cima en O(1) para mostrar el insumo actual
        cout << "  Insumo en la cima     : " << CYAN << pila.cima->nombreInsumo
             << " (Lote: " << pila.cima->idLote << ")" << RESET << "\n";
    }

    lineaSimple(60);

    // ---- SECCIÓN 3: Historiales Clínicos (Lista Enlazada) ----
    cout << "\n  " << BLANCO << "HISTORIALES CLINICOS (Lista Enlazada):\n" << RESET;
    cout << "  Registros totales    : " << VERDE << lista.cantidad << RESET << "\n";
    if (listaVacia(lista)) {
        cout << AMARILLO << "  [Sin registros de atenciones]\n" << RESET;
    } else {
        // La cabeza siempre es el último registrado (inserción al inicio)
        cout << "  Ultimo registrado    : " << CYAN << lista.cabeza->nombrePaciente << RESET << "\n";
    }

    lineaDoble(60);
    pausar();
}


// ================================================================
//  MENÚ PRINCIPAL
//  Punto de entrada de la interfaz de usuario.
//  Muestra el banner del hospital y despacha a los 4 módulos.
//  Bucle do-while garantiza que el menú se repita hasta que
//  el usuario elija "0" para cerrar el sistema.
// ================================================================

// ----------------------------------------------------------------
// void menuPrincipal(ColaPacientes& c, PilaSuministros& p, ListaHistoriales& l)
// PROPÓSITO: Menú raíz del sistema. Recibe las tres estructuras por
// referencia para pasarlas a cada submenú según la elección del usuario.
// Opciones:
//   1 ? menuTriage()       Módulo Cola FIFO
//   2 ? menuSuministros()  Módulo Pila LIFO
//   3 ? menuHistorial()    Módulo Lista Enlazada
//   4 ? menuReportes()     Reporte consolidado
//   0 ? Sale del bucle y retorna a main() para cerrar el sistema
// ----------------------------------------------------------------
void menuPrincipal(ColaPacientes& c, PilaSuministros& p, ListaHistoriales& l) {
    int op;
    do {
        banner(); // Dibuja el banner del hospital en cada vuelta del menú
        cout << MAGENTA
             << "  [1]  Modulo de Triage (Cola de Espera)\n"
             << "  [2]  Modulo de Almacen (Pila de Suministros)\n"
             << "  [3]  Modulo de Historial Clinico (Lista Enlazada)\n"
             << "  [4]  Reporte Consolidado del Sistema\n"
             << "\n  [0]  Cerrar Sistema (Liberar RAM y Salir)\n\n" << RESET;
        lineaSimple(45);
        op = leerEnteroValido("Seleccione un modulo: ", 0, 4); // Valida rango 0-4
        switch (op) {
            case 1: menuTriage(c);         break; // Submenú de la Cola de Triage
            case 2: menuSuministros(p);    break; // Submenú de la Pila de Almacén
            case 3: menuHistorial(l);      break; // Submenú de la Lista de Historiales
            case 4: menuReportes(c, p, l); break; // Reporte general de solo lectura
        }
    } while (op != 0); // Condición de salida: el usuario elige "0"
}


// ================================================================
//  FUNCIÓN PRINCIPAL — main()
//  Punto de entrada del programa en C++.
//  Responsabilidades:
//    1) Declarar los tres contenedores de datos en el stack.
//    2) Inicializarlos con NULL/0 antes de cualquier uso.
//    3) Lanzar el bucle de interfaz con menuPrincipal().
//    4) Al salir, liberar TODA la memoria dinámica del heap.
//    5) Confirmar al usuario que el sistema cerró limpiamente.
//  Retorna 0 al SO indicando ejecución exitosa.
// ================================================================
int main() {

    // ---- 1. Declaración de los contenedores en el Stack (memoria estática) ----
    ColaPacientes    salaEspera;      // Cola FIFO para gestionar la fila de triage
    PilaSuministros  almacenInsumos;  // Pila LIFO para gestionar el inventario de insumos
    ListaHistoriales baseHistoriales; // Lista enlazada para los registros clínicos

    // ---- 2. Inicialización explícita a NULL/0 (seguridad antes de cualquier operación) ----
    inicializarCola(salaEspera);       // frente=NULL, final=NULL, cantidad=0
    inicializarPila(almacenInsumos);   // cima=NULL, cantidad=0
    inicializarLista(baseHistoriales); // cabeza=NULL, cantidad=0

    // ---- 3. Lanzamiento de la interfaz interactiva ----
    menuPrincipal(salaEspera, almacenInsumos, baseHistoriales);
    // Al elegir "0" en el menú, menuPrincipal retorna aquí

    // ---- 4. Cierre visual del sistema ----
    limpiar(); // Limpia la pantalla antes del mensaje de despedida
    cout << "\n";
    lineaDoble();
    cout << AMARILLO;
    centrar("CERRANDO SISTEMA SEGURAMENTE...");
    cout << RESET;

    // ---- 5. Liberación de toda la memoria dinámica del Heap ----
    // ORDEN IMPORTANTE: liberar antes de imprimir el mensaje final
    liberarCola(salaEspera);       // Libera todos los nodos Paciente
    liberarPila(almacenInsumos);   // Libera todos los nodos Suministro
    liberarLista(baseHistoriales); // Libera todos los nodos Historial

    // ---- 6. Confirmación final de cierre limpio ----
    cout << VERDE;
    centrar("Memoria RAM limpia. Todo bajo control. ¡Adios!");
    lineaDoble(); // CORRECCIÓN: era "lineDoble()" ? nombre correcto es "lineaDoble()"
    cout << RESET << "\n";

    return 0; // Retorna 0 al sistema operativo: ejecución exitosa sin errores
}
