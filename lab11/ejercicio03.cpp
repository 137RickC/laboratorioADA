#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

struct Item { 
    int peso, valor; 
    double razon; 
};

int n, capacidad;
vector<Item> items;
int mejor = 0;
long long nodos = 0;  // contador de nodos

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

void ramificar(int i, int pesoActual, int valorActual) {
    nodos++;                                       //se cuenta el nodo
    if (pesoActual > capacidad) return;
    if (valorActual > mejor) mejor = valorActual;
    if (i == n) return;
    if (cota(i, pesoActual, valorActual) <= mejor) return;   // poda

    ramificar(i + 1, pesoActual + items[i].peso, valorActual + items[i].valor); // incluir
    ramificar(i + 1, pesoActual, valorActual);                       // excluir
}

int main() {
    n = 20;  //cantidad de articulos
    mt19937 rng(42);
    uniform_int_distribution<int> distPeso(2, 15), distValor(5, 30);
    vector<int> pesos(n), valores(n);
    int pesoTotal = 0;
    for (int i = 0; i < n; i++) {
        pesos[i] = distPeso(rng);
        valores[i] = distValor(rng);
        pesoTotal += pesos[i];
    }
    capacidad = pesoTotal / 2;  // la mochila admite la mitad del peso total

    cout << "Pesos:   ";
    for (int p : pesos) cout << p << " ";
    cout << "\nValores: ";
    for (int v : valores) cout << v << " ";
    cout << "\nCapacidad: " << capacidad << endl << endl;

    for (int i = 0; i < n; i++)
        items.push_back({ pesos[i], valores[i], (double)valores[i] / pesos[i] });
    sort(items.begin(), items.end(), [](Item a, Item b) { return a.razon > b.razon; });

    ramificar(0, 0, 0);
    
    // verificacion por fuerza bruta
    int optimoFB = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int p = 0, v = 0;
        for (int k = 0; k < n; k++)
            if (mask & (1 << k)) { p += items[k].peso; v += items[k].valor; }
        if (p <= capacidad) optimoFB = max(optimoFB, v);
    }

    cout << "Valor optimo (Branch and Bound): " << mejor << endl;
    cout << "Valor optimo (fuerza bruta):     " << optimoFB << endl;
    cout << "Nodos explorados por B&B: " << nodos << endl;
    cout << "Subconjuntos de fuerza bruta (2^20): " << (1 << n) << endl;
    cout << "B&B revisa el " << 100.0 * nodos / (1 << n) << " % de lo que revisa la fuerza bruta" << endl;
    return 0;
}