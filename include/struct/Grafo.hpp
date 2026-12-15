#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <utility>
#include <algorithm>
#include <cstdint>

class Grafo {
protected:
    int numVertices;

    std::vector<int> reconstruirCamino(int origen, int destino, const std::vector<int>& padre) const {
        std::vector<int> camino;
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
        std::reverse(camino.begin(), camino.end());
        return camino;
    }

public:
    Grafo(int n) : numVertices(n) {}
    virtual ~Grafo() {}

    virtual void agregarArco(int u, int v) = 0;
    virtual std::vector<int> bfs(int origen, int destino) const = 0;
    virtual std::vector<int> dfs(int origen, int destino) const = 0;
};

class GrafoMatriz : public Grafo {
private:
    std::vector<std::vector<uint8_t>> matriz;

public:
    GrafoMatriz(int n) : Grafo(n), matriz(n, std::vector<uint8_t>(n, 0)) {}

    void agregarArco(int u, int v) override {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            matriz[u][v] = 1;
        }
    }

    std::vector<int> bfs(int origen, int destino) const override {
        if (origen == destino) return { origen };

        std::vector<bool> visitado(numVertices, false);
        std::vector<int> padre(numVertices, -1);
        std::queue<int> cola;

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

    std::vector<int> dfs(int origen, int destino) const override {
        if (origen == destino) return { origen };

        std::vector<bool> visitado(numVertices, false);
        std::vector<int> padre(numVertices, -1);
        std::stack<int> pila;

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
};

class GrafoListaAdy : public Grafo {
private:
    std::vector<std::vector<int>> adj;

public:
    GrafoListaAdy(int n) : Grafo(n), adj(n) {}

    void agregarArco(int u, int v) override {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            adj[u].push_back(v);
        }
    }

    std::vector<int> bfs(int origen, int destino) const override {
        if (origen == destino) return { origen };

        std::vector<bool> visitado(numVertices, false);
        std::vector<int> padre(numVertices, -1);
        std::queue<int> cola;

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

    std::vector<int> dfs(int origen, int destino) const override {
        if (origen == destino) return { origen };

        std::vector<bool> visitado(numVertices, false);
        std::vector<int> padre(numVertices, -1);
        std::stack<int> pila;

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
};

class GrafoListaArcos : public Grafo {
private:
    std::vector<std::pair<int, int>> arcos;

public:
    GrafoListaArcos(int n) : Grafo(n) {}

    void agregarArco(int u, int v) override {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            arcos.emplace_back(u, v);
        }
    }

    std::vector<int> bfs(int origen, int destino) const override {
        if (origen == destino) return { origen };

        std::vector<bool> visitado(numVertices, false);
        std::vector<int> padre(numVertices, -1);
        std::queue<int> cola;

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

    std::vector<int> dfs(int origen, int destino) const override {
        if (origen == destino) return { origen };

        std::vector<bool> visitado(numVertices, false);
        std::vector<int> padre(numVertices, -1);
        std::stack<int> pila;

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
};