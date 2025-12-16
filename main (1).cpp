#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    int N, M;

    cout << "Ingrese numero de estudiantes: ";
    cin >> N;
    cout << "Ingrese numero de tecnologias: ";
    cin >> M;

    // Matriz dinamica N x M
    int** puntajes = new int*[N];
    for (int i = 0; i < N; i++) {
        puntajes[i] = new int[M];
    }

    // Lectura de datos
    for (int i = 0; i < N; i++) {
        cout << "\nIngrese puntajes del estudiante " << i + 1 << ":\n";
        for (int j = 0; j < M; j++) {
            cin >> puntajes[i][j];
        }
    }

    // Arreglo dinamico de promedios
    double* promedio = new double[N];

    for (int i = 0; i < N; i++) {
        int suma = 0;
        for (int j = 0; j < M; j++) {
            suma += puntajes[i][j];
        }
        promedio[i] = static_cast<double>(suma) / M;
    }

    // Matriz de similitud
    double** sim = new double*[N];
    for (int i = 0; i < N; i++) {
        sim[i] = new double[N];
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                sim[i][j] = 1.0;
            } else {
                sim[i][j] = 1.0 - fabs(promedio[i] - promedio[j]) / 4.0;
            }
        }
    }

    // Mostrar promedios
    cout << "\nPromedios:\n";
    for (int i = 0; i < N; i++) {
        cout << "Estudiante " << i + 1 << ": "
             << fixed << setprecision(2) << promedio[i] << endl;
    }

    // Mostrar matriz de similitud
    cout << "\nMatriz de similitud:\n    ";
    for (int i = 0; i < N; i++) {
        cout << "E" << i + 1 << "      ";
    }
    cout << endl;

    for (int i = 0; i < N; i++) {
        cout << "E" << i + 1 << "  ";
        for (int j = 0; j < N; j++) {
            cout << fixed << setprecision(2) << sim[i][j] << "    ";
        }
        cout << endl;
    }

    // Buscar el par mas similar (i != j)
    double maxSim = -1.0;
    int estA = 0, estB = 0;

    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (sim[i][j] > maxSim) {
                maxSim = sim[i][j];
                estA = i;
                estB = j;
            }
        }
    }

    cout << "\nLos estudiantes mas similares: "
         << estA + 1 << " y " << estB + 1
         << " (similitud = " << fixed << setprecision(2)
         << maxSim << ")\n";

    // Liberar memoria
    for (int i = 0; i < N; i++) {
        delete[] puntajes[i];
        delete[] sim[i];
    }
    delete[] puntajes;
    delete[] sim;
    delete[] promedio;

    return 0;
}

