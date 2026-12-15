#pragma once
#include "Articulo.hpp"
#include "Grafo.hpp"
#include <vector>
#include <string>
#include <unordered_map>

class Lector {
private:
    std::vector<Articulo> articulos;
    std::unordered_map<std::string, int> nombreAId;

    static void limpiarRetornoCarro(std::string& s);

public:
    bool cargarArticulos(const std::string& file);
    bool cargarEnlaces(const std::string& file, Grafo& grafo) const;
    int cantidadArticulos() const;
    int obtenerId(const std::string& nombre) const;
    std::string obtenerNombre(int id) const;
};
