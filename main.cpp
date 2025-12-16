#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_USUARIOS = 100;
const int MAX_DIAS = 100;
const int MAX_IPS = 100;

/* Estructura para contar días */
struct Dia {
    string fecha;
    int cantidad;
};

/* Estructura para contar IPs */
struct IP {
    string direccion;
    int cantidad;
};

/* Estructura usuario */
struct Usuario {
    string nombre;

    int totalEventos;
    int loginOk;
    int loginFail;

    Dia dias[MAX_DIAS];
    int numDias;

    IP ips[MAX_IPS];
    int numIPs;

    bool intrusion;

    string ultimoDiaFail;
    int fallosConsecutivos;
};

Usuario usuarios[MAX_USUARIOS];
int numUsuarios = 0;

/* Buscar usuario */
int buscarUsuario(string nombre) {
    for (int i = 0; i < numUsuarios; i++) {
        if (usuarios[i].nombre == nombre)
            return i;
    }
    return -1;
}

/* Agregar o contar día */
void contarDia(Usuario &u, string fecha) {
    for (int i = 0; i < u.numDias; i++) {
        if (u.dias[i].fecha == fecha) {
            u.dias[i].cantidad++;
            return;
        }
    }
    u.dias[u.numDias].fecha = fecha;
    u.dias[u.numDias].cantidad = 1;
    u.numDias++;
}

/* Agregar o contar IP */
void contarIP(Usuario &u, string ip) {
    for (int i = 0; i < u.numIPs; i++) {
        if (u.ips[i].direccion == ip) {
            u.ips[i].cantidad++;
            return;
        }
    }
    u.ips[u.numIPs].direccion = ip;
    u.ips[u.numIPs].cantidad = 1;
    u.numIPs++;
}

int main() {
    ifstream archivo("accesos.log");

    /* a) Validar apertura */
    if (!archivo.is_open()) {
        cout << "Error: No se pudo abrir accesos.log" << endl;
        return 1;
    }

    string linea;

    while (getline(archivo, linea)) {

        /* Separar campos manualmente */
        int p1 = linea.find(';');
        int p2 = linea.find(';', p1 + 1);
        int p3 = linea.find(';', p2 + 1);

        string nombre = linea.substr(0, p1);
        string fechaHora = linea.substr(p1 + 1, p2 - p1 - 1);
        string ip = linea.substr(p2 + 1, p3 - p2 - 1);
        string evento = linea.substr(p3 + 1);

        string fecha = fechaHora.substr(0, 10); // AAAA-MM-DD

        /* Buscar o crear usuario */
        int idx = buscarUsuario(nombre);
        if (idx == -1) {
            idx = numUsuarios;
            usuarios[idx].nombre = nombre;
            usuarios[idx].totalEventos = 0;
            usuarios[idx].loginOk = 0;
            usuarios[idx].loginFail = 0;
            usuarios[idx].numDias = 0;
            usuarios[idx].numIPs = 0;
            usuarios[idx].intrusion = false;
            usuarios[idx].fallosConsecutivos = 0;
            usuarios[idx].ultimoDiaFail = "";
            numUsuarios++;
        }

        Usuario &u = usuarios[idx];

        u.totalEventos++;
        contarDia(u, fecha);
        contarIP(u, ip);

        if (evento == "LOGIN_OK") {
            u.loginOk++;
            u.fallosConsecutivos = 0;
        }
        else if (evento == "LOGIN_FAIL") {
            u.loginFail++;

            if (u.ultimoDiaFail == fecha) {
                u.fallosConsecutivos++;
            } else {
                u.ultimoDiaFail = fecha;
                u.fallosConsecutivos = 1;
            }

            if (u.fallosConsecutivos >= 3) {
                u.intrusion = true;
            }
        }
    }

    archivo.close();

    /* Ordenar usuarios por total de eventos (descendente) */
    for (int i = 0; i < numUsuarios - 1; i++) {
        for (int j = i + 1; j < numUsuarios; j++) {
            if (usuarios[j].totalEventos > usuarios[i].totalEventos) {
                Usuario temp = usuarios[i];
                usuarios[i] = usuarios[j];
                usuarios[j] = temp;
            }
        }
    }

    /* Crear reporte */
    ofstream reporte("reporte_usuarios.txt");

    for (int i = 0; i < numUsuarios; i++) {
        Usuario &u = usuarios[i];

        /* Día más activo */
        string diaMasActivo;
        int maxDia = 0;
        for (int d = 0; d < u.numDias; d++) {
            if (u.dias[d].cantidad > maxDia) {
                maxDia = u.dias[d].cantidad;
                diaMasActivo = u.dias[d].fecha;
            }
        }

        /* IP más usada */
        string ipMasUsada;
        int maxIP = 0;
        for (int k = 0; k < u.numIPs; k++) {
            if (u.ips[k].cantidad > maxIP) {
                maxIP = u.ips[k].cantidad;
                ipMasUsada = u.ips[k].direccion;
            }
        }

        /* Formato exacto */
        reporte << "USUARIO: " << u.nombre << endl;
        reporte << "Eventos totales: " << u.totalEventos << endl;
        reporte << "Login exitosos: " << u.loginOk << endl;
        reporte << "Login fallidos: " << u.loginFail << endl;
        reporte << "Dia mas activo: " << diaMasActivo << endl;
        reporte << "IP mas usada: " << ipMasUsada << endl;
        reporte << "Intrusion detectada: " << (u.intrusion ? "SI" : "NO") << endl;
        reporte << endl;
    }

    reporte.close();

    cout << "Reporte generado correctamente." << endl;

    return 0;
}
