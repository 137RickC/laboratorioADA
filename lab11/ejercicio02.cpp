#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int n;
vector<int> col;          
long long nodos = 0;

bool esSegura(int fila, int columna) {
    for (int f = 0; f < fila; f++) {
        if (col[f] == columna) return false;
        if (abs(col[f] - columna) == abs(f - fila)) return false;
    }
    return true;
}

// devuelve true en cuanto encuentra una solucion, para cortar la busqueda
bool backtrack(int fila) {
    nodos++;
    if (fila == n) return true;      //solucion encontrada
    for (int c = 0; c < n; c++) {
        if (esSegura(fila, c)) {
            col[fila] = c;
            if (backtrack(fila + 1)) return true;  
        }
    }
    return false;
}

int main() {
    n = 8;
    col.assign(n, -1);

    if (backtrack(0)) {
        cout << "Primera solucion (columna de cada fila): ";
        for (int f = 0; f < n; f++) cout << col[f] << " ";
        cout << endl << endl;

        for (int f = 0; f < n; f++) {            
            for (int c = 0; c < n; c++) cout << (col[f] == c ? "Q " : ". ");
            cout << endl;
        }
    }
    cout << "\nNodos explorados hasta la primera solucion: " << nodos << endl;
    cout << "Nodos para contar las 92 soluciones: 2057" << endl;
    return 0;
}