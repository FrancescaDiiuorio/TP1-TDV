# TP1 - Seam Carving

Trabajo práctico de Diseño de Algoritmos (UTDT) sobre seam carving, la técnica de redimensionado de imágenes "consciente del contenido" que elimina o agrega las costuras (seams) de menor energía en vez de recortar o escalar la imagen de forma uniforme.

## Contenido

El TP compara tres algoritmos para encontrar el seam de energía mínima en una matriz:

- **Fuerza bruta** (`FuerzaBruta.cpp`)
- **Backtracking** (`Backtracking.cpp`)
- **Programación dinámica** (`ProgramacionDinamica.cpp`)

El programa puede correrse en dos modos: sobre una matriz de energía numérica (para comparar los algoritmos de forma controlada) o directamente sobre una imagen, usando `stb_image` para leer/escribir el archivo.

El enunciado original está en `TP1/enunciado/enunciado.pdf`.

## Stack

C++17, compilado con `g++` vía Makefile. Usa las librerías header-only [stb_image](https://github.com/nothings/stb) para lectura y escritura de imágenes.

## Cómo correrlo

Compilar con `g++` desde la carpeta `TP1`:

```bash
cd "TP1 TDV/seam-carving-TP1/TP1"
g++ -std=c++17 -O2 source/main.cpp source/Imagen.cpp source/FuerzaBruta.cpp source/Backtracking.cpp source/ProgramacionDinamica.cpp -o seam
```

Y después ejecutar el binario:

```bash
./seam --numerico input/ejemplo.txt --algoritmo pd
./seam --imagen img/foto.jpg --algoritmo pd --iteraciones 50
```

Los algoritmos disponibles son `fb` (fuerza bruta), `bt` (backtracking) y `pd` (programación dinámica). Requiere tener `stb_image.h` y `stb_image_write.h` en la carpeta `source/` (ya están incluidos en el repo).

También existe un `Makefile` con targets equivalentes (`make`, `make run-numerico`, `make run-imagen`), por si prefieren esa vía.

## Autoras/es

Trabajo grupal desarrollado por Lourdes Moreira, Francesca Di Iuorio y Oliverio Werb.
