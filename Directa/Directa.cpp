#include <iostream>
#include <functional>
using namespace std;

class Memoria {
public:
    int** crear(int filas, int columnas) {
        int** M = new int*[filas];
        for (int i = 0; i < filas; i++)
            M[i] = new int[columnas];
        return M;
    }
};

class Matriz {
public:
    static void ingresar(int** M, int filas, int columnas) {
        function<void(int, int)> lambda;
        lambda = [&](int i, int j) {
            if (i == filas) return;
            if (j == columnas) { lambda(i + 1, 0); return; }
            cout << "Elemento [" << i << "][" << j << "]: ";
            cin >> M[i][j];
            lambda(i, j + 1);
        };
        lambda(0, 0);
    }

    static void mostrar(int** M, int filas, int columnas) {
        function<void(int,int)> lambda;
        lambda = [&](int i,int j){
            if(i==filas) return;
            if(j==columnas){ cout<<endl; lambda(i+1,0); return;}
            cout<<M[i][j]<<"\t";
            lambda(i,j+1);
        };
        lambda(0,0);
    }

    static void sumar(int** A,int** B,int** C,int filas,int columnas){
        function<void(int,int)> lambda;
        lambda = [&](int i,int j){
            if(i==filas) return;
            if(j==columnas){ lambda(i+1,0); return;}
            C[i][j]=A[i][j]+B[i][j];
            lambda(i,j+1);
        };
        lambda(0,0);
    }
};

int main(){
    int filas,columnas;
    cout<<"Ingrese filas: "; cin>>filas;
    cout<<"Ingrese columnas: "; cin>>columnas;

    Memoria mem;
    int **A=mem.crear(filas,columnas);
    int **B=mem.crear(filas,columnas);
    int **C=mem.crear(filas,columnas);

    cout<<"\n--- Matriz A ---\n"; Matriz::ingresar(A,filas,columnas);
    cout<<"\n--- Matriz B ---\n"; Matriz::ingresar(B,filas,columnas);

    cout<<"\nMatriz A:\n"; Matriz::mostrar(A,filas,columnas);
    cout<<"\nMatriz B:\n"; Matriz::mostrar(B,filas,columnas);

    Matriz::sumar(A,B,C,filas,columnas);
    cout<<"\nMatriz Suma (A+B):\n"; Matriz::mostrar(C,filas,columnas);

    // Liberar memoria
    for(int i=0;i<filas;i++){ delete[] A[i]; delete[] B[i]; delete[] C[i]; }
    delete[] A; delete[] B; delete[] C;
}
