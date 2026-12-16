#pragma once
#include <string>

/**
 * @brief Representa un articulo con su identificador y nombre
 */
class Articulo {
private:
    /**
     * @brief Identificador numerico del articulo */
    int id;
    /**
     * @brief Nombre del articulo */
    std::string nombre;

public:
    /**
     * @brief Crea un articulo con identificador y nombre opcionales
     * @param id Identificador del articulo
     * @param nombre Nombre del articulo
     */
    Articulo(int id = -1, const std::string& nombre = "")
        : id(id), nombre(nombre) {
    }
    /**
     * @brief Obtiene el identificador del articulo
     * @return Identificador del articulo
     */
    int getId() const { return id; }
    /**
     * @brief Obtiene el nombre del articulo
     * @return Nombre del articulo
     */
    std::string getNombre() const { return nombre; }
};