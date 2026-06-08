## Actividad 5 - CC232

### Estudiante
- Kevin Seas Solis

### Bloque 1 - Núcleo conceptual

**1. Explica con tus palabras qué diferencia hay entre un árbol binario enlazado y un árbol binario almacenado implícitamente en un arreglo.**

- **Árbol binario enlazado:** Cada nodo es un objeto independiente con punteros a sus hijos y padre. La memoria se asigna dinámicamente. Ventaja: puede crecer sin redimensionamiento, fácil de entender. Desventaja: sobrecarga de memoria por punteros, peor localidad de caché.
- **Árbol binario implícito en arreglo:** Se almacena en un arreglo contiguo usando fórmulas: hijo izquierdo = `2*i+1`, hijo derecho = `2*i+2`, padre = `(i-1)/2`. Ventaja: excelente localidad de caché, sin sobrecarga de punteros. Desventaja: tamaño fijo o requiere redimensionamiento costoso, difícil representar árboles no completos con desperdicio de espacio.

**2. Explica qué información guarda un BinNode: dato, padre, hijo izquierdo, hijo derecho y altura.**

En `BinNode.h`, cada nodo guarda:
- `data`: el valor almacenado.
- `parent`: puntero al nodo padre (`nullptr` si es raíz).
- `left`: puntero al hijo izquierdo (`nullptr` si no existe).
- `right`: puntero al hijo derecho (`nullptr` si no existe).
- `height`: altura del nodo (hoja tiene altura 0, nullptr tiene altura -1).

**3. Explica por qué el puntero parent permite implementar operaciones como succ(), pred() y actualización ascendente de alturas.**

- **`succ()` (sucesor inorden):** Si el nodo tiene hijo derecho, se baja por izquierda hasta el fondo. Si no, se sube mientras sea hijo derecho; el padre encontrado es el sucesor. `parent` permite subir hacia la raíz.
- **`pred()` (predecesor inorden):** Análogo, pero con hijo izquierdo o subiendo mientras sea hijo izquierdo.
- **Actualización ascendente de alturas:** `updateHeightAbove(node)` sube desde el nodo hacia la raíz actualizando la altura de cada ancestro con `height = 1 + max(left.height, right.height)`. Sin `parent`, habría que recorrer recursivamente o almacenar un camino auxiliar.

**4. Explica qué responsabilidad tiene BinTree frente a BinNode.**

- `BinTree` administra el árbol completo: raíz (`root_`), tamaño (`size_`).
- Proporciona operaciones de alto nivel: insertar raíz, insertar hijos izquierdo/derecho, adjuntar subárboles (`attachAsLC/RC`), eliminar subárbol (`removeSubtree`), separar subárbol (`secede`), recorridos globales.
- Se encarga de actualizar alturas hacia arriba (`updateHeightAbove`) y destruir los nodos (`clear()`).
- `BinNode` gestiona las relaciones locales (padre, hijos, altura) y operaciones individuales (insertar hijo, consultas).

**5. Explica qué agrega BinaryTree sobre la infraestructura base de BinTree.**

`BinaryTree` añade:
- **Navegación:** `depth()`, `height()`, `subtreeSize()`
- **Iteradores inorden:** `begin()`, `end()`, `nextNode()`, `prevNode()` basados en `succ()` y `pred()`
- **Recorridos en orden por sucesor/predecesor:** `iterateBySuccessor()`, `iterateByPredecessor()`
- **Representación ASCII:** `asciiArt()` para visualizar el árbol
- **Operadores de iteración** sobre nodos y valores

**6. Explica qué propiedad adicional convierte un árbol binario en un BinarySearchTree.**

Propiedad BST: para cada nodo `u`, todo valor en el subárbol izquierdo es **menor** que `u.data`, y todo valor en el subárbol derecho es **mayor** que `u.data`. Los duplicados se manejan según política (generalmente no se permiten).

**7. Explica qué propiedad adicional convierte un arreglo en un BinaryHeap mínimo.**

Propiedad de min-heap: para cada nodo `i`, `data[i] ≤ data[left(i)]` y `data[i] ≤ data[right(i)]`. Es decir, el padre es menor o igual que sus hijos (si existen). El mínimo está siempre en la raíz (`data[0]`).

**8. Compara la propiedad de orden de un BST con la propiedad de prioridad de un heap.**

| Propiedad | BST | Heap mínimo |
|-----------|-----|-------------|
| **Relación** | Izquierda < Nodo < Derecha | Padre ≤ Hijos |
| **Orden parcial** | Orden total (por valor) | Orden parcial (solo prioridad) |
| **Mínimo** | No necesariamente en raíz (está más a la izquierda) | Sí, en raíz |
| **Búsqueda** | O(h) eficiente | O(n) (no tiene orden de búsqueda) |
| **Recorrido inorden** | Da secuencia ordenada | No tiene sentido (sin orden) |
| **Uso** | Diccionarios, búsqueda por clave | Colas de prioridad |

**9. Explica por qué un recorrido inorden de un BST produce una secuencia ordenada.**

Por la propiedad BST: todo valor del subárbol izquierdo < nodo < todo valor del subárbol derecho. El recorrido inorden visita: subárbol izquierdo (ordenado) → nodo → subárbol derecho (ordenado). Por inducción, la secuencia completa es creciente.

**10. Explica por qué un heap no permite, por sí solo, recorrer los elementos en orden sin destruir o copiar la estructura.**

En un heap, la propiedad solo garantiza que el padre es menor que los hijos, pero no hay relación de orden entre nodos de diferentes ramas. Por ejemplo, en un min-heap, el hijo izquierdo y el hijo derecho no tienen orden entre sí. Para recorrer en orden ascendente, se debe extraer repetidamente la raíz (destruyendo el heap) o copiar la estructura y extraer (O(n log n) con memoria extra).


### Bloque 2 - Navegación, altura, profundidad y tamaño

**1. En BinNode, explica qué significan hasLeft(), hasRight(), isRoot(), isLeaf(), isLeftChild() e isRightChild().**

| Método | Significado | Implementación en `BinNode.h` |
|--------|-------------|------------------------------|
| `hasLeft()` | Verifica si el nodo tiene hijo izquierdo | `return left != nullptr;` |
| `hasRight()` | Verifica si el nodo tiene hijo derecho | `return right != nullptr;` |
| `isRoot()` | Verifica si el nodo es la raíz (no tiene padre) | `return parent == nullptr;` |
| `isLeaf()` | Verifica si el nodo es hoja (no tiene hijos) | `return left == nullptr && right == nullptr;` |
| `isLeftChild()` | Verifica si el nodo es hijo izquierdo de su padre | `return parent != nullptr && parent->left == this;` |
| `isRightChild()` | Verifica si el nodo es hijo derecho de su padre | `return parent != nullptr && parent->right == this;` |

**2. Explica el caso en que succ() baja al subárbol derecho y luego busca el nodo más a la izquierda.**

Cuando el nodo tiene hijo derecho (`right != nullptr`), el sucesor inorden está dentro del subárbol derecho. Se baja al hijo derecho y luego se desciende por la izquierda repetidamente hasta el nodo más a la izquierda. Este nodo es el menor valor del subárbol derecho, y por lo tanto el inmediatamente mayor que el nodo actual.

```cpp
if (right != nullptr) {
    s = right;
    while (s->left != nullptr) {
        s = s->left;
    }
    return s;
}
**3. Explica el caso en que succ() sube por los ancestros hasta encontrar el primer giro hacia la izquierda.

Cuando el nodo no tiene hijo derecho, el sucesor debe estar entre sus ancestros. Se sube mientras el nodo actual sea hijo derecho. Cuando se encuentra un nodo que es hijo izquierdo de su padre, ese padre es el sucesor. Esto funciona porque si u es hijo izquierdo, su padre es mayor que todo el subárbol izquierdo.

cpp
while (s->isRightChild()) {
    s = s->parent;
}
return s->parent;
**4. Explica simétricamente cómo debe funcionar pred().

pred() (predecesor inorden) es el simétrico de succ():

Caso con hijo izquierdo: Baja al hijo izquierdo y luego desciende por la derecha hasta el nodo más a la derecha (el mayor valor del subárbol izquierdo).

Caso sin hijo izquierdo: Sube mientras el nodo sea hijo izquierdo. Cuando encuentra un nodo que es hijo derecho, su padre es el predecesor.

cpp
if (left != nullptr) {
    s = left;
    while (s->right != nullptr) {
        s = s->right;
    }
    return s;
}
while (s->isLeftChild()) {
    s = s->parent;
}
return s->parent;
**5. Dibuja un árbol de al menos 7 nodos y marca el sucesor y predecesor inorden de tres nodos distintos.

text
Árbol:
        8
       / \
      3   10
     / \    \
    1   6    14
       / \   /
      4   7 12

Inorden: 1, 3, 4, 6, 7, 8, 10, 12, 14

Sucesores y predecesores:
- Nodo 3: sucesor = 4, predecesor = 1
- Nodo 6: sucesor = 7, predecesor = 4
- Nodo 10: sucesor = 12, predecesor = 8
- Nodo 14: sucesor = nullptr (no tiene), predecesor = 12
**6. Explica qué calcula depth(u) y por qué puede implementarse subiendo por parent.

depth(u) calcula la distancia (número de aristas) desde la raíz hasta el nodo u. Se implementa subiendo por parent porque la profundidad es el número de ancestros que tiene el nodo. Al subir desde u hasta la raíz, contando los pasos, se obtiene la profundidad. La implementación en BinaryTree.h es:

cpp
int depth(const Node* node) const {
    int d = 0;
    while (node != nullptr && node != root_) {
        node = node->parent;
        ++d;
    }
    return d;
}
**7. Explica qué calcula height(u) y por qué suele implementarse bajando recursivamente por los hijos.

height(u) calcula la máxima distancia desde el nodo u hasta una hoja de su subárbol. Se implementa recursivamente porque la altura depende de las alturas de los hijos: height(u) = 1 + max(height(left), height(right)). El caso base es nullptr con altura -1. Implementación en BinaryTree.h:

cpp
int height(const Node* node) const {
    if (node == nullptr) return -1;
    const int lh = height(node->left);
    const int rh = height(node->right);
    return 1 + (lh > rh ? lh : rh);
}
**8. Explica qué calcula subtreeSize(u).

subtreeSize(u) calcula el número total de nodos en el subárbol enraizado en u. Incluye a u y a todos sus descendientes. Implementación en BinNode.h:

cpp
std::size_t size() const {
    const std::size_t ls = (left == nullptr) ? 0U : left->size();
    const std::size_t rs = (right == nullptr) ? 0U : right->size();
    return 1U + ls + rs;
}
**9. Demuestra que para todo nodo u se cumple depth(u) + height(u) <= height(T).

depth(u) es la distancia desde la raíz hasta u.

height(u) es la distancia desde u hasta la hoja más profunda de su subárbol.

height(T) es la distancia desde la raíz hasta la hoja más profunda de todo el árbol.

La suma depth(u) + height(u) es la longitud del camino desde la raíz hasta la hoja más profunda del subárbol de u. Este camino no puede ser más largo que el camino más largo del árbol completo (height(T)). Por lo tanto, depth(u) + height(u) ≤ height(T).

**10. Indica la condición necesaria y suficiente para que se alcance la igualdad anterior.

La igualdad depth(u) + height(u) = height(T) se alcanza si y solo si existe una hoja en el subárbol de u que se encuentra en el camino de la hoja más profunda del árbol completo. Es decir, u es un ancestro de alguna hoja de máxima profundidad del árbol. Equivalentemente, el nodo u está en el camino desde la raíz hasta la hoja más profunda.


### Bloque 3 - Recorridos y trazado guiado

#### Tabla de recorridos

Para un árbol de prueba con raíz 8, hijos izquierdo 3 y derecho 10, etc. (árbol usado en el Bloque 2):

Árbol:
        8
       / \
      3   10
     / \    \
    1   6    14
       / \   /
      4   7 12

text

| Recorrido | Versión revisada | Estructura auxiliar usada | Secuencia producida | Argumento de correctitud y costo |
|-----------|-----------------|--------------------------|---------------------|----------------------------------|
| preorden recursivo | `travPre` (recursivo) | Pila de llamadas (implícita) | 8, 3, 1, 6, 4, 7, 10, 14, 12 | Correctitud: visita nodo, luego izquierda, luego derecha. Costo: O(n) tiempo, O(h) espacio (pila de llamadas). |
| preorden iterativo | `travPreIterative2` (con stack) | `std::stack<Node*>` explícita | 8, 3, 1, 6, 4, 7, 10, 14, 12 | Correctitud: apila derecha primero, luego izquierda para que izquierda se procese primero. Costo: O(n) tiempo, O(h) espacio auxiliar. |
| inorden recursivo | `travInRecursive` | Pila de llamadas (implícita) | 1, 3, 4, 6, 7, 8, 10, 12, 14 | Correctitud: visita izquierda, luego nodo, luego derecha. Costo: O(n) tiempo, O(h) espacio. |
| inorden iterativo #1 | `travInIterative1` (bajar por izquierda apilando) | `std::stack<Node*>` explícita | 1, 3, 4, 6, 7, 8, 10, 12, 14 | Correctitud: baja por izquierda apilando, luego desapila, visita, va a derecha. Costo: O(n) tiempo, O(h) espacio. |
| inorden iterativo #2 | `travInIterative2` (con parent y prev) | Sin pila auxiliar (usa parent) | 1, 3, 4, 6, 7, 8, 10, 12, 14 | Correctitud: usa `prev` y `curr` para decidir movimiento (desde padre, desde izquierda, desde derecha). Costo: O(n) tiempo, O(1) espacio adicional. |
| inorden iterativo #3 | `travInIterative3` (usando succ()) | Sin pila auxiliar (usa succ()) | 1, 3, 4, 6, 7, 8, 10, 12, 14 | Correctitud: empieza en `leftmost()` y avanza por `succ()` hasta el final. Costo: O(n) tiempo, O(1) espacio adicional (cada `succ()` es O(h) en el peor caso, pero amortizado O(1)). |
| postorden recursivo | `travPost` (recursivo) | Pila de llamadas (implícita) | 1, 4, 7, 6, 3, 12, 14, 10, 8 | Correctitud: visita izquierda, luego derecha, luego nodo. Costo: O(n) tiempo, O(h) espacio. |
| postorden iterativo | `travPostIterative` (dos pilas) | `std::stack<Node*>` (dos pilas) | 1, 4, 7, 6, 3, 12, 14, 10, 8 | Correctitud: primera pila para recorrido modificado, segunda pila para invertir orden. Costo: O(n) tiempo, O(n) espacio auxiliar en el peor caso. |
| recorrido por niveles | `travLevel` (BFS) | `std::queue<Node*>` | 8, 3, 10, 1, 6, 14, 4, 7, 12 | Correctitud: encola raíz, luego desencola, visita, encola hijos. Costo: O(n) tiempo, O(w) espacio donde w es el ancho máximo del árbol. |


#### Respuestas

**1. ¿Qué significa visitar un nodo en preorden?**

Visitar un nodo en preorden significa procesarlo **antes** de visitar sus subárboles izquierdo y derecho. El orden es: nodo actual → subárbol izquierdo → subárbol derecho (VLR). Es útil para crear una copia del árbol o para serialización.

**2. ¿Qué significa visitar un nodo en inorden?**

Visitar un nodo en inorden significa procesarlo **entre** la visita de su subárbol izquierdo y su subárbol derecho. El orden es: subárbol izquierdo → nodo actual → subárbol derecho (LVR). En un BST, produce la secuencia ordenada de los valores.

**3. ¿Qué significa visitar un nodo en postorden?**

Visitar un nodo en postorden significa procesarlo **después** de visitar sus subárboles izquierdo y derecho. El orden es: subárbol izquierdo → subárbol derecho → nodo actual (LRV). Es útil para liberar memoria (destruir árbol) o para evaluar expresiones.

**4. ¿Qué significa visitar un árbol por niveles?**

Visitar un árbol por niveles significa procesar los nodos **capa por capa** (breadth-first), desde la raíz hacia abajo, y de izquierda a derecha dentro de cada nivel. Es útil para encontrar la distancia mínima a un nodo o para representaciones gráficas.

**5. ¿Por qué los recorridos recursivos tienen tiempo O(n)?**

Porque cada nodo del árbol se visita **exactamente una vez**. La recursión hace una llamada por nodo, y el trabajo realizado por nodo (la visita) es O(1). Por lo tanto, el tiempo total es O(n).

**6. ¿Por qué las versiones iterativas también tienen tiempo O(n)?**

Por la misma razón: cada nodo se visita exactamente una vez. Aunque usan estructuras auxiliares (pilas o colas) para controlar el flujo, cada nodo entra y sale de la estructura auxiliar una sola vez, dando un costo total O(n).

**7. ¿Cuál es la memoria auxiliar de un recorrido recursivo en un árbol balanceado?**

En un árbol balanceado, la altura es `h = O(log n)`. La pila de llamadas recursivas tiene un tamaño proporcional a la altura, por lo que la memoria auxiliar es **O(log n)**.

**8. ¿Cuál es la memoria auxiliar de un recorrido recursivo en un árbol degenerado?**

En un árbol degenerado (como una cadena), la altura es `h = O(n)`. La pila de llamadas recursivas puede llegar a tener hasta `n` niveles, por lo que la memoria auxiliar es **O(n)**.

**9. ¿Qué diferencia hay entre usar una pila explícita y usar la pila de llamadas?**

| Aspecto | Pila de llamadas (recursivo) | Pila explícita (iterativo) |
|---------|------------------------------|---------------------------|
| Control | Lo maneja el sistema | Lo maneja el programador |
| Riesgo | Desbordamiento de pila para árboles degenerados | Controlado por el programador |
| Claridad | Código más corto y legible | Código más largo pero evita recursión profunda |
| Eficiencia | Puede tener sobrecarga por llamadas a función | Generalmente más eficiente en espacio y tiempo |

**10. ¿Por qué la cola del recorrido por niveles puede crecer mucho más en un árbol completo que en un árbol degenerado?**

En un árbol completo, el último nivel puede tener hasta `n/2` nodos (para un árbol binario completo). La cola del BFS puede llegar a tener ese ancho máximo. En un árbol degenerado (cadena), solo hay un nodo por nivel, por lo que la cola nunca crece más allá de 1. Por lo tanto, el espacio auxiliar en BFS es **O(w)**, donde `w` es el ancho máximo, que puede ser `O(n)` en un árbol completo.


### Bloque 4 - Demostración: evidencia observable

#### Tabla de demos

| Archivo | Salida u observable importante | Idea estructural | Argumento de costo, espacio o diseño |
|---------|-------------------------------|------------------|--------------------------------------|
| demo_binary_tree.cpp | Secuencias de preorden, inorden, postorden, niveles, ASCII | Árbol binario enlazado con `BinNode` | Recorridos O(n) tiempo, O(h) espacio |
| demo_bst.cpp | Inorden ordenado, búsquedas `findEQ`, `lowerBound`, `upperBound`, rotaciones | BST con propiedad izquierda < nodo < derecha | Búsqueda O(h), inserción O(h), eliminación O(h) |
| demo_heap.cpp | Mínimo en raíz, secuencia extraída ordenada, diferencia `add()` vs `heapify()` | Min-heap en arreglo implícito | `add()` O(log n), `remove()` O(log n), `heapify()` O(n) |
| demo_capitulo5_panorama.cpp | Comparación: árbol enlazado (ASCII), BST (ordenado), heap (prioridad) | Integración de las tres estructuras | Diferentes propósitos: navegación, búsqueda, prioridad |

#### Respuestas

**1. En demo_binary_tree.cpp, ¿qué salida permite verificar que los recorridos visitan los nodos en el orden esperado?**

Las secuencias impresas de preorden, inorden, postorden y niveles permiten verificar el orden esperado. Por ejemplo, para el árbol construido, el inorden debe ser creciente.

**2. ¿Qué parte de la demo permite defender que succ() y pred() respetan el orden inorden?**

La iteración que recorre el árbol usando `firstNode()` y `succ()` (o `iterateBySuccessor()`) produce la secuencia inorden. También se muestra el sucesor y predecesor de un nodo específico.

**3. ¿Qué evidencia produce la representación ASCII del árbol?**

La función `asciiArt()` produce una representación gráfica con caracteres ASCII, mostrando la jerarquía y las conexiones entre nodos.

**4. En demo_bst.cpp, ¿qué observable permite defender que el inorden del BST queda ordenado?**

La salida `printVector("BST inorden", bst.inorder())` muestra la secuencia ordenada de los valores insertados.

**5. ¿Qué operaciones de búsqueda se distinguen mejor en la demo del BST?**

- `findEQ(5)`: búsqueda exacta.
- `lowerBound(9)`: devuelve el menor valor ≥ 9.
- `upperBound(8)`: devuelve el menor valor > 8.
- `findLast(9)`: devuelve el último nodo visitado durante la búsqueda.

**6. En demo_heap.cpp, ¿qué salida permite defender que el mínimo queda en la raíz?**

`heap.top()` después de construir el heap debe devolver el menor valor (1). También la extracción repetida con `remove()` produce la secuencia ordenada.

**7. ¿Qué evidencia permite distinguir entre insertar con add() y construir con heapify()?**

- `heapify()` construye el heap directamente desde un vector en O(n).
- `add()` inserta elementos uno por uno con `bubbleUp`. La demo muestra la diferencia en la estructura resultante.

**8. En demo_capitulo5_panorama.cpp, ¿qué comparación resume mejor la semana?**

La demo muestra:
- Árbol enlazado (`BinaryTree`): recorridos y navegación.
- BST (`BinarySearchTree`): búsqueda ordenada (`find`, `lowerBound`, `upperBound`).
- Heap (`BinaryHeap`): prioridad (`top`, `add`, `remove`).

Cada estructura tiene un propósito diferente.


### Bloque 5 - Pruebas públicas, pruebas internas e invariantes

**1. ¿Qué operaciones del BST valida la prueba pública?**

Valida: `add()`, `inorder()` (recursivo y 3 versiones iterativas), `findEQ()`, `find()` (lowerBound), `lowerBound()`, `upperBound()`, `minNode()`, `maxNode()`, `isBST()`, `remove()`, `contains()`, `checkParentLinks()`.

**2. ¿Qué casos validan que el BST no acepta duplicados?**

La prueba intenta insertar un valor duplicado (ej: `add(5)` después de que ya existe) y verifica que devuelve `false`. También verifica que `contains(5)` sigue siendo `true` y que el inorden no tiene repetidos.

**3. ¿Qué se verifica al comparar el inorden recursivo con las versiones iterativas?**

Se verifica que las cuatro versiones (`Recursive`, `Iterative1`, `Iterative2`, `Iterative3`) producen **exactamente la misma secuencia ordenada**. Esto demuestra que todas las implementaciones son correctas.

**4. ¿Qué se espera de findEQ(8) en la prueba pública?**

`findEQ(8)` debe devolver un puntero al nodo con valor `8`. Si se busca un valor que no existe (ej: `findEQ(99)`), debe devolver `nullptr`.

**5. ¿Qué se espera de lowerBound(9) y upperBound(8)?**

- `lowerBound(9)`: devuelve el menor valor ≥ 9. En el árbol con {1,3,4,5,6,7,8,10,12}, devuelve `10`.
- `upperBound(8)`: devuelve el menor valor > 8. En el mismo árbol, devuelve `10`.

**6. ¿Qué propiedad se valida con isBST()?**

`isBST()` verifica recursivamente que para cada nodo, todo valor en el subárbol izquierdo sea menor que el nodo, y todo valor en el subárbol derecho sea mayor que el nodo. También verifica que los `parent` links sean consistentes con `checkParentLinks()`.

**7. ¿Qué se valida después de eliminar un nodo con remove()?**

Se verifica que:
- El valor eliminado ya no existe (`!contains(3)`).
- El inorden sigue ordenado.
- Los `parent` links siguen siendo correctos (`checkParentLinks()`).
- La propiedad BST se mantiene (`isBST()`).

**8. ¿Qué valida checkParentLinks() después de borrar, separar o adjuntar subárboles?**

`checkParentLinks()` verifica que para cada nodo, su puntero `parent` apunte al nodo correcto. Esto es crítico porque las operaciones de adjunción (`attachAsLC/RC`), separación (`secede`) y eliminación (`removeSubtree`) modifican los enlaces.

**9. ¿Qué operaciones del heap valida la prueba pública?**

Valida: `isHeap()` (propiedad de heap), `heapify()` (construcción en O(n)), `add()` (con `bubbleUp`), `remove()` (con `trickleDown`), `isHeapArray()` (verificar si un vector es heap) y que la secuencia extraída con `remove()` repetido está ordenada.

**10. ¿Qué demuestra extraer repetidamente de un min-heap hasta vaciarlo?**

Demuestra que un min-heap implementa correctamente una cola de prioridad: extraer repetidamente la raíz produce los elementos en **orden ascendente** (no decreciente). Esto valida la propiedad de heap y la correctitud de `remove()`.

**11. ¿Qué operaciones de BinTree se validan con attachAsRC, secede y removeSubtree?**

- `attachAsRC`: adjuntar un subárbol como hijo derecho, verifica tamaño y que el árbol donante quede vacío.
- `secede`: separar un subárbol, verifica que el árbol original pierda los nodos y el nuevo árbol los conserve.
- `removeSubtree`: eliminar un subárbol completo, verifica que los nodos se destruyan y el tamaño se actualice.

**12. ¿Qué agregan las pruebas internas respecto a rotaciones, bubbleUp, trickleDown, profundidad, altura, sucesor y predecesor?**

Las pruebas internas agregan:
- **Rotaciones:** `rotateLeft` y `rotateRight` preservan la propiedad BST y la secuencia inorden.
- **BubbleUp/TrickleDown:** Verifican que `add()` y `remove()` mantienen la propiedad de heap.
- **Profundidad y altura:** `depth()`, `height()`, `subtreeSize()`.
- **Sucesor y predecesor:** `succ()` y `pred()` para navegación inorden.

**13. ¿Qué sí demuestra pasar las pruebas públicas?**

Que la estructura se comporta correctamente en los **casos específicos probados** (inserciones, eliminaciones, búsquedas, recorridos). También que las invariantes básicas se mantienen.

**14. ¿Qué no demuestra pasar las pruebas públicas?**

No demuestra:
- **Correctitud universal:** solo casos probados.
- **Eficiencia:** no mide tiempos ni complejidad.
- **Comportamiento con casos extremos** (miles de nodos, valores repetidos según política).
- **Costo amortizado** de operaciones.
- **Ausencia de pérdidas de memoria.**

**15. ¿Por qué una defensa correcta debe mencionar invariantes y complejidad además de resultados observables?**

Porque pasar pruebas no garantiza que la estructura sea eficiente ni que funcione en todos los casos. Explicar invariantes (propiedad BST, propiedad heap, actualización de alturas, enlaces parent) demuestra comprensión profunda. Explicar complejidad (O(log n) esperado, O(n) en el peor caso para BST no balanceado) muestra análisis algorítmico riguroso.


### Bloque 6 - Lectura cercana: BinNode, BinTree y BinaryTree

**1. En BinNode, ¿qué invariantes deben mantenerse entre parent, left y right?**

- Si `left != nullptr`, entonces `left->parent == this`.
- Si `right != nullptr`, entonces `right->parent == this`.
- Si `parent != nullptr`, entonces `this` debe ser `parent->left` o `parent->right`.
- Estas invariantes garantizan la consistencia del árbol y permiten operaciones como `succ()`, `pred()` y `updateHeightAbove()`.

**2. ¿Por qué insertAsLC e insertAsRC deben rechazar una inserción cuando el hijo correspondiente ya existe?**

Para mantener la invariante de que cada nodo tiene **como máximo** un hijo izquierdo y un hijo derecho. Si se permitiera sobrescribir, se perdería el subárbol existente y se violarían los invariantes estructurales.

**3. Explica cómo size() de BinNode recorre el subárbol.**

```cpp
std::size_t size() const {
    const std::size_t ls = (left == nullptr) ? 0U : left->size();
    const std::size_t rs = (right == nullptr) ? 0U : right->size();
    return 1U + ls + rs;
}
Recorre recursivamente el subárbol izquierdo y derecho, sumando 1 por cada nodo (caso base: nodo nulo devuelve 0).

**4. Explica cómo funcionan leftmost() y rightmost()**

leftmost(): baja por left repetidamente hasta el último nodo a la izquierda. Devuelve el nodo más a la izquierda del subárbol.

rightmost(): baja por right repetidamente hasta el último nodo a la derecha. Devuelve el nodo más a la derecha del subárbol.

**5. Explica paso a paso cómo funciona succ().**

cpp
Node* succ() {
    Node* s = this;
    if (right != nullptr) {
        s = right;
        while (s->left != nullptr) {
            s = s->left;
        }
        return s;
    }
    while (s->isRightChild()) {
        s = s->parent;
    }
    return s->parent;
}
Paso a paso:

Si tiene hijo derecho: baja al hijo derecho, luego baja por izquierda hasta el fondo → ese es el sucesor.

Si no tiene hijo derecho: sube mientras sea hijo derecho. Cuando deje de serlo, el padre es el sucesor.

Si el nodo es el último inorden, devuelve nullptr (el parent será nullptr).

**6. Explica paso a paso cómo funciona pred().**

cpp
Node* pred() {
    Node* s = this;
    if (left != nullptr) {
        s = left;
        while (s->right != nullptr) {
            s = s->right;
        }
        return s;
    }
    while (s->isLeftChild()) {
        s = s->parent;
    }
    return s->parent;
}
Paso a paso:

Si tiene hijo izquierdo: baja al hijo izquierdo, luego baja por derecha hasta el fondo → ese es el predecesor.

Si no tiene hijo izquierdo: sube mientras sea hijo izquierdo. Cuando deje de serlo, el padre es el predecesor.

Si el nodo es el primero inorden, devuelve nullptr.

**7. En BinTree, ¿qué papel cumplen root_ y size_?**

root_: puntero al nodo raíz del árbol. Si el árbol está vacío, root_ == nullptr.

size_: número total de nodos en el árbol. Se actualiza en cada inserción, adjunción, separación o eliminación.

**8. Explica qué hace updateHeight(Node*).**

cpp
int updateHeight(Node* node) {
    if (node == nullptr) return -1;
    node->height = 1 + std::max(stature(node->left), stature(node->right));
    return node->height;
}
Actualiza la altura del nodo basándose en las alturas de sus hijos. Se usa después de inserciones o eliminaciones.

**9. Explica qué hace updateHeightAbove(Node*) y por qué sube hacia la raíz.**

cpp
void updateHeightAbove(Node* node) {
    while (node != nullptr) {
        updateHeight(node);
        node = node->parent;
    }
}
Sube desde el nodo hasta la raíz actualizando la altura de cada ancestro. Esto es necesario porque la inserción o eliminación de un nodo solo afecta las alturas de sus ancestros.

**10. Explica cómo attachAsLC o attachAsRC transfieren un subárbol desde un árbol hacia otro.**

cpp
parent->left = subtree.root_;
subtree.root_->parent = parent;
size_ += subtree.size_;
subtree.root_ = nullptr;
subtree.size_ = 0;
Conecta la raíz del subárbol como hijo del nodo padre.

Actualiza el tamaño del árbol receptor.

Vacía el árbol donante (no destruye los nodos, los transfiere).

**11. Explica qué diferencia hay entre removeSubtree y secede.**

Operación	Efecto	Destruye nodos?
removeSubtree(node)	Elimina el subárbol enraizado en node	
secede(node)	Corta el subárbol y lo devuelve como nuevo árbol	
**12. Explica por qué secede no debe destruir los nodos desprendidos.**

Porque secede devuelve un nuevo árbol que contiene esos nodos. Si se destruyeran, el nuevo árbol quedaría inválido. La transferencia de propiedad es segura: el árbol original pierde los nodos, pero el nuevo árbol los obtiene.

**13. Explica por qué removeSubtree sí debe liberar nodos.**

Porque removeSubtree elimina definitivamente el subárbol. Si no liberara la memoria, causaría pérdidas de memoria (memory leaks).

**14. Explica qué verifica checkParentLinks().**

Verifica que para cada nodo del árbol, el puntero parent sea consistente con los punteros left y right de sus hijos. Recorre recursivamente el árbol y comprueba:

Si node->left != nullptr, entonces node->left->parent == node.

Si node->right != nullptr, entonces node->right->parent == node.

También verifica que la raíz tenga parent == nullptr.

**15. En BinaryTree, explica cómo se implementan firstNode, lastNode, nextNode y prevNode.**

firstNode(): devuelve el nodo más a la izquierda (mínimo inorden) llamando a root_->leftmost().

lastNode(): devuelve el nodo más a la derecha (máximo inorden) llamando a root_->rightmost().

nextNode(node): devuelve node->succ().

prevNode(node): devuelve node->pred().

**16. Explica por qué un iterador basado en succ() produce recorrido inorden.**

Porque el iterador comienza en firstNode() (el mínimo inorden) y avanza usando succ(), que siempre devuelve el siguiente nodo en el orden inorden. Al llegar al final, succ() devuelve nullptr.

**17. Explica qué aporta asciiArt() para depuración y sustentación.**

asciiArt() genera una representación gráfica del árbol en texto, mostrando:

La raíz.

Las ramas (┌──, └──, │).

La jerarquía entre nodos.

Es útil para:

Depuración: Visualizar la estructura del árbol y verificar conexiones.

Sustentación: Mostrar al profesor la forma del árbol sin herramientas externas.


### Bloque 7 - Árbol binario de búsqueda: búsqueda, eliminación y rotaciones

**1. Define formalmente la propiedad BST.**

Un árbol binario es un **Binary Search Tree (BST)** si para cada nodo `u`:
- Todos los nodos en el subárbol izquierdo de `u` tienen valor **menor** que `u.data`.
- Todos los nodos en el subárbol derecho de `u` tienen valor **mayor** que `u.data`.
- Esta propiedad se cumple recursivamente en todos los subárboles.

**2. Explica por qué el recorrido inorden de un BST debe producir una secuencia no decreciente.**

Por la propiedad BST: subárbol izquierdo (menores) → nodo → subárbol derecho (mayores). Por inducción, el recorrido inorden visita los valores en orden creciente. Si no se permiten duplicados, la secuencia es estrictamente creciente.

**3. Explica la diferencia entre find, findEQ, lowerBound y upperBound.**

| Operación | Descripción | Valor devuelto |
|-----------|-------------|----------------|
| `findEQ(x)` | Búsqueda exacta | Nodo con valor `x` o `nullptr` |
| `find(x)` | Sinónimo de `lowerBound(x)` | Nodo con el menor valor ≥ `x` |
| `lowerBound(x)` | Límite inferior | Nodo con el menor valor ≥ `x` |
| `upperBound(x)` | Límite superior | Nodo con el menor valor > `x` |

**4. Explica por qué findEQ(x) puede fallar aunque lowerBound(x) no falle.**

`findEQ(x)` solo tiene éxito si `x` existe exactamente en el árbol. `lowerBound(x)` puede devolver un candidato aunque `x` no exista, siempre que haya algún valor ≥ `x`. Por ejemplo, en un árbol con {1,3,5}, `findEQ(2)` falla (devuelve `nullptr`), pero `lowerBound(2)` devuelve el nodo con valor `3`.

**5. Construye manualmente el BST que se obtiene al insertar: 7, 3, 10, 1, 5, 8, 12, 4, 6.**

arbol:
        7
       / \
      3   10
     / \  / \
    1  5 8  12
      / \
     4   6

**Proceso de inserción paso a paso:**

1. Insertar 7 → raíz
2. Insertar 3 → izquierda de 7
3. Insertar 10 → derecha de 7
4. Insertar 1 → izquierda de 3
5. Insertar 5 → derecha de 3
6. Insertar 8 → izquierda de 10
7. Insertar 12 → derecha de 10
8. Insertar 4 → izquierda de 5
9. Insertar 6 → derecha de 5

**6. Escribe el inorden, preorden, postorden y recorrido por niveles de ese árbol.**

| Recorrido | Secuencia |
|-----------|-----------|
| **Inorden** | 1, 3, 4, 5, 6, 7, 8, 10, 12 |
| **Preorden** | 7, 3, 1, 5, 4, 6, 10, 8, 12 |
| **Postorden** | 1, 4, 6, 5, 3, 8, 12, 10, 7 |
| **Por niveles** | 7, 3, 10, 1, 5, 8, 12, 4, 6 |

**7. Simula lowerBound(9) y upperBound(8) paso a paso.**

**lowerBound(9):**
- Comienza en raíz `7`: 9 > 7 → baja a derecha (nodo `10`).
- En `10`: 9 < 10 → `candidate = 10`, baja a izquierda (nodo `8`).
- En `8`: 9 > 8 → baja a derecha (nodo `nullptr`).
- Termina, devuelve `candidate = 10`.

**upperBound(8):**
- Comienza en raíz `7`: 8 > 7 → baja a derecha (nodo `10`).
- En `10`: 8 < 10 → `candidate = 10`, baja a izquierda (nodo `8`).
- En `8`: 8 == 8 → no es >, baja a derecha (nodo `nullptr`).
- Termina, devuelve `candidate = 10`.

**8. Explica qué casos de eliminación existen en un BST: hoja, un hijo, dos hijos.**

| Caso | Descripción | Estrategia |
|------|-------------|------------|
| **Hoja** | Nodo sin hijos | Eliminar directamente, actualizar puntero del padre a `nullptr` |
| **Un hijo** | Tiene solo izquierdo o solo derecho | Reemplazar el nodo por su único hijo (`splice`) |
| **Dos hijos** | Tiene ambos hijos | Buscar el sucesor inorden, copiar su valor, eliminar el sucesor (que tendrá 0 o 1 hijo) |

**9. Explica qué papel cumple splice durante una eliminación.**

`splice(node)` desconecta un nodo que tiene **0 o 1 hijo**, conectando directamente su hijo (si existe) con su padre. Se usa para:
- Eliminar un nodo hoja.
- Eliminar un nodo con un solo hijo.
- Eliminar el sucesor inorden en el caso de dos hijos.

**10. Después de eliminar una clave, ¿qué invariantes deben seguir siendo ciertos?**

- La propiedad BST debe mantenerse en todo el árbol.
- El recorrido inorden debe seguir siendo ordenado.
- Los punteros `parent`, `left`, `right` deben ser consistentes.
- El tamaño (`size_`) debe estar actualizado.
- Las alturas deben ser correctas (si se mantienen).

**11. Explica por qué remove(3) en las pruebas debe conservar el inorden ordenado.**

Porque la propiedad BST garantiza que después de cualquier eliminación correcta, el inorden debe seguir siendo la secuencia ordenada de los valores restantes. Si fallara, significaría que la eliminación rompió la propiedad BST.

**12. Explica qué hace rotateLeft.**

`rotateLeft(u)` rota el nodo `u` con su hijo derecho `w`:

**Efecto:** `u` baja hacia la izquierda, `w` sube hacia la raíz. La propiedad BST se preserva.

**13. Explica qué hace rotateRight.**

`rotateRight(u)` rota el nodo `u` con su hijo izquierdo `w`:

**Efecto:** `u` baja hacia la derecha, `w` sube hacia la raíz. La propiedad BST se preserva.

**14. Demuestra que una rotación local preserva la propiedad BST.**

**Rotación izquierda (`rotateLeft(u)`):**
- Antes: `u` < `w` (por propiedad BST, porque `w` está en subárbol derecho de `u`).
- Después: `w` sube, `u` pasa a ser hijo izquierdo de `w`.
- Los subárboles no cambian de orden relativo: el subárbol izquierdo de `w` (antes hijo izquierdo de `w`) sigue estando entre `u` y `w`, y el subárbol derecho de `w` sigue siendo mayor que `w`.

Por lo tanto, el orden BST se mantiene.

**15. Explica para qué sirve construir un BST balanceado desde un arreglo ordenado.**

`buildBalancedFromSorted()` construye un BST **balanceado** a partir de un arreglo ordenado, seleccionando el elemento medio como raíz, y recursivamente para los subarreglos izquierdo y derecho. Esto garantiza altura O(log n), evitando árboles degenerados.

**16. Compara el costo de búsqueda en un BST balanceado y en un BST degenerado.**

| Tipo de BST | Altura | Costo de búsqueda |
|-------------|--------|-------------------|
| **Balanceado** | O(log n) | O(log n) |
| **Degenerado (cadena)** | O(n) | O(n) |

En el peor caso (inserciones ordenadas), un BST sin balance puede degenerar en una lista enlazada, haciendo las búsquedas tan costosas como en una lista.


### Bloque 8 - Heap binario y representación implícita

**1. Explica por qué un heap binario puede almacenarse en un std::vector sin punteros.**

Porque es un árbol binario **completo**: todas las filas están llenas excepto quizás la última, que se llena de izquierda a derecha. Esta forma regular permite calcular las posiciones de padres e hijos mediante fórmulas aritméticas, sin necesidad de punteros explícitos.

**2. Demuestra las fórmulas: left(i) = 2*i+1, right(i) = 2*i+2, parent(i) = (i-1)/2.**

- Raíz en índice 0.
- Nivel 1: índices 1 y 2 (hijos de la raíz).
- Nivel 2: índices 3,4,5,6 (hijos de los nodos 1 y 2).
- Para un nodo en índice i:
  - Su hijo izquierdo está en `2*i + 1` (porque cada nodo ocupa un espacio y sus hijos se desplazan)
  - Su hijo derecho está en `2*i + 2`
  - Su padre está en `(i-1)/2` (división entera)

**3. Define la propiedad de min-heap.**

Para cada nodo `i`, se cumple: `data[i] ≤ data[left(i)]` y `data[i] ≤ data[right(i)]` (si los hijos existen). Esto implica que el valor mínimo del heap está siempre en la raíz (`data[0]`).

**4. Explica por qué top() devuelve el mínimo.**

Por la propiedad de min-heap, la raíz es menor o igual que todos sus descendientes. Por transitividad, es menor o igual que **todos** los elementos del heap. Por lo tanto, `data[0]` es el mínimo global.

**5. Explica paso a paso cómo bubbleUp(i) restaura la propiedad de heap después de insertar.**

1. Se inserta el nuevo elemento al final del vector (en la última posición).
2. Mientras `i > 0`:
   - Sea `p = parent(i)`
   - Si `data[i] < data[p]`, intercambiar `data[i]` y `data[p]`
   - Actualizar `i = p`
   - Si `data[i] ≥ data[p]`, terminar (propiedad restaurada)

**6. Explica paso a paso cómo trickleDown(i) restaura la propiedad de heap después de eliminar la raíz.**

1. Se mueve el último elemento a la raíz y se elimina el último.
2. Mientras true:
   - Sea `l = left(i)`, `r = right(i)`, `best = i`
   - Si `l < size` y `data[l] < data[best]`, entonces `best = l`
   - Si `r < size` y `data[r] < data[best]`, entonces `best = r`
   - Si `best == i`, terminar
   - Intercambiar `data[i]` y `data[best]`
   - Actualizar `i = best`

**7. Explica por qué remove() debe mover el último elemento a la raíz antes de aplicar trickleDown(0).**

Para mantener la propiedad de **árbol completo**. Eliminar la raíz directamente dejaría un "hueco". Mover el último elemento a la raíz preserva la forma del árbol (todas las posiciones ocupadas hasta `size-1`), luego `trickleDown` lo coloca en su posición correcta.

**8. Explica qué verifica isHeap().**

Recorre todo el vector y verifica que para cada índice `i`, se cumpla la propiedad de min-heap:
- Si `left(i)` existe, `data[i] ≤ data[left(i)]`
- Si `right(i)` existe, `data[i] ≤ data[right(i)]`

**9. Compara construir un heap insertando n elementos con construirlo usando heapify().**

| Método | Proceso | Complejidad |
|--------|---------|-------------|
| Insertar uno por uno | `add()` cada elemento con `bubbleUp` | O(n log n) |
| heapify() | Construir desde un vector existente, aplicando `trickleDown` desde el último padre hasta la raíz | O(n) |

**10. Justifica por qué insertar n elementos uno por uno cuesta O(n log n) en el peor caso.**

Cada inserción cuesta O(log n) (altura del heap). Sumando sobre n inserciones: `n * O(log n) = O(n log n)`.

**11. Justifica por qué heapify() puede ejecutarse en O(n).**

El trabajo total de `trickleDown` es proporcional a la suma de las alturas de todos los nodos. En un árbol binario completo, esta suma es O(n). La razón es que hay aproximadamente `n/2` nodos en el último nivel (altura 0), `n/4` nodos con altura 1, etc., dando una serie geométrica que converge a O(n).

**12. Ejecuta una extracción completa del heap construido con {7, 3, 10, 1, 5, 8, 2} y explica por qué la secuencia extraída sale ordenada.**

Heap inicial con heapify(): `{1, 3, 2, 7, 5, 8, 10}`

Extracciones:
1. remove() → 1, heap queda `{2, 3, 8, 7, 5, 10}`
2. remove() → 2, heap queda `{3, 5, 8, 7, 10}`
3. remove() → 3, heap queda `{5, 7, 8, 10}`
4. remove() → 5, heap queda `{7, 10, 8}`
5. remove() → 7, heap queda `{8, 10}`
6. remove() → 8, heap queda `{10}`
7. remove() → 10

Secuencia extraída: `1, 2, 3, 5, 7, 8, 10` (orden ascendente)

**¿Por qué sale ordenada?** Porque un min-heap siempre devuelve el mínimo actual en cada extracción, y al eliminarlo, el nuevo mínimo sube a la raíz. Es la propiedad fundamental de una cola de prioridad.

**13. Compara el heap con el BST: ¿cuál estructura conviene para consultar mínimo repetidamente y cuál conviene para búsquedas ordenadas?**

| Consulta | Estructura recomendada | Razón |
|----------|----------------------|-------|
| Consultar mínimo repetidamente | **Heap** | `top()` es O(1), `remove()` es O(log n). El mínimo está siempre en la raíz. |
| Búsquedas ordenadas (find, lowerBound, upperBound) | **BST** | Un BST permite búsquedas eficientes O(log n) por clave, y el recorrido inorden produce la secuencia ordenada. Un heap no permite búsquedas por clave eficientes. |


### Bloque 9 - Cierre comparativo y preparación de sustentación

**¿Qué cambia cuando pasamos de estudiar listas, pilas y colas a diseñar árboles binarios, heaps y árboles binarios de búsqueda?**

**Afirmación sobre representación enlazada con nodos y punteros:**  
En listas y pilas, los nodos tienen como máximo un enlace (siguiente). En árboles binarios, cada nodo tiene dos enlaces (`left` y `right`) y además un enlace al padre (`parent`). Esto permite navegación bidireccional y operaciones como `succ()`, `pred()` y actualización ascendente de alturas.

**Afirmación sobre representación implícita en arreglo:**  
Los heaps abandonan los punteros y usan un arreglo contiguo con fórmulas aritméticas (`2i+1`, `2i+2`, `(i-1)/2`). Esto mejora la localidad de caché y reduce la sobrecarga de memoria, pero limita la estructura a árboles completos.

**Afirmación sobre la diferencia entre propiedad estructural y propiedad de orden:**  
- **Propiedad estructural:** Un árbol binario solo define forma (jerarquía padre-hijo).  
- **Propiedad de orden:** Un BST impone que `izquierda < nodo < derecha`. Un heap impone que `padre ≤ hijos`. La propiedad de orden es lo que permite búsquedas eficientes (BST) o acceso rápido al mínimo (heap).

**Afirmación sobre recorridos:**  
Los recorridos (preorden, inorden, postorden, niveles) convierten la estructura jerárquica del árbol en una secuencia lineal. Esto es fundamental para depuración, serialización y para verificar invariantes (ej: inorden de un BST debe ser creciente).

**Afirmación sobre mantenimiento de alturas y enlaces parent:**  
Las alturas se actualizan hacia la raíz con `updateHeightAbove()`. El enlace `parent` permite:
- Subir desde un nodo hacia la raíz sin recursión.
- Implementar `succ()` y `pred()` sin pila auxiliar.
- Actualizar alturas después de inserciones o eliminaciones.

**Afirmación sobre BST, búsqueda ordenada y recorrido inorden:**  
La propiedad BST permite búsquedas por clave en O(h). El recorrido inorden de un BST produce la secuencia ordenada de los valores, lo que lo convierte en una estructura ideal para diccionarios y consultas de rango (`lowerBound`, `upperBound`).

**Afirmación sobre heap, prioridad y costo de add, remove y heapify:**  
Un min-heap prioriza el acceso al mínimo (`top()` es O(1), `remove()` es O(log n)). Insertar n elementos uno por uno cuesta O(n log n), pero `heapify()` construye un heap en O(n). Es ideal para colas de prioridad.

**Afirmación sobre evidencia para defender correctitud:**  
Para defender la correctitud usaría:
- **Pruebas unitarias:** `test_public_week5.cpp` y `test_internal_week5.cpp` validan operaciones básicas y casos borde.
- **Demos:** La salida de `demo_binary_tree.cpp`, `demo_bst.cpp`, `demo_heap.cpp` muestra recorridos, búsquedas y extracciones ordenadas.
- **Invariantes:** `isBST()`, `isHeap()`, `checkParentLinks()` verifican propiedades estructurales.
- **Trazados manuales:** Dibujos de árboles y simulaciones paso a paso (ej: `lowerBound(9)`, `succ()`).
- **Análisis de complejidad:** Justificar que búsquedas en BST son O(h) y que `heapify()` es O(n).


### Autoevaluación breve

**Qué puedo defender con seguridad:**
- La diferencia entre árbol enlazado (con punteros) y árbol implícito (arreglo contiguo).
- El funcionamiento de `succ()` y `pred()` en un árbol binario.
- Las propiedades de BST (`izquierda < nodo < derecha`) y min-heap (`padre ≤ hijos`).
- Los recorridos (preorden, inorden, postorden, niveles) y su utilidad.
- Que el inorden de un BST produce una secuencia ordenada.
- Que `heapify()` construye un heap en O(n) mientras que insertar uno por uno es O(n log n).
- Que las rotaciones preservan la propiedad BST.

**Qué todavía confundo:**
- La implementación exacta de `travInIterative2` (con `prev` y `curr` usando `parent`).
- Por qué `heapify()` es exactamente O(n) y no O(n log n) (la serie geométrica).
- El caso de eliminación en BST con dos hijos y por qué se elige el sucesor inorden.

**Qué evidencia usaría en una sustentación:**
- Salidas de los demos:
  - `demo_binary_tree.cpp` (recorridos y ASCII)
  - `demo_bst.cpp` (inorden ordenado, `lowerBound`, `upperBound`)
  - `demo_heap.cpp` (mínimo en raíz, extracción ordenada)
- Capturas de las pruebas públicas e internas (`test_public_week5.cpp`, `test_internal_week5.cpp`).
- Dibujos manuales del árbol BST (como el de 8,3,10,1,6,14,4,7,12) mostrando sucesores y predecesores.
- Simulación paso a paso de `lowerBound(9)` y `upperBound(8)`.
- Análisis de complejidad: búsqueda en BST balanceado O(log n), degenerado O(n).

**Qué parte del código me parece más importante para revisar otra vez:**
- `succ()` y `pred()` en `BinNode.h`
- `remove()` en `BinarySearchTree.h` (caso con dos hijos)
- `trickleDown()` y `heapify()` en `BinaryHeap.h`
- `travInIterative2` (recorrido inorden con `parent`, sin pila explícita)

