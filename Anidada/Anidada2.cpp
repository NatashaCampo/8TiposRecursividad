#include <iostream>
#include <functional>
using namespace std;

// Función para crear una matriz dinámica
int** crearMatriz(int filas, int columnas) {
    int** M = new int*[filas];
    for (int i = 0; i < filas; i++)
        M[i] = new int[columnas];
    return M;
}

// Liberar memoria
void liberar(int** M, int filas) {
    for (int i = 0; i < filas; i++)
        delete[] M[i];
    delete[] M;
}

// Mostrar matriz
auto mostrar = [](int** M, int filas, int columnas, const string& nombre) {
    cout << "\nMatriz " << nombre << ":\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++)
            cout << M[i][j] << "\t";
        cout << "\n";
    }
};

// Validar entrada de número entero
int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor)
            break;
        cout << "Entrada inválida. Intenta de nuevo.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return valor;
}

// Programa principal
int main() {
    int filas, columnas;

    cout << "=== SUMA DE MATRICES CON RECURSIVIDAD ANIDADA ===\n";
    filas = leerEntero("Ingrese número de filas: ");
    columnas = leerEntero("Ingrese número de columnas: ");

    if (filas <= 0 || columnas <= 0) {
        cout << "Dimensiones inválidas.\n";
        return 1;
    }

    int** A = crearMatriz(filas, columnas);
    int** B = crearMatriz(filas, columnas);
    int** C = crearMatriz(filas, columnas);

    // Ingreso de matrices
    cout << "\n--- Ingreso de Matriz A ---\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            A[i][j] = leerEntero("A[" + to_string(i) + "][" + to_string(j) + "]: ");
        }
    }

    cout << "\n--- Ingreso de Matriz B ---\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            B[i][j] = leerEntero("B[" + to_string(i) + "][" + to_string(j) + "]: ");
        }
    }

    // 🔹 Recursividad anidada (lambda)
    function<void(int,int)> sumar;
    sumar = [&](int i, int j) {
        if (i == filas) return;
        if (j == columnas) {
            // Llamada recursiva anidada: se invoca dentro de otra llamada
            sumar(i + 1, 0);
            return;
        }
        // Operación: suma de elementos
        C[i][j] = A[i][j] + B[i][j];

        // Llamada recursiva dentro de otra recursión (anidada)
        sumar(i, j + 1);
    };

    // Llamar función principal
    sumar(0, 0);

    // Mostrar matrices
    mostrar(A, filas, columnas, "A");
    mostrar(B, filas, columnas, "B");
    mostrar(C, filas, columnas, "C = A + B");

    // Liberar memoria
    liberar(A, filas);
    liberar(B, filas);
    liberar(C, filas);

    cout << "\n✅ Operación completada exitosamente.\n";

    return 0;
}


    
