#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <limits>
#include "include/utils/Lector.h"
#include "include/struct/Grafo.h"

using namespace std;

/**
 * Definicion del nombre de los archivos de articulos y enlaces
 */
const string archivoArticulos = "articulos.txt";
const string archivoEnlaces = "enlaces.txt";


/**
 * @brief Imprime en consola un camino encontrado entre articulos junto con la cantidad de clics
 * @param algoritmo Nombre del algoritmo utilizado (BFS o DFS)
 * @param camino Secuencia de IDs de articulos que forman el camino
 * @param lector Instancia de Lector usada para resolver IDs a nombres de articulos
 */

void imprimirCamino(const string& algoritmo, const vector<int>& camino, const Lector& lector) {
    if (camino.empty()) {
        cout << algoritmo << ": sin camino\n";
        return;
    }
    int clics = static_cast<int>(camino.size()) - 1;
    cout << algoritmo << " (" << clics << " clics): ";
    for (size_t i = 0; i < camino.size(); ++i) {
        string nombre = lector.obtenerNombre(camino[i]);
        if (!nombre.empty() && nombre.back() == '\r') {
            nombre.pop_back();
        }
        cout << nombre;
        if (i + 1 < camino.size()) cout << " -> ";
    }
    cout << "\n";
}
/**
 * @brief Ejecuta un benchmark con 11 pares predefinidos midiendo longitud de camino y tiempo de BFS y DFS
 * @param grafo Grafo sobre el cual se realizan las busquedas
 * @param lector Instancia de Lector para obtener los IDs y nombres de los articulos
 */

void ejecutarPrueba(const Grafo& grafo, const Lector& lector) {
    vector<pair<string, string>> pares = {
        {"Isaac_Newton", "The_Simpsons"},
        {"Easter_Island", "Star_Wars"},
        {"Linux", "Toy_Story"},
        {"Toy_Story", "Linux"},
        {"Google", "Vampire"},
        {"Vampire", "Google"},
        {"Scheme_programming_language", "Black_panther"},
        {"Guitar", "AC_DC"},
        {"Color_Graphics_Adapter", "Computer"},
        {"Chile", "Chile"},
        //Escojido como Equipo el Grafo 11 a Elejir
        {"Pokemon_Trading_Card_Game", "Mammoth"}
    };

    struct ResultadoPar {
        string origen;
        string destino;
        string clicsBFS;
        string clicsDFS;
        double tiempoBFS;
        double tiempoDFS;
        vector<int> caminoBFS;
    };

    vector<ResultadoPar> resultados;

    for (size_t i = 0; i < pares.size(); ++i) {
        int idOrigen = lector.obtenerId(pares[i].first);
        int idDestino = lector.obtenerId(pares[i].second);

        if (idOrigen == -1 || idDestino == -1) {
            cout << "Par " << (i + 1) << ": Articulo no encontrado ("
                << pares[i].first << " o " << pares[i].second << ")\n";
            continue;
        }

        vector<int> camBFS, camDFS;
        double sumaBFS = 0.0, sumaDFS = 0.0;

        for (int rep = 0; rep < 10; ++rep) {
            auto t1 = chrono::steady_clock::now();
            camBFS = grafo.bfs(idOrigen, idDestino);
            auto t2 = chrono::steady_clock::now();
            sumaBFS += chrono::duration<double, milli>(t2 - t1).count();

            auto t3 = chrono::steady_clock::now();
            camDFS = grafo.dfs(idOrigen, idDestino);
            auto t4 = chrono::steady_clock::now();
            sumaDFS += chrono::duration<double, milli>(t4 - t3).count();
        }

        ResultadoPar res;
        res.origen = pares[i].first;
        res.destino = pares[i].second;
        res.clicsBFS = camBFS.empty() ? "sin camino" : to_string(camBFS.size() - 1);
        res.clicsDFS = camDFS.empty() ? "sin camino" : to_string(camDFS.size() - 1);
        res.tiempoBFS = sumaBFS / 10.0;
        res.tiempoDFS = sumaDFS / 10.0;
        res.caminoBFS = camBFS;
        resultados.push_back(res);
    }

    cout << "\n LARGO DEL CAMINO (CLICS) \n";
    cout << left << setw(4) << "#"
        << setw(30) << "Origen"
        << setw(18) << "Destino"
        << setw(14) << "BFS"
        << setw(14) << "DFS" << "\n";
    cout << string(80, '-') << "\n";

    for (size_t i = 0; i < resultados.size(); ++i) {
        cout << left << setw(4) << (i + 1)
            << setw(30) << resultados[i].origen
            << setw(18) << resultados[i].destino
            << setw(14) << resultados[i].clicsBFS
            << setw(14) << resultados[i].clicsDFS << "\n";
    }

    cout << "\n TIEMPO PROMEDIO DE BUSQUEDA (ms)\n";
    cout << left << setw(4) << "#"
        << setw(30) << "Origen"
        << setw(18) << "Destino"
        << setw(14) << "BFS (ms)"
        << setw(14) << "DFS (ms)" << "\n";
    cout << string(80, '-') << "\n";
    cout << fixed << setprecision(5);

    for (size_t i = 0; i < resultados.size(); ++i) {
        cout << left << setw(4) << (i + 1)
            << setw(30) << resultados[i].origen
            << setw(18) << resultados[i].destino
            << setw(14) << resultados[i].tiempoBFS
            << setw(14) << resultados[i].tiempoDFS << "\n";
    }

    cout << defaultfloat;

    cout << "\n CAMINOS ENCONTRADOS POR BFS \n";
    for (size_t i = 0; i < resultados.size(); ++i) {
        cout << "Par " << setw(2) << (i + 1) << " - ";
        imprimirCamino("BFS", resultados[i].caminoBFS, lector);
    }
    cout << "" << endl;
}


int main() {
    Lector lector;
    if (!lector.cargarArticulos(archivoArticulos)) {
        return 1;
    }
    while (true) {
        const int n = lector.cantidadArticulos();

        cout << "Articulos cargados del txt: " << n << endl;
        cout << "Seleccione representacion del grafo:\n"
             << "  0. Ninguna (solo para medir memoria base)\n"
             << "  1. Matriz de adyacencia\n"
             << "  2. Lista de adyacencia\n"
             << "  3. Lista de arcos\n"
             << "  4. Salir\n"
             << "Opcion: ";

        string opcionGrafo;
        cin >> opcionGrafo;

        Grafo* grafo = nullptr;

        if (opcionGrafo == "1") {
            grafo = new GrafoMatriz(n);
        }
        else if (opcionGrafo == "2") {
            grafo = new GrafoListaAdy(n);
        }
        else if (opcionGrafo == "3") {
            grafo = new GrafoListaArcos(n);
        }
        else if (opcionGrafo == "0") {
            cout << "\n[Medicion de memoria base]\n";
            cout << "Programa sin construir ninguna representacion del grafo.\n";
            cout << "Mida la memoria del proceso y presione ENTER para terminar...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            return 0;
        }
        else if (opcionGrafo == "4") {
            cout<<"Finalizando programa..\n";
            return 0;
        }
        else {
            cout << "Error: Opcion no valida\n";
            continue;
        }

        if (!lector.cargarEnlaces(archivoEnlaces, *grafo)) {
            delete grafo;
            return 1;
        }
        cout << "Enlaces cargados correctamente.\n";

        cout << "\n[Programa en espera]\n";

        string modo;

        cout << "Seleccione modo:\n"
             << "  1. Consulta manual de caminos\n"
             << "  2. Ejecutar prueba de los 11 pares\n"
             << "  3. Medir memoria\n"
             << "Opcion: ";

        cin >> modo;

        if (modo == "2") {
            ejecutarPrueba(*grafo, lector);
            cout << "\n";
        }
        else if (modo == "1") {
            string origenStr, destinoStr;

            while (true) {
                cout << "\nOrigen (escriba 'salir' para volver): ";
                cin >> origenStr;

                if (origenStr == "salir") {
                    break;
                }

                cout << "Destino: ";
                cin >> destinoStr;

                const int idOrigen = lector.obtenerId(origenStr);
                const int idDestino = lector.obtenerId(destinoStr);

                if (idOrigen == -1 || idDestino == -1) {
                    cout << "Uno o ambos articulos no existen en "
                         << archivoArticulos << ".\n";
                    continue;
                }

                const vector<int> caminoBFS =
                    grafo->bfs(idOrigen, idDestino);

                const vector<int> caminoDFS =
                    grafo->dfs(idOrigen, idDestino);

                imprimirCamino("BFS", caminoBFS, lector);
                imprimirCamino("DFS", caminoDFS, lector);
            }
        }
        else if (modo == "3") {
            cout << "\n[Medicion de memoria]\n";
            cout << "Grafo construido y enlaces cargados.\n";
            cout << "Presiona ENTER para continuar...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
        else {
            cout << "Error: Opcion no valida\n";
        }
        delete grafo;
        cout << endl;
    }
    return 0;
}
