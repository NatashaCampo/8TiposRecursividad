#include <iostream>
#include <functional>
using namespace std;

// Función lambda para mostrar matriz 3D
auto mostrar = [](int*** M, const string& nombre, int dim){
    cout << "\nMatriz " << nombre << ":\n";
    for(int z=0; z<dim; z++){
        cout << "Capa " << z+1 << ":\n";
        for(int i=0; i<dim; i++){
            for(int j=0; j<dim; j++)
                cout << M[z][i][j] << "\t";
            cout << endl;
        }
        cout << endl;
    }
};

// Función lambda para reservar memoria y llenar
auto crearMatriz = [](int dim, int factor){
    int*** M = new int**[dim];
    int valor = 1;
    for(int z=0; z<dim; z++){
        M[z] = new int*[dim];
        for(int i=0; i<dim; i++){
            M[z][i] = new int[dim];
            for(int j=0; j<dim; j++){
                M[z][i][j] = valor * factor;
                valor++;
            }
        }
    }
    return M;
};

// Función para liberar memoria
auto liberar = [](int*** M, int dim){
    for(int z=0; z<dim; z++){
        for(int i=0; i<dim; i++)
            delete[] M[z][i];
        delete[] M[z];
    }
    delete[] M;
};

int main() {
    int dim = 3;
    int*** A = crearMatriz(dim, 1);
    int*** B = crearMatriz(dim, 2);
    int*** C = crearMatriz(dim, 0);

    function<void(int,int)> f1, f2;

    f1 = [&](int z, int i){
        if(z == dim) return;
        if(i == dim){
            f2(z+1, 0);
            return;
        }
        C[z][i][i] = A[z][i][i] + B[z][i][i];
        f2(z, i+1);
    };

    f2 = [&](int z, int i){
        if(z == dim) return;
        if(i == dim){
            f1(z+1, 0);
            return;
        }
        C[z][i][i] = A[z][i][i] + B[z][i][i];
        f1(z, i+1);
    };

    f1(0,0);

    mostrar(A,"A",dim);
    mostrar(B,"B",dim);
    mostrar(C,"C (Indirecta)",dim);

    liberar(A,dim); liberar(B,dim); liberar(C,dim);
}
