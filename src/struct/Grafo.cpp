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
    if (origen == destino) {
        camino.push_back(origen);
        return camino;
    }
    if (padre[destino] == -1) {
        return camino;
    }

    for (int actual = destino; actual != -1; actual = padre[actual]) {
        camino.push_back(actual);
        if (actual == origen) break;
    }
    reverse(camino.begin(), camino.end());
    return camino;
}

Grafo::Grafo(int n) : numVertices(n) {}

GrafoMatriz::GrafoMatriz(int n) : Grafo(n), matriz(n, vector<uint8_t>(n, 0)) {}

void GrafoMatriz::agregarArco(int u, int v) {
    if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
        matriz[u][v] = 1;
    }
}

vector<int> GrafoMatriz::bfs(int origen, int destino) const {
    if (origen == destino) return { origen };

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    queue<int> cola;

    visitado[origen] = true;
    cola.push(origen);

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();

        if (u == destino) break;

        for (int v = 0; v < numVertices; ++v) {
            if (matriz[u][v] && !visitado[v]) {
                visitado[v] = true;
                padre[v] = u;
                if (v == destino) return reconstruirCamino(origen, destino, padre);
                cola.push(v);
            }
        }
    }
    return reconstruirCamino(origen, destino, padre);
}

vector<int> GrafoMatriz::dfs(int origen, int destino) const {
    if (origen == destino) return { origen };

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    stack<int> pila;

    visitado[origen] = true;
    pila.push(origen);

    while (!pila.empty()) {
        int u = pila.top();
        pila.pop();

        if (u == destino) break;

        for (int v = 0; v < numVertices; ++v) {
            if (matriz[u][v] && !visitado[v]) {
                visitado[v] = true;
                padre[v] = u;
                if (v == destino) return reconstruirCamino(origen, destino, padre);
                pila.push(v);
            }
        }
    }
    return reconstruirCamino(origen, destino, padre);
}

GrafoListaAdy::GrafoListaAdy(int n) : Grafo(n), adj(n) {}

void GrafoListaAdy::agregarArco(int u, int v) {
    if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
        adj[u].push_back(v);
    }
}

vector<int> GrafoListaAdy::bfs(int origen, int destino) const {
    if (origen == destino) return { origen };

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    queue<int> cola;

    visitado[origen] = true;
    cola.push(origen);

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();

        for (int v : adj[u]) {
            if (!visitado[v]) {
                visitado[v] = true;
                padre[v] = u;
                if (v == destino) return reconstruirCamino(origen, destino, padre);
                cola.push(v);
            }
        }
    }
    return reconstruirCamino(origen, destino, padre);
}
vector<int> GrafoListaAdy::dfs(int origen, int destino) const {
    if (origen == destino) return { origen };

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    stack<int> pila;

    visitado[origen] = true;
    pila.push(origen);

    while (!pila.empty()) {
        int u = pila.top();
        pila.pop();

        for (int v : adj[u]) {
            if (!visitado[v]) {
                visitado[v] = true;
                padre[v] = u;
                if (v == destino) return reconstruirCamino(origen, destino, padre);
                pila.push(v);
            }
        }
    }
    return reconstruirCamino(origen, destino, padre);
}

GrafoListaArcos::GrafoListaArcos(int n) : Grafo(n) {}

void GrafoListaArcos::agregarArco(int u, int v) {
    if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
        arcos.emplace_back(u, v);
    }
}
vector<int> GrafoListaArcos::bfs(int origen, int destino) const {
    if (origen == destino) return { origen };

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    queue<int> cola;

    visitado[origen] = true;
    cola.push(origen);

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();

        for (const auto& arco : arcos) {
            if (arco.first == u) {
                int v = arco.second;
                if (!visitado[v]) {
                    visitado[v] = true;
                    padre[v] = u;
                    if (v == destino) return reconstruirCamino(origen, destino, padre);
                    cola.push(v);
                }
            }
        }
    }
    return reconstruirCamino(origen, destino, padre);
}
vector<int> GrafoListaArcos::dfs(int origen, int destino) const {
    if (origen == destino) return { origen };

    vector<bool> visitado(numVertices, false);
    vector<int> padre(numVertices, -1);
    stack<int> pila;

    visitado[origen] = true;
    pila.push(origen);

    while (!pila.empty()) {
        int u = pila.top();
        pila.pop();

        for (const auto& arco : arcos) {
            if (arco.first == u) {
                int v = arco.second;
                if (!visitado[v]) {
                    visitado[v] = true;
                    padre[v] = u;
                    if (v == destino) return reconstruirCamino(origen, destino, padre);
                    pila.push(v);
                }
            }
        }
    }
    return reconstruirCamino(origen, destino, padre);
}