#include <iostream>
#include <vector>
using namespace std;

// ==========================================
// 1. PRÁCTICA: Recursividad básica
// ==========================================

long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int suma(const int a[], int n) {
    if (n <= 0) return 0;
    return a[n - 1] + suma(a, n - 1);
}

// ==========================================
// 2. PRÁCTICA: Búsqueda binaria iterativa
// ==========================================

int busquedaBinaria(const int a[], int n, int objetivo) {
    int izq = 0;
    int der = n - 1;

    while (izq <= der) {
        int medio = izq + (der - izq) / 2;

        if (a[medio] == objetivo) return medio;
        else if (a[medio] < objetivo) izq = medio + 1;
        else der = medio - 1;
    }
    return -1;
}

// ==========================================
// 3. RETO: Búsqueda binaria recursiva (sin while)
// ==========================================

int busquedaBinariaRec(const int a[], int izq, int der, int objetivo) {
    if (izq > der) return -1;

    int medio = izq + (der - izq) / 2;

    if (a[medio] == objetivo) return medio;
    else if (a[medio] < objetivo) return busquedaBinariaRec(a, medio + 1, der, objetivo);
    else return busquedaBinariaRec(a, izq, medio - 1, objetivo);
}

// ==========================================
// 4. AVANCE DEL PROYECTO (Ejemplo integrado)
// ==========================================

// Función recursiva: suma los valores de una lista de eventos
double sumarEventosRec(const vector<double>& eventos, int n) {
    if (n <= 0) return 0.0;
    return eventos[n - 1] + sumarEventosRec(eventos, n - 1);
}

// Búsqueda binaria: busca un valor en una tabla de calibración ordenada
int buscarCalibracion(const vector<double>& tabla, double objetivo) {
    int izq = 0;
    int der = static_cast<int>(tabla.size()) - 1;

    while (izq <= der) {
        int medio = izq + (der - izq) / 2;

        if (tabla[medio] == objetivo) return medio;
        else if (tabla[medio] < objetivo) izq = medio + 1;
        else der = medio - 1;
    }
    return -1;
}

// ==========================================
// PROGRAMA PRINCIPAL (Pruebas)
// ==========================================

int main() {
    // --- Pruebas de la práctica ---
    int arreglo[] = {3, 7, 12, 18, 25, 31, 42};
    int n = 7;

    cout << "=== PRACTICA ===" << endl;
    cout << "Factorial(5): " << factorial(5) << endl;
    cout << "Suma arreglo: " << suma(arreglo, n) << endl;
    cout << "Busqueda binaria (25): indice " << busquedaBinaria(arreglo, n, 25) << endl;
    cout << "Busqueda recursiva (25): indice " << busquedaBinariaRec(arreglo, 0, n - 1, 25) << endl;

    // --- Pruebas del avance de proyecto ---
    vector<double> eventos = {10.5, 20.0, 15.5, 30.0};
    vector<double> tablaCalibracion = {0.5, 1.0, 1.5, 2.0, 2.5, 3.0};

    cout << "\n=== PROYECTO ===" << endl;
    cout << "Total eventos (recursivo): " << sumarEventosRec(eventos, eventos.size()) << endl;
    cout << "Calibracion 2.0 en indice: " << buscarCalibracion(tablaCalibracion, 2.0) << endl;

    return 0;
}
