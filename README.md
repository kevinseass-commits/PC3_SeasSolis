## PC3 - CC232

### Estudiante
- Nombre: Kevin Seas Solis
- Código: 20202164I
- Problema asignado: AtCoder ABC306 E - Best Performances
- Enlace oficial: https://atcoder.jp/contests/abc306/tasks/abc306_e

### Ubicación de la entrega
- La práctica de PC3 está implementada en la raíz de este repositorio `PC3_SeasSolis`.
- La carpeta `CC-232/` contiene materiales de curso adicionales y no es el directorio principal de entrega.

### Estructura de entrega
- `README.md`
- `CMakeLists.txt`
- `include/`
- `src/`
- `tests/`
- `demos/`
- `docs/`
- `resultados/`
- `video/`

### Archivos obligatorios de evidencia
- `docs/respuestas_obligatorias.md`
- `docs/bitacora.md`
- `resultados/ejecucion_pc3.txt`
- `resultados/tests_pc3.txt`
- `resultados/casos_borde.txt`

### Evidencia Git (archivos en `resultados/`)
Para facilitar el bloque inicial del video, genera y guarda en `resultados/` las salidas de los comandos Git obligatorios antes de grabar la sesión. Ejecute localmente desde la raíz del repositorio y guarde cada salida en los archivos indicados:

```bash
# Estado y ramas
git status --porcelain=2 --branch > resultados/git_status.txt

# Log completo formateado
git log --date=short --pretty=format:"%ad - %h - %an - %s" > resultados/git_log_full.txt

# Conteo de commits por fecha
git log --date=short --pretty=format:"%ad" | sort | uniq -c > resultados/git_log_dates_count.txt

# Grafo compacto
git log --graph --oneline --decorate --all > resultados/git_log_graph.txt

# Log filtrado por carpetas relevantes (opcional)
git log --date=short --name-status --pretty=format:"%ad - %h - %s" -- Semana4 Semana5 Semana6 Practicas practica-calificada3 > resultados/git_log_semana_filtered.txt || true

# Último commit con estadística
git --no-pager show --stat -1 > resultados/git_last_commit_stat.txt || true
```

Incluye estos archivos en el repositorio para que el revisor pueda ejecutar rápidamente el bloque inicial del video sin sorpresas.

### Enlace del video y guion
Guarda el enlace público (o no listado) de YouTube en `video/video_link.txt` y prepara el guion breve en `video/guion_breve.txt`. Se provee un guion sugerido en `video/guion_breve.txt` dentro del repositorio.

### Referencia oficial
- CSV de asignación: https://github.com/kapumota/CC-232/blob/main/Practicas/Practica3_CC232/Problemas-Evaluacion3.csv

### Relación con Semanas 4-6
- Semana principal: 6
- Estructura usada: Dos conjuntos ordenados (multiset) para mantener los K elementos más grandes y la suma.
- Estructura de la librería cc232 relacionada: `BinaryHeap` (Semana 6), adaptado para mantener top K dinámicamente.

### Resumen de la solución
Se utiliza una estructura de datos con dos multiset (`top` y `rest`) para mantener los K elementos más grandes del arreglo actualizado tras cada cambio. La suma de los K mayores se mantiene en una variable y se actualiza en cada operación.

**Estrategia:**
- `top`: contiene los K elementos más grandes.
- `rest`: contiene el resto de los elementos.
- `sumTop`: almacena la suma actual de los elementos en `top`.

**Actualización:**
1. Si el valor antiguo está en `top`, se resta de `sumTop`.
2. Se inserta el nuevo valor en la estructura correspondiente.
3. Se balancean los conjuntos para que `top` tenga exactamente K elementos.
4. Se ajusta `sumTop` con los elementos que entran o salen de `top`.

### Invariante principal
- `top` siempre contiene los K elementos con mayor valor de la secuencia.
- `sumTop` siempre es igual a la suma de los elementos en `top`.

### Complejidad
- Tiempo por operación: O(log N) (inserción/eliminación en multiset)
- Tiempo total: O((N + Q) log N)
- Espacio: O(N)

### Archivos relevantes
- `include/` - Cabeceras (.h)
- `src/` - Código fuente (.cpp)
- `tests/` - Pruebas unitarias
- `demos/` - Programas de demostración
- `docs/respuestas_obligatorias.md` - Preguntas comunes y específicas
- `docs/bitacora.md` - Registro de desarrollo
- `resultados/` - Evidencias de ejecución

### Limpieza del repositorio
El repositorio no contiene builds, ejecutables ni archivos generados.

```bash
git ls-files | grep -E "(^build/|cmake-build|\.exe$|\.out$|\.o$|\.obj$|CMakeCache.txt|CMakeFiles|__pycache__)"
```


#### Compilación

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

#### Ejecución

```bash
echo "4 2 10
1 5
2 1
3 3
4 2
2 10
1 0
4 0
3 1
2 0
3 0" | ./build/best_performances
```

Salida esperada: 5 6 8 8 15 13 13 11 1 0

#### Pruebas con CTest

```bash
ctest --test-dir build --output-on-failure
```

#### Demo (estado interno visible)

```bash
./build/demo_best_performances
```

#### Declaración de autoría

Declaro que entiendo el código entregado, que puedo explicarlo, compilarlo, ejecutarlo y modificarlo sin ayuda externa durante la grabación. El repositorio entregado corresponde al trabajo mostrado en el video y no contiene builds, ejecutables ni archivos generados usados para aparentar funcionamiento.
