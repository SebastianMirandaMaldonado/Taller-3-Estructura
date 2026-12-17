# Taller 3 — Red de artículos de Wikipedia

## Resumen del trabajo

Este proyecto construye un **grafo dirigido y no ponderado** a partir de los artículos y enlaces de Wikipedia. Cada artículo se representa mediante un vértice y cada hipervínculo mediante un arco dirigido desde el artículo de origen hacia el artículo de destino.

El programa permite construir el mismo grafo usando tres representaciones: matriz de adyacencia, lista de adyacencia y lista de arcos. Para cada representación implementa los recorridos BFS (búsqueda en anchura) y DFS (búsqueda en profundidad), reconstruye el camino encontrado e informa su cantidad de clics. También incluye una prueba de 11 pares y mide el tiempo promedio de cada búsqueda.

## Integrantes

- Alan Galleguillos Castro / 21455933-1 / drakson03-py / ICCI / C1
- Sebastián Miranda Maldonado / 21410044-4 / SebastianMirandaMaldonado / ICCI / C1
- Marcelo Osandon Núñez / 22036682-0 / marceloosandon / ICCI / C2

## 1. Requisitos

- CMake 3.16 o superior.
- Un compilador compatible con C++17 (GCC/Clang).
- GitHub Codespaces.

## 2. Crear el Codespace

1. En GitHub, selecciona la rama `main`.
2. Pulsa `<> Code` → `Codespaces` → `Create codespace on main`.
3. Espera a que cargue VS Code.

## 3. Configurar los archivos de Artículos y Enlaces

Una vez creado el Codespace, puedes modificar los artículos y enlaces que procesará el programa.

Los archivos se encuentran en la carpeta `data`. Por defecto, se utiliza `articulos.txt` para los artículos y `enlaces.txt` para los enlaces, definidos en `main.cpp` mediante las variables:

```cpp
const string archivoArticulos = "articulos.txt";
const string archivoEnlaces = "enlaces.txt";
```

Para modificar los artículos/enlaces o utilizar otro archivo:

1. Abre la carpeta `data` en el explorador de archivos de VS Code.
2. Abre `articulos.txt` para modificar los artículos existentes (mismo procedimiento para los enlaces), o crea un archivo nuevo mediante clic derecho → `New File`.
3. Si creas un archivo nuevo, asígnale un nombre, por ejemplo, `datos.txt`.
4. Si deseas utilizar el nuevo archivo, abre `main.cpp` y modifica la variable correspondiente. Por ejemplo:

   ```cpp
   const string archivoArticulos = "datos.txt";
   ```

5. Guarda los cambios con `Ctrl + S`.

**Formato de archivo:**

- `articulos.txt`: un artículo por línea.
- `enlaces.txt`: pares de artículos por línea, con el origen primero y el destino después, separados por espacio.

## 4. Compilación y ejecución

Una vez creado el Codespace y configurado los archivos, abre `Terminal` → `New Terminal` en VS Code. Ejecuta los siguientes comandos desde la carpeta raíz del proyecto.

### Revisar versión del CMake
Si la versión del cmake es 3.16 o superior, siga el flujo normal de ejecución y compilación. En caso contrario, siga el flujo alternativo.
**Comprobar versión del cmake.**
 Ejecutar:
```bash
cmake --version
```
### Flujo Normal: Versión del cmake 3.16 o superior
**1. Eliminar los archivos de compilación anteriores.**
```bash
rm -rf build
```
**2. Configurar el proyecto.**
```bash
cmake -S . -B build
```
**3. Compilar el proyecto.**
```bash
cmake --build build -j2
```
**4. Iniciar el programa desde la terminal.**
```bash
./build/taller_3
```
### Flujo Alternativo: La versión es inferior a 3.16
**1. Instalar CMake 3.16**
Ejecutar:
```bash
python3 -m pip install --user --upgrade pip
python3 -m pip install --user --force-reinstall cmake==4.0
```
**2. Eliminar los archivos de compilación anteriores.**
Ejecutar:
```bash
rm -rf build
```
**3. Configurar el proyecto.**
Ejecutar:
```bash
C="$(python3 -c 'import sysconfig; print(sysconfig.get_path("scripts", scheme="posix_user"))')/cmake"
"$C" -S . -B build
```
**4. Compilar el proyecto.**
Ejecutar:
```bash
"$C" --build build -j2
```
**5. Iniciar el programa desde la terminal.**
Ejecutar:
```bash
./build/taller_3
```
### Ejecutar el programa

Al iniciar, el programa carga los artículos desde `data/articulos.txt` y muestra la cantidad leída. Luego presenta el menú de representaciones:

| Opción | Acción |
|---:|---|
| `0` | No construir ninguna representación del grafo. Mantiene el programa en espera para medir la memoria base. |
| `1` | Construir la matriz de adyacencia. |
| `2` | Construir la lista de adyacencia. |
| `3` | Construir la lista de arcos. |
| `4` | Salir del programa. |

Al seleccionar `1`, `2` o `3`, el programa carga `data/enlaces.txt` y muestra un segundo menú:

| Opción | Acción |
|---:|---|
| `1` | Consulta manual. Solicita el origen y el destino, y muestra los caminos de BFS y DFS con su cantidad de clics. Escribe `salir` como origen para volver al menú de representaciones. |
| `2` | Ejecutar los 11 pares de prueba. Muestra las longitudes de los caminos y los tiempos promedio de BFS y DFS. Cada búsqueda se repite 10 veces. |
| `3` | Mantener el proceso en espera después de construir el grafo y cargar sus enlaces, para medir la memoria utilizada. |

Los nombres deben ingresarse exactamente como aparecen en `articulos.txt`, respetando mayúsculas, minúsculas y guiones bajos. Por ejemplo: `Isaac_Newton` y `The_Simpsons`.

## 5. Representaciones del grafo

Las tres clases derivadas representan el mismo grafo dirigido. Cambia la forma en que se almacenan los vértices y sus arcos.

### Matriz de adyacencia — `GrafoMatriz`

Utiliza una matriz cuadrada de `V × V`, donde `V` es la cantidad de artículos. La posición `matriz[u][v]` vale `1` si existe el arco dirigido desde el vértice `u` hacia el vértice `v`, y `0` en caso contrario. El acceso a una relación específica es O(1), pero la estructura utiliza O(V²) espacio. Para revisar los vecinos salientes de un vértice, el recorrido examina su fila.

### Lista de adyacencia — `GrafoListaAdy`

Utiliza un vector que contiene, para cada vértice, otro vector con sus vecinos salientes. Al procesar un vértice se revisan directamente sus vecinos. El espacio utilizado es O(V + E), donde `E` es la cantidad de arcos.

### Lista de arcos — `GrafoListaArcos`

Mantiene un vector explícito de vértices y otro vector de pares `(origen, destino)`. Para encontrar los vecinos salientes de un vértice, la implementación recorre la lista de arcos y selecciona aquellos cuyo origen coincide con el vértice procesado. Esta operación puede ser más costosa que recorrer una lista de adyacencia.

## 6. Algoritmos de recorrido

### BFS — búsqueda en anchura

BFS utiliza una cola FIFO (`std::queue`). Procesa los vértices por niveles desde el origen. El programa registra el predecesor de cada vértice descubierto para reconstruir el camino cuando alcanza el destino. Como el grafo no tiene pesos, BFS encuentra un camino con la menor cantidad de arcos o clics.

### DFS — búsqueda en profundidad

DFS utiliza una pila LIFO (`std::stack`). Procesa primero el último vértice agregado, profundizando por una rama antes de continuar con otras alternativas. También registra el predecesor de cada vértice procesado para reconstruir el camino. DFS encuentra un camino si existe, pero no garantiza que sea el más corto.

Ambos algoritmos están implementados para las tres representaciones en `src/struct/Grafo.cpp`. La función común `reconstruirCamino` transforma el vector de predecesores en una secuencia ordenada desde el origen hasta el destino.

## 7. Mediciones experimentales

### Tiempo de búsqueda

El modo de pruebas ejecuta los 11 pares. Para cada par mide por separado BFS y DFS, repite cada búsqueda 10 veces y calcula el promedio en milisegundos mediante `std::chrono::steady_clock`.

El intervalo medido incluye la búsqueda y la reconstrucción del camino que devuelve cada algoritmo. Excluye la lectura de los archivos y la construcción del grafo. La compilación para GCC/Clang incorpora `-O2` mediante `CMakeLists.txt`.

### Memoria en GitHub Codespaces

En Codespaces se puede medir la memoria residente (RSS) desde una segunda terminal.

**Medición de referencia, sin grafo:**

1. Ejecuta `./build/taller_3` en la primera terminal.
2. Selecciona `0` en el menú de representaciones. El programa habrá cargado los artículos, pero no construirá ninguna representación del grafo; quedará esperando ENTER.
3. Abre una segunda terminal en Codespaces y localiza el proceso:

   ```bash
   pgrep -a -x taller_3
   ```

4. Anota el PID que aparece y consulta su memoria residente:

   ```bash
   ps -p PID -o pid,comm,rss,vsz,%mem
   ```

   Reemplaza `PID` por el número obtenido. La columna `RSS` informa memoria residente en KiB.

**Medición de cada representación:**

1. Termina la ejecución anterior.
2. Inicia nuevamente `./build/taller_3`.
3. Selecciona `1`, `2` o `3` para construir únicamente la representación que medirás.
4. En el segundo menú selecciona `3`. El programa quedará esperando ENTER después de cargar los enlaces.
5. Desde la segunda terminal, vuelve a consultar el proceso con `ps` y registra la memoria.
6. Repite desde una ejecución nueva para cada representación.

Para obtener cinco muestras y su promedio en MB decimales, utiliza este comando en la segunda terminal mientras el programa está esperando:

```bash
PID=$(pgrep -n -x taller_3) || {
    echo "No se encontró el proceso taller_3"
    exit 1
}

for i in $(seq 1 5); do
    ps -p "$PID" -o rss=
    sleep 1
done | awk '{
    suma += $1
    printf "Muestra %d: %.2f MB\n", NR, ($1 * 1024) / 1000000
}
END {
    if (NR > 0) {
        printf "Promedio: %.2f MB\n", (suma / NR * 1024) / 1000000
    }
}'
```

La columna `RSS` de `ps` está expresada en KiB; el comando la convierte a MB decimales. Utiliza el mismo método para las cuatro ejecuciones y asegúrate de que solo haya una instancia del programa abierta. Registra en la tabla del informe la memoria absoluta de cada proceso. Las mediciones pueden variar según los recursos y el entorno de Codespaces, por lo que deben obtenerse en la misma sesión y configuración.

## 8. Documentación de funciones

Esta sección resume la responsabilidad de las funciones implementadas en el código fuente.

### `main.cpp`

- **`imprimirCamino(algoritmo, camino, lector)`**: imprime el nombre del algoritmo, los artículos que forman el camino y la cantidad de clics. Si el camino está vacío, informa `sin camino`.
- **`ejecutarPrueba(grafo, lector)`**: define los 11 pares del taller, ejecuta BFS y DFS 10 veces por par, calcula los promedios de tiempo y muestra las longitudes de los caminos y los tiempos obtenidos.
- **`main()`**: carga los artículos, permite seleccionar la representación, carga los enlaces y presenta los modos de consulta manual, pruebas y medición de memoria.

### `Articulo` — `include/model/Articulo.h`, `src/model/Articulo.cpp`

- **`Articulo(id, nombre)`**: construye un artículo con su identificador entero y su nombre.
- **`getId()`**: devuelve el identificador del artículo.
- **`getNombre()`**: devuelve el nombre del artículo.

### `Lector` — `include/utils/Lector.h`, `src/utils/Lector.cpp`

- **`limpiarRetornoCarro(cadena)`**: elimina el carácter `\r` al final de una cadena cuando está presente.
- **`cargarArticulos(archivo)`**: lee los artículos desde `DATA_DIR`, les asigna identificadores consecutivos y crea el mapa de nombre a identificador.
- **`cargarEnlaces(archivo, grafo)`**: lee los pares origen-destino, busca sus identificadores y agrega al grafo los arcos cuyos dos artículos existen.
- **`cantidadArticulos()`**: devuelve el número de artículos cargados.
- **`obtenerId(nombre)`**: devuelve el identificador de un artículo o `-1` si no existe.
- **`obtenerNombre(id)`**: devuelve el nombre asociado a un identificador o una cadena vacía si el identificador no es válido.

### Clase base `Grafo` — `include/struct/Grafo.h`, `src/struct/Grafo.cpp`

- **`Grafo(n)`**: inicializa la cantidad de vértices del grafo.
- **`~Grafo()`**: destructor virtual por defecto, que permite destruir objetos de las clases derivadas mediante un puntero a `Grafo`.
- **`reconstruirCamino(origen, destino, padre)`**: reconstruye el camino ordenado utilizando el vector de predecesores; devuelve un vector vacío si no hay un camino válido.
- **`agregarArco(u, v)`**: operación virtual que cada representación implementa para insertar un arco dirigido.
- **`bfs(origen, destino)`**: operación virtual que cada representación implementa mediante una cola.
- **`dfs(origen, destino)`**: operación virtual que cada representación implementa mediante una pila.

### `GrafoMatriz`

- **`GrafoMatriz(n)`**: crea la matriz de adyacencia de tamaño `n × n`, inicializada en cero.
- **`agregarArco(u, v)`**: marca la posición `(u, v)` para representar el arco dirigido.
- **`bfs(origen, destino)`**: busca un camino mediante BFS examinando la fila correspondiente al vértice procesado.
- **`dfs(origen, destino)`**: busca un camino mediante DFS examinando la fila correspondiente al vértice procesado.

### `GrafoListaAdy`

- **`GrafoListaAdy(n)`**: crea una lista de vecinos vacía para cada uno de los `n` vértices.
- **`agregarArco(u, v)`**: agrega `v` a la lista de vecinos salientes de `u`.
- **`bfs(origen, destino)`**: busca un camino mediante BFS recorriendo los vecinos de cada vértice.
- **`dfs(origen, destino)`**: busca un camino mediante DFS recorriendo los vecinos de cada vértice.

### `GrafoListaArcos`

- **`GrafoListaArcos(n)`**: crea el listado explícito de identificadores de vértices y una lista de arcos inicialmente vacía.
- **`agregarArco(u, v)`**: agrega el par `(u, v)` al listado de arcos.
- **`bfs(origen, destino)`**: busca un camino mediante BFS recorriendo el listado de arcos para localizar los enlaces salientes.
- **`dfs(origen, destino)`**: busca un camino mediante DFS recorriendo el listado de arcos para localizar los enlaces salientes.

## 9. Organización orientada a objetos

`Grafo` es una clase base abstracta que define una interfaz común para agregar arcos y ejecutar BFS y DFS. `GrafoMatriz`, `GrafoListaAdy` y `GrafoListaArcos` heredan de ella e implementan esas operaciones según su representación. Esta herencia permite realizar las mismas consultas sobre cualquiera de las tres estructuras mediante una referencia o puntero a `Grafo`.

`Articulo` encapsula el identificador y el nombre de cada artículo. `Lector` carga los datos y relaciona los nombres de los artículos con los identificadores utilizados por las estructuras del grafo.
