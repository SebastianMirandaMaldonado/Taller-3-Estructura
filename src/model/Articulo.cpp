#include "../../include/model/Articulo.h"
#include <string>

Articulo::Articulo(int id, const std::string& nombre)
    : id(id), nombre(nombre) {
}

int Articulo::getId() const { return id; }

std::string Articulo::getNombre() const { return nombre; }