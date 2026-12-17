#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
using namespace std;

const char* ARCH_TXT = "clima.txt";
const char* ARCH_CSV = "clima.csv";
const char* ARCH_BIN = "clima.dat";
const char* ARCH_RESPALDO = "clima_respaldo.txt";

struct Registro {
    char   fecha[11];
    char   ciudad[21];
    double temperatura;
    int    humedad;
    double precipitacion;
};

void limpiarEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void salirSiFinDeEntrada() {
    if (cin.eof()) {
        cout << "\nFin de la entrada. Hasta luego.\n";
        exit(0);
    }
}

double pedirDouble(const string& mensaje) {
    double x;
    cout << mensaje;
    while (!(cin >> x)) {
        salirSiFinDeEntrada();
        limpiarEntrada();
        cout << "  Valor no valido. " << mensaje;
    }
    return x;
}

int pedirInt(const string& mensaje) {
    int x;
    cout << mensaje;
    while (!(cin >> x)) {
        salirSiFinDeEntrada();
        limpiarEntrada();
        cout << "  Valor no valido. " << mensaje;
    }
    return x;
}

bool fechaValida(const string& f) {
    if (f.size() != 10 || f[4] != '-' || f[7] != '-') return false;
    for (size_t i = 0; i < f.size(); i++) {
        if (i == 4 || i == 7) continue;
        if (f[i] < '0' || f[i] > '9') return false;
    }
    int mes = stoi(f.substr(5, 2));
    int dia = stoi(f.substr(8, 2));
    return mes >= 1 && mes <= 12 && dia >= 1 && dia <= 31;
}

istream& leerRegistro(istream& in, Registro& r) {
    return in >> setw(sizeof(r.fecha))  >> r.fecha
              >> setw(sizeof(r.ciudad)) >> r.ciudad
              >> r.temperatura >> r.humedad >> r.precipitacion;
}

void escribirRegistro(ostream& out, const Registro& r) {
    out << r.fecha << ' ' << r.ciudad << ' '
        << fixed << setprecision(1) << r.temperatura << ' '
        << r.humedad << ' '
        << r.precipitacion << '\n';
}

void mostrarRegistro(const Registro& r) {
    cout << fixed << setprecision(1)
         << "  Fecha:         " << r.fecha << '\n'
         << "  Ciudad:        " << r.ciudad << '\n'
         << "  Temperatura:   " << r.temperatura << " C\n"
         << "  Humedad:       " << r.humedad << " %\n"
         << "  Precipitacion: " << r.precipitacion << " mm\n";
}

bool existeFecha(const string& f) {
    ifstream archivo(ARCH_TXT);
    if (!archivo) return false;
    Registro r;
    while (leerRegistro(archivo, r)) {
        if (f == r.fecha) return true;
    }
    return false;
}

void agregarRegistro() {
    Registro r;
    string texto;

    cout << "Fecha (AAAA-MM-DD): ";
    cin >> texto;
    salirSiFinDeEntrada();
    if (!fechaValida(texto)) {
        cout << "  Fecha no valida. Use el formato AAAA-MM-DD.\n";
        return;
    }
    if (existeFecha(texto)) {
        cout << "  Ya existe un registro para esa fecha. No se agrego.\n";
        return;
    }
    strncpy(r.fecha, texto.c_str(), sizeof(r.fecha) - 1);
    r.fecha[sizeof(r.fecha) - 1] = '\0';

    cout << "Ciudad (una palabra, ej. Puno): ";
    cin >> texto;
    salirSiFinDeEntrada();
    strncpy(r.ciudad, texto.c_str(), sizeof(r.ciudad) - 1);
    r.ciudad[sizeof(r.ciudad) - 1] = '\0';

    r.temperatura = pedirDouble("Temperatura minima (C): ");
    do {
        r.humedad = pedirInt("Humedad (0-100 %): ");
    } while (r.humedad < 0 || r.humedad > 100);
    do {
        r.precipitacion = pedirDouble("Precipitacion (mm, 0 si no llovio): ");
    } while (r.precipitacion < 0);

    ofstream archivo(ARCH_TXT, ios::app);
    if (!archivo) {
        cout << "  ERROR: no se pudo abrir " << ARCH_TXT << " para escribir.\n";
        return;
    }
    escribirRegistro(archivo, r);
    archivo.close();
    cout << "  Registro agregado a " << ARCH_TXT << ".\n";
}

void mostrarHistorial() {
    ifstream archivo(ARCH_TXT);
    if (!archivo) {
        cout << "  No se pudo abrir " << ARCH_TXT
             << ". Verifique que este en la misma carpeta que el .exe\n"
             << "  o agregue un registro con la opcion 1.\n";
        return;
    }
    string linea;
    int n = 0;
    cout << "  N   fecha      ciudad temp(C) hum(%) prec(mm)\n";
    cout << "  --- ---------- ------ ------- ------ --------\n";
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        cout << "  " << setw(3) << ++n << ' ' << linea << '\n';
    }
    archivo.close();
    cout << "  Total: " << n << " registros.\n";
}

void estadisticas() {
    ifstream archivo(ARCH_TXT);
    if (!archivo) {
        cout << "  No se pudo abrir " << ARCH_TXT << ".\n";
        return;
    }
    Registro r;
    int n = 0;
    double suma = 0, maxT = 0, minT = 0;
    string fechaMax, fechaMin;

    while (leerRegistro(archivo, r)) {
        if (n == 0 || r.temperatura > maxT) { maxT = r.temperatura; fechaMax = r.fecha; }
        if (n == 0 || r.temperatura < minT) { minT = r.temperatura; fechaMin = r.fecha; }
        suma += r.temperatura;
        n++;
    }
    if (n == 0) {
        cout << "  El archivo no tiene registros.\n";
        return;
    }
    double promedio = suma / n;
    cout << fixed << setprecision(2)
         << "  Registros leidos:        " << n << '\n'
         << "  Temperatura promedio:    " << promedio << " C\n"
         << "  Temperatura maxima:      " << maxT << " C (" << fechaMax << ")\n"
         << "  Temperatura minima:      " << minT << " C (" << fechaMin << ")\n";

    archivo.clear();
    archivo.seekg(0);
    int sobrePromedio = 0;
    while (leerRegistro(archivo, r)) {
        if (r.temperatura > promedio) sobrePromedio++;
    }
    cout << "  Dias sobre el promedio:  " << sobrePromedio << '\n';
    archivo.close();
}

void buscarFecha() {
    string f;
    cout << "Fecha a buscar (AAAA-MM-DD): ";
    cin >> f;
    salirSiFinDeEntrada();

    ifstream archivo(ARCH_TXT);
    if (!archivo) {
        cout << "  No se pudo abrir " << ARCH_TXT << ".\n";
        return;
    }
    Registro r;
    while (leerRegistro(archivo, r)) {
        if (f == r.fecha) {
            cout << "  Registro encontrado:\n";
            mostrarRegistro(r);
            return;
        }
    }
    cout << "  No hay registro para " << f << ".\n";
}

void filtrar() {
    cout << "  1) Dias con lluvia   (precipitacion > 0)  -> lluvia.txt\n"
         << "  2) Dias con helada   (temperatura <= 0)   -> heladas.txt\n";
    int op = pedirInt("Opcion: ");
    if (op != 1 && op != 2) {
        cout << "  Opcion no valida.\n";
        return;
    }
    const char* destino = (op == 1) ? "lluvia.txt" : "heladas.txt";

    ifstream entrada(ARCH_TXT);
    if (!entrada) {
        cout << "  No se pudo abrir " << ARCH_TXT << ".\n";
        return;
    }
    ofstream salida(destino);
    if (!salida) {
        cout << "  No se pudo crear " << destino << ".\n";
        return;
    }
    Registro r;
    int n = 0;
    while (leerRegistro(entrada, r)) {
        bool cumple = (op == 1) ? (r.precipitacion > 0) : (r.temperatura <= 0);
        if (cumple) {
            escribirRegistro(salida, r);
            n++;
        }
    }
    entrada.close();
    salida.close();
    cout << "  " << n << " dias guardados en " << destino << ".\n";
}

void exportarCSV() {
    ifstream entrada(ARCH_TXT);
    if (!entrada) {
        cout << "  No se pudo abrir " << ARCH_TXT << ".\n";
        return;
    }
    ofstream salida(ARCH_CSV);
    if (!salida) {
        cout << "  No se pudo crear " << ARCH_CSV << ".\n";
        return;
    }
    salida << "fecha,ciudad,temperatura,humedad,precipitacion\n";
    salida << fixed << setprecision(1);
    Registro r;
    int n = 0;
    while (leerRegistro(entrada, r)) {
        salida << r.fecha << ',' << r.ciudad << ',' << r.temperatura << ','
               << r.humedad << ',' << r.precipitacion << '\n';
        n++;
    }
    entrada.close();
    salida.close();
    cout << "  " << n << " filas exportadas a " << ARCH_CSV
         << " (abrir con Excel).\n";
}

void crearBinario() {
    ifstream entrada(ARCH_TXT);
    if (!entrada) {
        cout << "  No se pudo abrir " << ARCH_TXT << ".\n";
        return;
    }
    ofstream salida(ARCH_BIN, ios::binary);
    if (!salida) {
        cout << "  No se pudo crear " << ARCH_BIN << ".\n";
        return;
    }
    Registro r;
    int n = 0;
    while (leerRegistro(entrada, r)) {
        salida.write(reinterpret_cast<const char*>(&r), sizeof(Registro));
        n++;
    }
    entrada.close();
    salida.close();
    cout << "  " << n << " registros guardados en " << ARCH_BIN << ".\n"
         << "  Cada registro ocupa " << sizeof(Registro) << " bytes.\n"
         << "  Tamano esperado del archivo: " << n * sizeof(Registro)
         << " bytes.\n";
}

void leerRegistroBinario() {
    ifstream archivo(ARCH_BIN, ios::binary);
    if (!archivo) {
        cout << "  No se pudo abrir " << ARCH_BIN
             << ". Use primero la opcion 7.\n";
        return;
    }
    archivo.seekg(0, ios::end);
    streamoff tamano = archivo.tellg();
    int total = static_cast<int>(tamano / static_cast<streamoff>(sizeof(Registro)));
    if (total == 0) {
        cout << "  El archivo binario esta vacio.\n";
        return;
    }
    cout << "  El archivo tiene " << total << " registros.\n";
    int n = pedirInt("Numero de registro a leer (1.." + to_string(total) + "): ");
    if (n < 1 || n > total) {
        cout << "  Numero fuera de rango.\n";
        return;
    }
    streamoff posicion = static_cast<streamoff>(n - 1) *
                         static_cast<streamoff>(sizeof(Registro));
    archivo.seekg(posicion);
    Registro r;
    if (archivo.read(reinterpret_cast<char*>(&r), sizeof(Registro))) {
        cout << "  (salto directo al byte " << posicion << ")\n";
        mostrarRegistro(r);
    } else {
        cout << "  Error al leer el registro.\n";
    }
    archivo.close();
}

void respaldar() {
    ifstream origen(ARCH_TXT, ios::binary);
    if (!origen) {
        cout << "  No se pudo abrir " << ARCH_TXT << ".\n";
        return;
    }
    ofstream destino(ARCH_RESPALDO, ios::binary);
    if (!destino) {
        cout << "  No se pudo crear " << ARCH_RESPALDO << ".\n";
        return;
    }
    char c;
    long copiados = 0;
    while (origen.get(c)) {
        destino.put(c);
        copiados++;
    }
    origen.close();
    destino.close();
    cout << "  Respaldo creado: " << ARCH_RESPALDO << " (" << copiados
         << " caracteres).\n";
}

void mostrarMenu() {
    cout << "\n=========== REGISTRO METEOROLOGICO - PUNO ===========\n"
         << " 1. Agregar registro            (ofstream + ios::app)\n"
         << " 2. Mostrar historial           (ifstream + getline)\n"
         << " 3. Estadisticas de temperatura (>> y seekg)\n"
         << " 4. Buscar por fecha\n"
         << " 5. Filtrar lluvia / helada     (entrada -> filtro -> salida)\n"
         << " 6. Exportar a CSV (Excel)\n"
         << " 7. Crear archivo binario       (registros de tamano fijo)\n"
         << " 8. Leer registro n del binario (acceso directo, seekg)\n"
         << " 9. Respaldar clima.txt         (get / put)\n"
         << " 0. Salir\n"
         << "=====================================================\n";
}

int main() {
    int opcion;
    do {
        mostrarMenu();
        opcion = pedirInt("Opcion: ");
        cout << '\n';
        switch (opcion) {
            case 1: agregarRegistro();      break;
            case 2: mostrarHistorial();     break;
            case 3: estadisticas();         break;
            case 4: buscarFecha();          break;
            case 5: filtrar();              break;
            case 6: exportarCSV();          break;
            case 7: crearBinario();         break;
            case 8: leerRegistroBinario();  break;
            case 9: respaldar();            break;
            case 0: cout << "Hasta luego.\n"; break;
            default: cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);
    return 0;
}
