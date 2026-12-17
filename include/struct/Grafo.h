//
// Created by acast on 15-12-2026.
//

#pragma once
#include <vector>
#include <utility>
#include <cstdint>

/**
 * @brief Clase base abstracta para representar un grafo dirigido y buscar caminos entre vertices
 */
class Grafo {
protected:
    /** @brief Cantidad total de vertices en el grafo */
    int numVertices;

    /**
     * @brief Reconstruye el camino desde origen hasta destino a partir del arreglo de padres
     * @param origen Vertice inicial
     * @param destino Vertice objetivo
     * @param padre Arreglo donde padre guarda el predecesor de v en la busqueda
     * @return Vector con los IDs del camino en orden, o vacio si no existe camino
     */
    std::vector<int> reconstruirCamino(int origen, int destino, const std::vector<int>& padre) const;

public:
    /**
     * @brief Inicializa el grafo con una cantidad fija de vertices
     * @param n Numero de vertices
     */
    Grafo(int n);

    /**
     * @brief Destructor virtual por defecto
     */
    virtual ~Grafo() = default;

    /**
     * @brief Agrega un arco dirigido desde el vertice u hacia el vertice v
     * @param u Vertice de origen
     * @param v Vertice de destino
     */
    virtual void agregarArco(int u, int v) = 0;

    /**
     * @brief Busca un camino entre origen y destino usando busqueda en anchura
     * @param origen Vertice de inicio
     * @param destino Vertice de llegada
     * @return Vector con el camino encontrado o vacio si no hay conexion
     */
    virtual std::vector<int> bfs(int origen, int destino) const = 0;

    /**
     * @brief Busca un camino entre origen y destino usando busqueda en profundidad
     * @param origen Vertice de inicio
     * @param destino Vertice de llegada
     * @return Vector con el camino encontrado o vacio si no hay conexion
     */
    virtual std::vector<int> dfs(int origen, int destino) const = 0;
};

/**
 * @brief Representacion de grafo mediante matriz de adyacencia
 */
class GrafoMatriz : public Grafo {
private:
    /**
     * @brief Matriz cuadrada de tamaño numVertices x numVertices (1 si existe arco, 0 si no)
     */
    std::vector<std::vector<std::uint8_t>> matriz;

public:
    /**
     * @brief Construye una matriz de adyacencia inicializada en ceros
     * @param n Numero de vertices
     */
    explicit GrafoMatriz(int n);

    /**
     * @brief Agrega un arco dirigido (u -> v) en la matriz de adyacencia
     * @param u Vertice de origen
     * @param v Vertice de destino
     */
    void agregarArco(int u, int v) override;

    /**
     * @brief Ejecuta BFS sobre la matriz de adyacencia
     * @param origen Vertice de inicio
     * @param destino Vertice de llegada
     * @return Camino encontrado o vector vacio si no existe
     */
    std::vector<int> bfs(int origen, int destino) const override;

    /**
     * @brief Ejecuta DFS sobre la matriz de adyacencia
     * @param origen Vertice de inicio
     * @param destino Vertice de llegada
     * @return Camino encontrado o vector vacio si no existe
     */
    std::vector<int> dfs(int origen, int destino) const override;
};

/**
 * @brief Representacion de grafo mediante lista de adyacencia
 */
class GrafoListaAdy : public Grafo {
private:
    /** @brief Lista de vecinos salientes para cada vertice */
    std::vector<std::vector<int>> adj;

public:
    /**
     * @brief Construye una lista de adyacencia vacia para n vertices
     * @param n Numero de vertices
     */
    GrafoListaAdy(int n);

    /**
     * @brief Agrega el vertice v a la lista de adyacencia
     * @param u Vertice de origen
     * @param v Vertice de destino
     */
    void agregarArco(int u, int v) override;

    /**
     * @brief Ejecuta BFS recorriendo la lista de adyacencia
     * @param origen Vertice de inicio
     * @param destino Vertice de llegada
     * @return Camino encontrado o vector vacio si no existe
     */
    std::vector<int> bfs(int origen, int destino) const override;

    /**
     * @brief Ejecuta DFS recorriendo la lista de adyacencia
     * @param origen Vertice de inicio
     * @param destino Vertice de llegada
     * @return Camino encontrado o vector vacio si no existe
     */
    std::vector<int> dfs(int origen, int destino) const override;
};

/**
 * @brief Representacion de grafo mediante lista de arcos
 */
class GrafoListaArcos : public Grafo {
private:
    /** @brief Listado explicito de identificadores de vertices (0 a n-1) */
    std::vector<int> vertices;

    /** @brief Listado de arcos dirigidos, cada uno representado como (origen, destino) */
    std::vector<std::pair<int, int>> arcos;

public:
    /**
     * @brief Construye una lista de arcos vacia para n vertices
     * @param n Numero de vertices
     */
    GrafoListaArcos(int n);

    /**
     * @brief Agrega el par (u, v) a la lista de arcos
     * @param u Vertice de origen
     * @param v Vertice de destino
     */
    void agregarArco(int u, int v) override;

    /**
     * @brief Ejecuta BFS recorriendo la lista de arcos
     * @param origen Vertice de inicio
     * @param destino Vertice de llegada
     * @return Camino encontrado o vector vacio si no existe
     */
    std::vector<int> bfs(int origen, int destino) const override;

    /**
     * @brief Ejecuta DFS recorriendo la lista de arcos
     * @param origen Vertice de inicio
     * @param destino Vertice de llegada
     * @return Camino encontrado o vector vacio si no existe
     */
    std::vector<int> dfs(int origen, int destino) const override;
};