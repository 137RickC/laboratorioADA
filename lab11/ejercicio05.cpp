#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, objetivo;
vector<int> numeros;
vector<int> restante;
vector<int> elegidos;  // numeros que forman la solucion
long long nodos = 0;
bool usarPoda;

// Misma estructura que ramificar() de la mochila: incluir o excluir cada numero
bool buscar(int i, int suma) {
    nodos++;
    if (suma == objetivo) return true;      // solucion encontrada
    if (i == n) return false;
    if (usarPoda) {
        if (suma > objetivo) return false;               
        if (suma + restante[i] < objetivo) return false; 
    }

    elegidos.push_back(numeros[i]);       // incluir
    if (buscar(i + 1, suma + numeros[i])) return true;
    elegidos.pop_back();       // retroceder

    return buscar(i + 1, suma);     // excluir
}

void resolver(vector<int> conjunto, int obj, bool poda) {
    numeros = conjunto;
    n = numeros.size();
    objetivo = obj;
    usarPoda = poda;
    sort(numeros.begin(), numeros.end(), greater<int>());  // primero los grandes

    restante.assign(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) restante[i] = restante[i + 1] + numeros[i];

    elegidos.clear();
    nodos = 0;
    bool existe = buscar(0, 0);

    cout << "  Objetivo " << obj << (poda ? " (con poda): " : " (sin poda): ");
    if (existe) {
        cout << "SI existe -> { ";
        for (int x : elegidos) cout << x << " ";
        cout << "}";
    } else {
        cout << "NO existe";
    }
    cout << ", nodos explorados = " << nodos << endl;
}

int main() {
    vector<int> conjunto = { 3, 34, 4, 12, 5, 2, 27, 15, 8, 21, 9, 30 };
    cout << "Conjunto: { 3 34 4 12 5 2 27 15 8 21 9 30 }" << endl;

    int objetivos[] = { 53, 101, 169 };
    for (int obj : objetivos) {
        resolver(conjunto, obj, false);
        resolver(conjunto, obj, true);
    }
    return 0;
}