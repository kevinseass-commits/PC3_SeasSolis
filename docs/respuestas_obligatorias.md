# Respuestas Obligatorias - PC3 CC232
## Estudiante: Kevin Seas Solis | 20202164I
## Problema: AtCoder ABC306 E - Best Performances

---

## Preguntas Comunes

**1. ¿Cuál es el problema exacto asignado?**
AtCoder ABC306 E - Best Performances. Se tiene una secuencia A de N elementos (inicialmente 0). Se aplican Q actualizaciones del tipo "cambia A[Xi] a Yi" y tras cada una se imprime la suma de los K elementos más grandes de A.

**2. ¿Qué recibe la entrada y qué produce la salida?**
Entrada: N, K, Q en la primera línea; luego Q pares (Xi, Yi). Salida: Q líneas, cada una con f(A) = suma de los K mayores después de la i-ésima actualización.

**3. ¿Cuál es la restricción que vuelve insuficiente una solución ingenua?**
N, Q ≤ 5×10⁵. La solución ingenua ordena A en cada query: O(Q × N log N) ≈ 5×10⁵ × 5×10⁵ × 20 ≈ 5×10¹², lo que excede el límite de 6 segundos. Se necesita O(Q log N).

**4. ¿Cuál sería la solución ingenua y cuál es su complejidad?**
La solución ingenua (ver `src/best_performances_naive.cpp`) ordena A descendentemente y suma los primeros K elementos tras cada update: O(N log N) por query → O(Q × N log N) total. Para N=Q=5×10⁵ esto es inviable.

**5. ¿Qué estructura de datos elegiste?**
Dos multisets (`top` y `rest`) que mantienen particionada la secuencia A: `top` contiene los K elementos mayores, `rest` el resto. La suma de `top` se mantiene en `sumTop`. Ver `include/TopKManager.h` y `src/best_performances.cpp`.

**6. ¿Qué estructura de la librería cc232 se parece más?**
`PQ_ComplHeap` de Semana 6 (en `include/cc232_semana6/PQ_ComplHeap.h`). La idea de mantener un heap con los K mejores elementos y balancear entre dos particiones es análoga al patrón de dos heaps estudiado en Semana 6. El `TopKManager` en `include/TopKManager.h` encapsula esta idea con la misma interfaz modular de cc232.

**7. ¿Qué operación domina el tiempo?**
La inserción y eliminación en `std::multiset` son O(log N). En cada update se hacen O(1) operaciones de este tipo, por lo que cada query cuesta O(log N). El rebalanceo es también O(log N) con O(1) intercambios.

**8. ¿Qué invariante mantiene tu estructura?**
- `|top| == min(K, cantidad_total_elementos)`
- Todo elemento en `top` ≥ todo elemento en `rest`
- `sumTop == suma exacta de los elementos en top`

Este invariante se verifica explícitamente con `checkInvariant()` en `include/TopKManager.h` línea ~44.

**9. ¿Dónde se actualiza ese invariante en el código?**
En `src/best_performances.cpp` dentro del loop de queries: primero se elimina `old_val` (líneas ~58-64), luego se inserta `y` en el lado correcto (líneas ~66-77), y finalmente `rebalance()` (línea ~79) restaura el invariante si quedó roto. `rebalance()` está definido en líneas ~45-57.

**10. ¿Qué caso borde puede romper una solución superficial?**
Cuando `old_val == new_val` (no-op), cuando se actualiza el índice que tiene el mínimo exacto de `top`, o cuando todos los elementos son 0. Si no se maneja que `old_val` puede estar en `rest` y no en `top`, se borrará el elemento equivocado.

**11. ¿Cómo manejas duplicados, empates o elementos obsoletos?**
Se usan `std::multiset` que permiten múltiples valores iguales. Cuando se busca para eliminar, se usa `.find()` que retorna un iterador a una sola ocurrencia y se borra solo esa. No hay lazy deletion porque multiset soporta duplicados de forma natural.

**12. ¿Cuál es la complejidad temporal por operación?**
O(log N) por update (operaciones de inserción/borrado en multiset + O(1) pasos de rebalanceo).

**13. ¿Cuál es la complejidad total?**
O((N + Q) log N). La inicialización inserta N ceros: O(N log N). Cada uno de los Q queries cuesta O(log N).

**14. ¿Cuál es la complejidad espacial?**
O(N): los dos multisets guardan en total N elementos (los N valores de A).

**15. ¿Qué parte del código sería más fácil de romper?**
La función `remove_value` en `TopKManager.h`: si se busca en `top` primero y no se encuentra pero tampoco se verifica en `rest`, se rompe el invariante silenciosamente. También el rebalanceo: si falta el `while` de intercambio final, pueden quedar elementos de `rest` mayores que el mínimo de `top`.

**16. ¿Qué alternativa de estructura existe y qué perderías con ella?**
Alternativa: Treap aumentado con suma acumulada (disponible en `include/cc232_semana6/Treap.h`). Ganaría O(log N) por query igualmente, pero la implementación es más compleja (hay que propagar `size` y `sum` en cada rotación). Con el Treap podría hacer consultas de rango ("suma de los K mayores") directamente sin mantener dos particiones.

**17. ¿Qué prueba propia escribiste?**
8 tests en `tests/test_best_performances.cpp`:
1. Muestra oficial del enunciado
2. Caso mínimo N=1, K=1
3. Todos ceros
4. Duplicados y empates
5. Verificación de invariante en cada paso
6. Comparación contra versión ingenua (reto transversal 4)
7. Prueba aleatoria pequeña con 50 operaciones (reto transversal 5)
8. Reto específico: sacar del top K y re-insertar

**18. ¿Qué cambiaste durante el bloque sin cortes?**
Durante la grabación: agregué el reto transversal 4 (comparación contra naive) y el reto transversal 5 (prueba aleatoria con seed 42, 50 operaciones, N=10, K=4). Recompilé con `cmake --build build` y ejecuté `ctest --test-dir build`.

**19. ¿Cómo sabes que el cambio no rompió la solución?**
`ctest` reporta 100% de tests pasados. La comparación contra naive en TEST 6 y la prueba aleatoria en TEST 7 son verificaciones independientes de corrección.

**20. ¿Qué demuestra que no es una solución de caja negra?**
`TopKManager.h` implementa manualmente los dos multisets, la lógica de `remove_value`, `insert_value` y `rebalance`, y `checkInvariant`. La conexión con cc232 está en la filosofía de dos-heaps de Semana 6 y en incluir `cc232_semana6/PQ_ComplHeap.h` como referencia estructural.

---

## Preguntas Específicas - Problema 29 (ABC306 E)

**1. ¿Qué estructura contiene los K mejores valores?**
El multiset `top` en `src/best_performances.cpp` (línea ~19). Siempre tiene exactamente `min(K, N)` elementos. La suma de sus elementos es `sumTop`, que se imprime tras cada update.

**2. ¿Cuándo se intercambian elementos entre estructuras?**
En `rebalance()`: cuando `|top| < K` y `rest` no está vacío, se mueve el mayor de `rest` a `top`. Adicionalmente, cuando se inserta un nuevo valor `y > min(top)`, se saca el mínimo de `top` a `rest` y se pone `y` en `top`. Esto garantiza que `top` siempre contenga los K mayores.

**3. ¿Dónde se actualiza la suma final?**
`sumTop` se actualiza en cada operación atómica de inserción/eliminación:
- Línea ~61 de `best_performances.cpp`: `sumTop -= old` al quitar de `top`.
- Línea ~70: `sumTop += y` al insertar en `top`.
- En `rebalance()` (líneas ~47-57): `sumTop += *it` al mover de `rest` a `top`, y `sumTop -= *top.begin()` al mover de `top` a `rest`.

---

## Retos Transversales Elegidos

**Reto 4 - Comparar contra versión ingenua (TEST 6 en `tests/test_best_performances.cpp`):**
Se ejecutan las mismas 10 operaciones en `BestPerf` (eficiente) y en `naiveSumK` (O(N log N)), comparando resultados. Todas coinciden.

**Reto 5 - Prueba aleatoria pequeña (TEST 7 en `tests/test_best_performances.cpp`):**
Con `std::mt19937_64 rng(42)`, N=10, K=4, 50 operaciones aleatorias: cada resultado eficiente se compara con el naive y el invariante se verifica con `checkInvariant()`. 0 fallos.
