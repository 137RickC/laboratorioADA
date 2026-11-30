#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;

struct Item { 
    int peso, valor; 
    double razon; 
};

int n, capacidad;
vector<Item> items;
int mejor = 0;
long long nodos = 0;

double cota(int i, int pesoActual, int valorActual) {
    if (pesoActual > capacidad) return 0;
    double b = valorActual;
    int pesoRestante = capacidad - pesoActual;
    int j = i;
    while (j < n && items[j].peso <= pesoRestante) {
        pesoRestante -= items[j].peso;
        b += items[j].valor;
        j++;
    }
    if (j < n) b += pesoRestante * items[j].razon;
    return b;
}

// Branch and Bound del ejercicio resuelto
void ramificar(int i, int pesoActual, int valorActual) {
    nodos++;
    if (pesoActual > capacidad) return;
    if (valorActual > mejor) mejor = valorActual;
    if (i == n) return;
    if (cota(i, pesoActual, valorActual) <= mejor) return;   // poda

    ramificar(i + 1, pesoActual + items[i].peso, valorActual + items[i].valor);
    ramificar(i + 1, pesoActual, valorActual);
}

void ramificarSinCota(int i, int pesoActual, int valorActual) {
    nodos++;
    if (i == n) {     // solo al final se revisa si cabe
        if (pesoActual <= capacidad && valorActual > mejor) mejor = valorActual;
        return;
    }
    ramificarSinCota(i + 1, pesoActual + items[i].peso, valorActual + items[i].valor);
    ramificarSinCota(i + 1, pesoActual, valorActual);
}

int main() {
    vector<int> pesos   = { 12, 3, 2, 13, 6, 5, 5, 4, 13, 3, 12, 13 };
    vector<int> valores = { 22, 7, 23, 18, 6, 5, 7, 11, 12, 21, 24, 5 };
    n = pesos.size();
    capacidad = 45;
    for (int i = 0; i < n; i++)
        items.push_back({ pesos[i], valores[i], (double)valores[i] / pesos[i] });
    sort(items.begin(), items.end(), [](Item a, Item b) { return a.razon > b.razon; });

    int repeticiones = 1000;                       // se repite para que el tiempo sea medible

    // Backtracking sin cota 
    auto t0 = chrono::high_resolution_clock::now();
    for (int r = 0; r < repeticiones; r++) { mejor = 0; nodos = 0; ramificarSinCota(0, 0, 0); }
    auto t1 = chrono::high_resolution_clock::now();
    double usSin = chrono::duration<double, micro>(t1 - t0).count() / repeticiones;
    cout << "Sin cota:        valor = " << mejor << ", nodos = " << nodos
        << ", tiempo = " << usSin << " microsegundos" << endl;

    //Branch and Bound 
    t0 = chrono::high_resolution_clock::now();
    for (int r = 0; r < repeticiones; r++) { mejor = 0; nodos = 0; ramificar(0, 0, 0); }
    t1 = chrono::high_resolution_clock::now();
    double usBB = chrono::duration<double, micro>(t1 - t0).count() / repeticiones;
    cout << "Branch and Bound: valor = " << mejor << ", nodos = " << nodos
        << ", tiempo = " << usBB << " microsegundos" << endl;

    cout << "\nBranch and Bound fue " << usSin / usBB << " veces mas rapido" << endl;
    return 0;
}