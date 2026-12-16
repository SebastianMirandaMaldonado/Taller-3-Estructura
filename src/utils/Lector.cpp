#include "../../include/utils/Lector.h"
#include <fstream>
#include <iostream>
#include <filesystem>

using namespace std;

void Lector::limpiarRetornoCarro(string& s) {
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
}

bool Lector::cargarArticulos(const string& file) {
    filesystem::path data_dir = DATA_DIR;
    ifstream archivo(data_dir / file);//Accede al archivo de la carpeta data
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir " << file << endl;
        return false;
    }

    articulos.clear();
    nombreAId.clear();

    string linea;
    int idActual = 0;
    while (getline(archivo, linea)) {
        limpiarRetornoCarro(linea);
        if (linea.empty()) continue;

        articulos.emplace_back(idActual, linea);
        nombreAId[linea] = idActual;
        idActual++;
    }

    archivo.close();
    return true;
}

bool Lector::cargarEnlaces(const string& file, Grafo& grafo) const {
    filesystem::path data_dir = DATA_DIR;
    ifstream archivo(data_dir / file);//Accede al archivo de la carpeta data
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir " << file << endl;
        return false;
    }

    string origenStr, destinoStr;
    // El operador >> lee palabras separadas por espacios o saltos de línea
    while (archivo >> origenStr >> destinoStr) {
        auto itOrigen = nombreAId.find(origenStr);
        auto itDestino = nombreAId.find(destinoStr);

        if (itOrigen != nombreAId.end() && itDestino != nombreAId.end()) {
            grafo.agregarArco(itOrigen->second, itDestino->second);
        }
    }

    archivo.close();
    return true;
}

int Lector::cantidadArticulos() const {
    return static_cast<int>(articulos.size());
}

int Lector::obtenerId(const string& nombre) const {
    auto it = nombreAId.find(nombre);
    if (it != nombreAId.end()) {
        return it->second;
    }
    return -1;
}

string Lector::obtenerNombre(int id) const {
    if (id >= 0 && id < static_cast<int>(articulos.size())) {
        return articulos[id].getNombre();
    }
    return "";
}