//
// Created by acast on 15-12-2026.
//

#ifndef TALLER_3_LECTOR_H
#define TALLER_3_LECTOR_H

#endif //TALLER_3_LECTOR_H
#pragma once
#include "Articulo.hpp"
#include "Grafo.hpp"
#include <vector>
#include <string>
#include <unordered_map>

/**
 * @brief Lee archivos de artículos y enlaces para cargar los datos del sistema y del grafo.
 */
class Lector {
private:
    /**
     * Lista de artículos cargados en memoria
     */
    std::vector<Articulo> articulos;
    /**
     * Mapa que relaciona el nombre de un artículo con su ID
     */
    std::unordered_map<std::string, int> nombreAId;

    /**
     * @brief Elimina caracteres de retorno de carro ('\r') de una cadena
     * @param s Cadena de texto a limpiar
     */
    static void limpiarRetornoCarro(std::string& s);

public:
    /**
     * @brief Carga los artículos desde DATA_DIR/file asignando IDs desde 0.
     * @param file Nombre o ruta relativa del archivo dentro de DATA_DIR.
     * @return true si el archivo se abrió y leyó correctamente; false en caso contrario.
     */
    bool cargarArticulos(const std::string& file);

    /**
     * @brief Carga pares de enlaces desde DATA_DIR/file y agrega arcos validos al grafo
     * @param file Nombre o ruta relativa del archivo dentro de DATA_DIR
     * @param grafo Grafo donde se insertan los arcos entre artículos existentes
     * @return true si el archivo se abrio y proceso correctamente, false en caso contrario
     */
    bool cargarEnlaces(const std::string& file, Grafo& grafo) const;

    /**
     * @brief Devuelve la cantidad total de artículos cargados
     * @return Número de artículos
     */
    int cantidadArticulos() const;

    /**
     * @brief obtiene el ID de un artículo dado su nombre
     * @param nombre nombre Nombre exacto del articulo
     * @return El ID del artículo, o -1 si no se encuentra
     */
    int obtenerId(const std::string& nombre) const;

    /**
     * @brief Obtiene el nombre de un artículo dado su ID
     * @param id Identificador del articulo
     * @return Nombre del artículo, o una cadena vacia si el ID no es valido
     */
    std::string obtenerNombre(int id) const;
};