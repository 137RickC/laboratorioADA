#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int n;
vector<int> col;    
int soluciones = 0;
long long nodos = 0;  // contador de nodos cada que llamada a backtrack

bool esSegura(int fila, int columna) {
    for (int f = 0; f < fila; f++) {
        if (col[f] == columna) return false;
        if (abs(col[f] - columna) == abs(f - fila)) return false;
    }
    return true;
}

void backtrack(int fila) {
    nodos++;            // se cuenta el nodo
    if (fila == n) {
        soluciones++;
        return;
    }
    for (int c = 0; c < n; c++) {
        if (esSegura(fila, c)) {
            col[fila] = c;
            backtrack(fila + 1);
        }
    }
}

int main() {
    int tamanos[] = { 6, 10 };                  
    for (int t : tamanos) {
        n = t;
        col.assign(n, -1);
        soluciones = 0;
        nodos = 0;
        backtrack(0);

        long long combinaciones = 1;        // n^n combinaciones sin poda
        for (int k = 0; k < n; k++) combinaciones *= n;

        cout << n << "-Reinas: " << soluciones << " soluciones, " << nodos
            << " nodos explorados (sin poda serian " << combinaciones << ")" << endl;
    }
    return 0;
}