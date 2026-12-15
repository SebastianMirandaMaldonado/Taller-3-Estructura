#pragma once
#include <string>

class Articulo {
private:
    int id;
    std::string nombre;

public:
    Articulo(int id = -1, const std::string& nombre = "")
        : id(id), nombre(nombre) {
    }

    int getId() const { return id; }
    std::string getNombre() const { return nombre; }
};