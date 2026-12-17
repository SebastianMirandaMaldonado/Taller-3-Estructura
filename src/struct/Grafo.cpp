//
// Created by acast on 15-12-2026.
//
#include "../../include/struct/Grafo.h"
#include <queue>
#include <stack>
#include <algorithm>

using namespace std;

vector<int> Grafo::reconstruirCamino(int origen, int destino, const vector<int>& padre) const {
    vector<int> camino;

    if (origen < 0 || origen >= numVertices ||
        destino < 0 || destino >= numVertices ||
        padre.size() != (size_t)numVertices) {
        return camino;
    }

    if (origen == destino) {
        return {origen};
    }

    if (padre[destino] == -1) {
        return camino;
    }

    int actual = destino;

    for (int pasos = 0; actual != -1 && pasos <= numVertices; pasos++) {
        if (actual < 0 || actual >= numVertices) {
            return {};
        }

        camino.push_back(actual);

        if (actual == origen) {
            reverse(camino.begin(), camino.end());
            return camino;
        }

        actual = padre[actual];
    }

    return {};
}

Grafo::Grafo(int n) : numVertices(n) {}

// Matriz de adyacencia
GrafoMatriz::GrafoMatriz(int n)
    : Grafo(n), matriz(n, vector<uint8_t>(n, 0)) {}

void GrafoMatriz::agregarArco(int u, int v) {
    if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
        matriz[u][v] = 1;
    }
}

vector<int> GrafoMatriz::bfs(int origen, int destino) const {
    if (origen < 0 || origen >= numVertices ||
        destino < 0 || destino >= numVertices) {
        return {};
    }

    if (origen == destino) {
        return {origen};
    }

    vector<bool> visitado(numVertices, false);
    vector<bool> descubierto(numVertices, false);
    vector<int> padre(numVertices, -1);

    queue<int> cola;
    cola.push(origen);
    descubierto[origen] = true;

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();

        if (visitado[u]) {
            continue;
        }

        visitado[u] = true;

        if (u == destino) {
            break;
        }

        for (int v = 0; v < numVertices; v++) {
            if (matriz[u][v] && !visitado[v] && !descubierto[v]) {
                descubierto[v] = true;
                padre[v] = u;
                cola.push(v);
            }
        }
    }

    return reconstruirCamino(origen, destino, padre);
}

vector<int> GrafoMatriz::dfs(int origen, int destino) const {
    if (origen < 0 || origen >= numVertices ||
        destino < 0 || destino >= numVertices) {
        return {};
    }

    if (origen == destino) {
        return {origen};
    }

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    stack<pair<int, int>> pila;
    pila.push({origen, -1});

    while (!pila.empty()) {
        const auto [u, padreCandidato] = pila.top();
        pila.pop();

        if (visitado[u]) {
            continue;
        }

        visitado[u] = true;
        padre[u] = padreCandidato;

        if (u == destino) {
            break;
        }

        // Se apilan los vecinos; por LIFO se procesa primero el último agregado.
        for (int v = 0; v < numVertices; ++v) {
            if (matriz[u][v] && !visitado[v]) {
                pila.push({v, u});
            }
        }
    }

    return reconstruirCamino(origen, destino, padre);
}

// Lista de adyacencia
GrafoListaAdy::GrafoListaAdy(int n) : Grafo(n), adj(n) {}

void GrafoListaAdy::agregarArco(int u, int v) {
    if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
        adj[u].push_back(v);
    }
}

vector<int> GrafoListaAdy::bfs(int origen, int destino) const {
    if (origen < 0 || origen >= numVertices ||
        destino < 0 || destino >= numVertices) {
        return {};
    }

    if (origen == destino) {
        return {origen};
    }

    vector<bool> visitado(numVertices, false);
    vector<bool> descubierto(numVertices, false);
    vector<int> padre(numVertices, -1);

    queue<int> cola;
    cola.push(origen);
    descubierto[origen] = true;

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();

        if (visitado[u]) {
            continue;
        }

        visitado[u] = true;

        if (u == destino) {
            break;
        }

        for (int v : adj[u]) {
            if (!visitado[v] && !descubierto[v]) {
                descubierto[v] = true;
                padre[v] = u;
                cola.push(v);
            }
        }
    }

    return reconstruirCamino(origen, destino, padre);
}

vector<int> GrafoListaAdy::dfs(int origen, int destino) const {
    if (origen < 0 || origen >= numVertices ||
        destino < 0 || destino >= numVertices) {
        return {};
    }

    if (origen == destino) {
        return {origen};
    }

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    stack<pair<int, int>> pila;
    pila.push({origen, -1});

    while (!pila.empty()) {
        const auto [u, padreCandidato] = pila.top();
        pila.pop();

        if (visitado[u]) {
            continue;
        }

        visitado[u] = true;
        padre[u] = padreCandidato;

        if (u == destino) {
            break;
        }

        for (int v : adj[u]) {
            if (!visitado[v]) {
                pila.push({v, u});
            }
        }
    }

    return reconstruirCamino(origen, destino, padre);
}

// Lista de arcos
GrafoListaArcos::GrafoListaArcos(int n)
    : Grafo(n), vertices(n), arcos() {

    for (int i = 0; i < n; i++) {
        vertices[i] = i;
    }
}

void GrafoListaArcos::agregarArco(int u, int v) {
    if (u >= 0 && u < (int)vertices.size() &&
        v >= 0 && v < (int)vertices.size()) {

        arcos.push_back(make_pair(vertices[u], vertices[v]));
    }
}

vector<int> GrafoListaArcos::bfs(int origen, int destino) const {
    if (origen < 0 || origen >= numVertices ||
        destino < 0 || destino >= numVertices) {
        return {};
    }

    if (origen == destino) {
        return {origen};
    }

    vector<bool> visitado(numVertices, false);
    vector<bool> descubierto(numVertices, false);
    vector<int> padre(numVertices, -1);

    queue<int> cola;
    cola.push(origen);
    descubierto[origen] = true;

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();

        if (visitado[u]) {
            continue;
        }

        visitado[u] = true;

        if (u == destino) {
            break;
        }

        for (pair<int, int> arco : arcos) {
            if (arco.first == u) {
                int v = arco.second;

                if (!visitado[v] && !descubierto[v]) {
                    descubierto[v] = true;
                    padre[v] = u;
                    cola.push(v);
                }
            }
        }
    }

    return reconstruirCamino(origen, destino, padre);
}

vector<int> GrafoListaArcos::dfs(int origen, int destino) const {
    if (origen < 0 || origen >= numVertices ||
        destino < 0 || destino >= numVertices) {
        return {};
    }

    if (origen == destino) {
        return {origen};
    }

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    stack<pair<int, int>> pila;
    pila.push({origen, -1});

    while (!pila.empty()) {
        const auto [u, padreCandidato] = pila.top();
        pila.pop();

        if (visitado[u]) {
            continue;
        }

        visitado[u] = true;
        padre[u] = padreCandidato;

        if (u == destino) {
            break;
        }

        for (const auto& arco : arcos) {
            if (arco.first == u && !visitado[arco.second]) {
                pila.push({arco.second, u});
            }
        }
    }

    return reconstruirCamino(origen, destino, padre);
}