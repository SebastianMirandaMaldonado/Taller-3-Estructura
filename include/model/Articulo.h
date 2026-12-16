//
// Created by seba2 on 15-12-2026.
//

#pragma once
#include <string>
class Articulo {
private:
    int id;
    std::string nombre;

public:
    /**
     *
     * @param id
     * @param nombre
     */
    Articulo(int id = -1, const std::string& nombre = "");

    /**
     *
     * @return
     */
    int getId() const;

    /**
     *
     * @return
     */
    std::string getNombre() const;
};