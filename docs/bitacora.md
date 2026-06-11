# Bitácora de desarrollo - PC3

## 8 de junio de 2026
- Creé la estructura base del repositorio `PC3_SeasSolis`.
- Configuré las carpetas obligatorias: `include/`, `src/`, `tests/`, `demos/`, `docs/`, `resultados/`, `benchmark/`, `video/`.
- Configuré las carpetas de actividades previas: `Semana4/Actividad4-CC232/`, `Semana5/Actividad5-CC232/`, `Semana6/Actividad6-CC232/`.
- Configuré la carpeta `Practicas/practica-calificada3/`.
- Creé el archivo `.gitignore` para excluir builds, ejecutables y archivos temporales.
- Creé el `CMakeLists.txt` funcional.
- Completé la **Actividad 4** (Semana 4) con todos sus bloques.
- Completé la **Actividad 5** (Semana 5) con todos sus bloques.

## 9 de junio de 2026
- Creé y corregí el `README.md` según las observaciones de la PC2 - Creé `docs/bitacora.md` (este archivo).
- Subí los cambios a GitHub.


## 10 de junio de 2026
- Creé la estructura base de la **Actividad 6** (Semana 6).
- Completé el **Bloque 1** (Diagnóstico inicial):
  - Identifiqué los targets de demostraciones y pruebas.
  - Revisé los archivos incluidos en `Capitulo6.h`.
  - Comparé `Capitulo6.h` con `Capitulo10.h`.
  - Determiné las dependencias con Semana 5.
  - Identifiqué las estructuras: `PQ_ComplHeap` (prioridad pura), `BinarySearchTree` (búsqueda ordenada), `Treap` (búsqueda + prioridad).
- Completé el **Bloque 2** (Modificación de utilidades de heap completo):
  - Agregué funciones auxiliares `constexpr` en `PQ_ComplHeap_macro.h`:
    - `pqHasLeftChild`, `pqHasRightChild`, `pqIsLeaf`, `pqIsInternal`
  - Modifiqué `PQ_ComplHeap_percolateDown.h` para usar las nuevas funciones.
  - Respondí las preguntas teóricas sobre ventajas de `constexpr`, casos borde y condiciones de hoja.
  - Verifiqué que la complejidad se mantiene en O(log n).
- Subí los cambios a GitHub.


## 11 de junio de 2026
- Implementé `include/TopKManager.h`: clase que encapsula dos multisets (top y rest) con las operaciones `update()`, `checkInvariant()` y `debugPrint()`, inspirado en el patrón de PQ_ComplHeap de Semana 6.
- Implementé `src/best_performances.cpp`: solución completa O(Q log N) usando dos multisets directamente.
- Implementé `src/best_performances_naive.cpp`: versión ingenua O(Q × N log N) para comparación (reto transversal 4).
- Implementé `demos/demo_best_performances.cpp`: muestra el estado interno (top, rest, sumTop) en cada update y compara con la solución naive.
- Implementé `tests/test_best_performances.cpp` con 8 pruebas:
  - TEST 1: Muestra oficial del enunciado (10 updates, todos correctos).
  - TEST 2: Caso mínimo N=1, K=1.
  - TEST 3: Todos ceros, luego update.
  - TEST 4: Duplicados y empates.
  - TEST 5: Verificación explícita del invariante en cada paso.
  - TEST 6: Comparación contra naive (reto transversal 4).
  - TEST 7: Prueba aleatoria pequeña, 50 ops (reto transversal 5).
  - TEST 8: Reto específico - sacar del top K y re-insertar.
- Configuré `CMakeLists.txt` con 4 targets y CTest.
- Compilé con cmake + g++ 13.3.0, C++17: 0 errores, 0 warnings.
- Ejecuté ctest: 1/1 tests PASS.
- Generé evidencias en `resultados/`: ejecucion_pc3.txt, tests_pc3.txt, casos_borde.txt.
- Completé `docs/respuestas_obligatorias.md` con las 20 preguntas comunes y 3 preguntas específicas del problema 29.

## 12 de junio de 2026
- Terminé el README final y validé que toda la documentación de entrega esté completa y consistente.
- Realicé la última revisión del repositorio (`include/`, `src/`, `tests/`, `demos/`, `docs/`, `resultados/`, `video/`), asegurando que no haya carpetas ni archivos generados de compilación.
- Actualicé `docs/bitacora.md` para dejar constancia del cierre final y la preparación del envío.
- Preparé el directorio `video/` con el placeholder del enlace para el video de entrega y anoté los puntos clave que se presentarán.
- Confirmé que el repositorio ya está terminado y listo, solo falta entregar la práctica.
