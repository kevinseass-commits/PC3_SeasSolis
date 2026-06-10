## PC3 - CC232

### Estudiante
- Nombre: Kevin Seas Solis
- Código: 20202164I
- Problema asignado: AtCoder ABC306 E - Best Performances
- Enlace oficial: https://atcoder.jp/contests/abc306/tasks/abc306_e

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

