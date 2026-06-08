## Actividad 4-CC232

### Estudiante
- Kevin Seas Solis

---

### Bloque 1 - Núcleo conceptual de la semana

**1. Explica con tus palabras la diferencia entre acceso LIFO y acceso FIFO.**

LIFO (Last In, First Out) significa que el último elemento en entrar es el primero en salir. Es como una pila de platos: el último que pones es el primero que usas. Stack implementa LIFO.

FIFO (First In, First Out) significa que el primer elemento en entrar es el primero en salir. Es como una fila de atención: el primero que llega es el primero atendido. Queue implementa FIFO.

---

**2. Explica por qué Stack resuelve naturalmente problemas donde importa "lo último pendiente".**

La pila es natural para problemas donde se necesita recordar el estado más reciente y volver a él después:

- BaseConversion.h: Los residuos se apilan y luego se extraen en orden inverso (el último residuo es el primer dígito).
- Parentheses.h: La última apertura debe cerrarse primero. La pila guarda las aperturas pendientes.
- ExpressionEvaluator.h: Los operandos se apilan y se recuperan en orden inverso al aplicar operadores.
- NQueens.h: La pila guarda las reinas colocadas; si no hay posición válida, se retrocede (pop) a la reina anterior.

---

**3. Explica por qué Queue modela naturalmente procesos de espera y atención.**

La cola modela procesos de espera porque el orden de atención debe respetar el orden de llegada (FIFO). En BankSimulation.h:

- enqueue() agrega clientes al final de la cola.
- dequeue() atiende al cliente que lleva más tiempo esperando (el frente).
- bestWindow() elige la ventanilla con la cola más corta, pero dentro de cada cola el orden es FIFO.

---

**4. Explica qué significa reemplazar recursión implícita por una estructura explícita.**

La recursión implícita usa la pila de llamadas del sistema para guardar el estado. Al usar una estructura explícita (Stack), el programador controla manualmente qué información se guarda y cuándo se recupera.

Ejemplo en BaseConversion.h: convertRecursive usa recursión (pila implícita), convertIterative usa bucle while y pila explícita Stack<char>.

Ventaja: Se evita el riesgo de desbordamiento de pila en recursiones profundas.

---

**5. Explica qué información mínima debe guardarse para que una pila permita reconstruir una solución parcial.**

La pila debe guardar el estado de cada paso de la exploración:

- NQueens.h: Queen con x (fila) y y (columna) de cada reina colocada.
- Maze.h: Punteros a Cell* para reconstruir el camino recorrido.
- BaseConversion.h: Caracteres (dígitos) que luego se extraen en orden inverso.
- Parentheses.h: Caracteres de apertura (, [, { para verificar coincidencia.

---

**6. Compara la conversión de base recursiva e iterativa: ¿qué comparten y qué cambia en el control del proceso?**

Comparten: misma lógica (dividir y apilar residuos), mismo resultado, uso de pila (implícita o explícita).

Cambia: Recursiva usa pila de llamadas (control del sistema); Iterativa usa bucle while y apila explícitamente (control del programador).

---

**7. Explica por qué la verificación iterativa de paréntesis necesita almacenar aperturas pendientes.**

parenIterative usa una pila para guardar aperturas (, [, {. Cuando se encuentra un cierre, se necesita saber la última apertura para verificar coincidencia. La pila (LIFO) es ideal porque la última apertura debe cerrarse primero.

Ejemplo: "([)]" falla porque al encontrar ], el tope de la pila es ( (no coincide).

---

**8. Explica por qué el evaluador de expresiones necesita dos pilas y no una sola.**

En ExpressionEvaluator.h:
- operands (valores numéricos): almacena operandos para aplicar operadores.
- operators (operadores): almacena operadores pendientes respetando precedencia.

Se necesitan dos porque los operadores no se aplican en orden de aparición, sino según su prioridad (algoritmo Shunting-yard).

---

**9. Explica por qué N-Reinas y laberinto son ejemplos naturales de backtracking.**

Ambos requieren probar opciones y retroceder cuando no se llega a una solución:

- NQueens.h: Si no hay columna válida, se hace pop() (retrocede) y se incrementa y.
- Maze.h: Si no hay vecinos disponibles, se hace pop() y se prueba otra dirección (nextESWN).

---

**10. Explica por qué la simulación bancaria no se modela bien con pila, pero sí con colas.**

La simulación bancaria requiere que el primero en llegar sea el primero en ser atendido (FIFO). Una pila (LIFO) atendería al último que llegó, lo que no es realista. Por eso Queue es la estructura adecuada.

---

**11. Explica qué relación hay entre estructura auxiliar, estado parcial y correctitud.**

- Stack en NReinas: estado parcial = reinas colocadas; correctitud = no deben atacarse (conflictsWithAny).
- Stack en Maze: estado parcial = celdas del camino; correctitud = no repetir celdas (marcado BACKTRACKED).
- Queue en Bank: estado parcial = clientes en fila; correctitud = orden FIFO respeta llegada.

Si la estructura auxiliar no se actualiza correctamente, el estado parcial es incorrecto y la solución también.

---

**12. Explica qué diferencia conceptual hay entre "resolver un problema" y "simular un proceso".**

- Resolver: encontrar una respuesta única (estático). Ej: NQueens.h, Maze.h, BaseConversion.h.
- Simular: modelar evolución temporal de un sistema (dinámico). Ej: BankSimulation.h (eventos, timeline).


### Bloque 2 - Demostración y trazado guiado

#### Tabla de demos

| Archivo | Salida u observable importante | Estructura o técnica central | Qué concepto permite defender |
|---------|-------------------------------|------------------------------|------------------------------|
| demo_stack_queue.cpp | "Tope de la pila = 9", "Frente de la cola = 10" | Stack (LIFO) y Queue (FIFO) | Diferencia entre acceso LIFO y FIFO |
| demo_base_conversion.cpp | "12345 en base 8 = 30071" (idéntico en recursivo e iterativo) | Stack (implícito y explícito) | Conversión de base, recursión vs iteración |
| demo_paren_rpn.cpp | "Parentesis balanceados = true", RPN generada, valor final | Stack (paréntesis y evaluación) | Verificación de paréntesis, evaluación de expresiones |
| demo_nqueens.cpp | "N=4, soluciones=2, checks=XX" | Stack (backtracking) | Backtracking con pila explícita |
| demo_maze.cpp | Secuencia de coordenadas: (1,1) → ... → (3,3) | Stack (backtracking) | Búsqueda de camino, retroceso (BACKTRACKED) |
| demo_bank.cpp | "Llegadas=XX, atendidos=XX", timeline con colas por ventanilla | Queue (FIFO) | Simulación, colas múltiples, mejor ventanilla |
| demo_capitulo4_panorama.cpp | Múltiples salidas: pila, cola, RPN, N-Reinas, laberinto, banco | Stack + Queue | Integración de todos los conceptos de la semana |

---

#### Respuestas

**1. En demo_stack_queue.cpp, ¿qué parte de la salida deja más clara la diferencia entre tope y frente?**

La salida "Tope de la pila = 9" y "Frente de la cola = 10" deja clara la diferencia. En la pila (LIFO), el último elemento ingresado (9) es el tope. En la cola (FIFO), el primer elemento ingresado (10) es el frente.

**2. En demo_base_conversion.cpp, ¿qué observable permite afirmar que las versiones recursiva e iterativa producen la misma representación?**

Ambas versiones imprimen exactamente el mismo resultado: "12345 en base 8 = 30071". Si los resultados son idénticos, significa que ambas implementaciones producen la misma conversión correcta.

**3. En demo_paren_rpn.cpp, ¿qué relación observas entre paréntesis balanceados, RPN y valor final?**

Primero se verifica que los paréntesis estén balanceados (parenIterative). Si lo están, se convierte la expresión a RPN (notación polaca inversa) usando el algoritmo Shunting-yard, y luego se evalúa la RPN para obtener el valor final. La estructura de pila es clave en ambos pasos.

**4. En demo_nqueens.cpp, ¿qué significan solutions y checks, y por qué no miden lo mismo?**

- **solutions:** Número de soluciones encontradas (para N=4, hay 2 soluciones).
- **checks:** Número total de verificaciones de conflicto realizadas durante la búsqueda.

No miden lo mismo porque se hacen muchas verificaciones (checks) antes de encontrar una solución. `checks` es una métrica de eficiencia (poda); `solutions` es una métrica de resultado.

**5. En demo_maze.cpp, ¿qué muestra la secuencia de coordenadas sobre el camino encontrado?**

Muestra el orden de celdas recorridas desde el inicio hasta el destino. Por ejemplo: (1,1) → (1,2) → (2,2) → (3,2) → (3,3). La secuencia permite verificar que el camino es contiguo (adyacente) y no tiene saltos.

**6. En demo_bank.cpp, ¿qué representa cada lista impresa en cada instante t?**

Cada lista representa los tiempos restantes de atención de los clientes en cada ventanilla. Por ejemplo: `[5] [2,3] []` significa que:
- Ventanilla 0: un cliente con 5 unidades de tiempo restantes.
- Ventanilla 1: dos clientes con 2 y 3 unidades restantes.
- Ventanilla 2: vacía.

**7. En demo_capitulo4_panorama.cpp, ¿qué salida resume mejor la idea de que una misma semana reúne estructuras y aplicaciones?**

La salida que muestra simultáneamente "Tope de la pila", "Frente de la cola", "RPN generada", "Soluciones de N-Reinas", "Longitud del camino en el laberinto" y "Llegadas/atendidos del banco" resume la integración. Una sola ejecución demuestra todos los conceptos de la semana 4.


### Bloque 3 - Pruebas públicas, pruebas internas y correctitud

**1. ¿Qué operaciones mínimas valida la prueba pública para Stack?**

Valida: `empty()`, `push()`, `top()`, `pop()`. El test crea una pila, verifica que está vacía, agrega 5 y 9, verifica que `top()` es 9, hace dos `pop()` (9 y 5), y verifica que queda vacía.

**2. ¿Qué operaciones mínimas valida la prueba pública para Queue?**

Valida: `empty()`, `enqueue()`, `front()`, `dequeue()`. El test crea una cola, verifica que está vacía, agrega 1,2,3, verifica `front()` es 1, hace tres `dequeue()` (1,2,3), y verifica que queda vacía.

**3. ¿Qué valida la prueba pública sobre conversión de base?**

Valida que `toBaseRecursive()` y `toBaseIterative()` producen el mismo resultado (`"30071"` para 12345 en base 8). También valida el caso `n=0` (devuelve `"0"`) y que se lanza excepción con base inválida (base=1).

**4. ¿Qué valida la prueba pública sobre paréntesis balanceados?**

Valida:
- `parenRecursive()` con `"a+(b*(c+d))"` → `true`
- `parenIterative()` con `"a+(b*[c-{d/e}])"` → `true`
- `parenIterative()` con `"([)]"` → `false` (cruce incorrecto)
- `parenRecursive()` con `"sin parentesis"` → `true`
- `parenRecursive()` con `")()("` → `false`
- `parenIterative()` con `"{[(])}"` → `false`

**5. ¿Qué valida la prueba pública sobre evaluación de expresiones y RPN?**

Valida la expresión `"(0!+1)*2^(3!+4)-(5!-67-(8+9))"`:
- RPN esperada: `"0 ! 1 + 2 3 ! 4 + ^ * 5 ! 67 - 8 9 + - -"`
- Valor esperado: `2012.0`
También valida expresiones más simples como `"3+4*2"` (RPN `"3 4 2 * +"`, valor 11) y `"5!+2^3"` (RPN `"5 ! 2 3 ^ +"`, valor 128).

**6. ¿Qué valida la prueba pública sobre NQueens?**

Valida que para N=4:
- `solutions == 2` (existen 2 soluciones)
- `placements.size() == 2` (se guardan las soluciones)
Para N=1:
- `solutions == 1`
- La única reina está en columna 0

**7. ¿Qué valida la prueba pública sobre Maze?**

Valida que existe un camino desde `(1,1)` hasta `(3,3)` en el laberinto:
- `!path.empty()` (se encontró camino)
- `path.front() == (1,1)` (inicio correcto)
- `path.back() == (3,3)` (destino correcto)
También valida un laberinto sin camino (`path.empty()`).

**8. ¿Qué valida la prueba pública sobre bestWindow en la simulación bancaria?**

Valida que `bestWindow()` selecciona la ventanilla con la cola más corta. Con ventanillas: cola0 tiene 2 clientes, cola1 tiene 1 cliente, cola2 está vacía. La ventanilla seleccionada es `2` (la vacía).

**9. ¿Qué casos adicionales cubre la prueba interna y no aparecen de forma explícita en la pública?**

| Caso adicional | Explicación |
|---------------|-------------|
| `n=0` en conversión de base | Devuelve `"0"` |
| Base inválida (base=1) | Lanza `std::invalid_argument` |
| Expresiones sin paréntesis | `parenRecursive("sin parentesis")` debe devolver `true` |
| Expresión con cruce incorrecto | `parenIterative("{[(])}")` debe devolver `false` |
| N-Reinas con N=1 | Solución única, verifica placements |
| Laberinto sin camino | Verifica que `findPath()` devuelve vacío |
| Simulación con semilla fija | Verifica consistencia de resultados |

**10. ¿Por qué pasar pruebas no reemplaza una explicación de invariantes, estado y complejidad? Da un ejemplo de un error conceptual que podría sobrevivir si solo se ejecutaran los casos mínimos.**

Porque las pruebas solo verifican **casos particulares**, no la **verdad universal** del algoritmo.

**Ejemplo de error conceptual que sobreviviría a los casos mínimos:**

Imagina una implementación incorrecta de `parenIterative()` que usa una pila pero nunca verifica que al final la pila esté vacía. Esta versión pasaría todas las pruebas con expresiones que tienen el número correcto de aperturas y cierres, pero fallaría en una expresión como `"(()"` (donde falta un cierre). Si los casos mínimos solo incluyen expresiones balanceadas, el error no se detectaría.

Otro ejemplo: En `bestWindow()`, si la implementación tuviera un error que selecciona la ventanilla con la cola más larga en lugar de la más corta (por usar `>` en lugar de `<`), las pruebas mínimas con solo dos ventanillas podrían pasar por coincidencia. Pero con más ventanillas, el error se haría evidente.




### Bloque 4 - Comparación recursivo vs iterativo

#### Preguntas teóricas

**1. En conversión de base, ¿qué papel juegan el cociente, el residuo y la pila?**

- **Cociente:** Es el resultado de la división del número entre la base. Se usa como nuevo número a procesar en la siguiente iteración o llamada recursiva. Cuando el cociente llega a 0, el proceso termina.
- **Residuo:** Es el dígito que se obtiene al dividir el número entre la base. Los residuos, en orden inverso, forman la representación del número en la nueva base.
- **Pila:** Almacena los residuos temporalmente para luego extraerlos en orden inverso (LIFO). Esto permite construir la cadena final correctamente.

**2. ¿Por qué los residuos se apilan antes de formar la cadena final?**

Porque el primer residuo obtenido es el **dígito menos significativo** (el de más a la derecha), y el último residuo obtenido es el **dígito más significativo** (el de más a la izquierda). Al apilar los residuos, el último en entrar (dígito más significativo) será el primero en salir, formando así la cadena en el orden correcto.

**3. ¿Qué cambia entre dejar que el call stack haga el trabajo y manejar una pila explícita?**

| Aspecto | Call stack (recursivo) | Pila explícita (iterativo) |
|---------|----------------------|---------------------------|
| Control | Lo maneja el sistema | Lo maneja el programador |
| Riesgo | Desbordamiento de pila para números grandes | No hay riesgo de desbordamiento |
| Claridad | Código más corto y elegante | Código más largo pero controlado |
| Uso de memoria | Cada llamada ocupa memoria en la pila del sistema | Solo una pila auxiliar fija |

**4. En parenRecursive, ¿qué idea intenta capturar divideParentheses?**

`divideParentheses` busca el punto de división de una expresión entre paréntesis. Recorre desde la posición `lo+1` hasta `hi`, manteniendo un contador de paréntesis anidados (`crc`). Cuando el contador vuelve a 0, significa que encontró el cierre que empareja la apertura inicial. Este punto divide la expresión en:
- El contenido interno (entre `lo+1` y `mi-1`)
- El resto de la expresión (después de `mi`)

**5. ¿Qué limitación conceptual tiene la versión recursiva mostrada frente a la iterativa cuando aparecen [] y {}?**

La versión recursiva (`parenRecursive`) solo maneja paréntesis `(` y `)`. No reconoce corchetes `[]` ni llaves `{}`. Si aparecen, la función recursiva los ignoraría o trataría como texto normal, no como delimitadores. En cambio, la versión iterativa (`parenIterative`) maneja los tres tipos de delimitadores mediante un `switch` que verifica la coincidencia correcta.

**6. En parenIterative, ¿por qué un cierre incorrecto puede detectarse apenas aparece?**

Porque al encontrar un cierre (`)`, `]` o `}`), se verifica inmediatamente:
- Si la pila está vacía → no hay apertura previa → error.
- Si el tope de la pila no coincide con el cierre (`(` con `]`, etc.) → error.

No se espera a procesar toda la cadena, por lo que se puede fallar rápido y evitar procesamiento innecesario.

**7. Compara ambas parejas de funciones: ¿en cuál caso la versión iterativa te parece más natural y en cuál la recursiva resulta más expresiva?**

| Función | Versión más natural | Razón |
|---------|---------------------|-------|
| `toBase` (conversión) | Iterativa | La conversión es naturalmente un bucle (while n > 0). La recursión es útil didácticamente pero menos intuitiva. |
| `paren` (paréntesis) | Recursiva (divide y vencerás) | La idea de dividir la expresión en subexpresiones balanceadas es muy expresiva. Sin embargo, la iterativa con pila es más eficiente y maneja múltiples delimitadores. |

#### Experimento 1: Conversión de base

#include <iostream>
#include "BaseConversion.h"

int main() {
    int numeros[] = {255, 1024, 12345, 65535, 1000000};
    int bases[] = {2, 8, 10, 16};
    
    for (int num : numeros) {
        for (int base : bases) {
            std::string rec = ods::toBaseRecursive(num, base);
            std::string it = ods::toBaseIterative(num, base);
            std::cout << num << " " << base << " " << rec << " " << it << " " << (rec == it) << std::endl;
        }
    }
    return 0;
}

#### Experimento 2: Batería de expresiones para paréntesis

#include <iostream>
#include <string>
#include "Parentheses.h"

void test(const std::string& expr) {
    bool rec = ods::parenRecursive(expr);
    bool it = ods::parenIterative(expr);
    std::cout << "Expresion: " << expr << std::endl;
    std::cout << "  Recursivo: " << (rec ? "true" : "false") << std::endl;
    std::cout << "  Iterativo: " << (it ? "true" : "false") << std::endl;
    std::cout << "  Coinciden: " << ((rec == it) ? "SI" : "NO") << std::endl;
    std::cout << std::endl;
}

int main() {
    test("");                              // vacia
    test("abc123");                        // sin parentesis
    test("(a+b)*(c-d)");                  // correctamente anidada
    test("(a+b*(c-d)");                   // desbalance (falta cierre)
    test("([)]");                         // cruce incorrecto
    test("{[(a+b)*c]+d}");                // varios tipos de delimitadores
    test("((((((((((a))))))))))");        // larga (muchos niveles)
    test("(a+[b*{c-(d/e)}])");            // inventada por mi (anidamiento mixto)
    return 0;
}

### Bloque 5 - Evaluación de expresiones y prioridad de operadores

#### Preguntas teóricas

**1. Explica qué información guarda EvaluationResult.**

`EvaluationResult` guarda dos campos:
- `value`: el resultado numérico (double) de la expresión evaluada.
- `rpn`: la expresión convertida a Notación Polaca Inversa (RPN) como string.

**2. Explica por qué primero se eliminan espacios.**

La función `removeSpaces()` elimina espacios en blanco para simplificar el parsing. Así, al recorrer la expresión carácter por carácter, no hay que saltarse espacios explícitamente, y los números se leen de forma continua sin interrupciones.

**3. Explica cómo se detecta el signo menos unario.**

La función `isUnaryMinus()` detecta si un '-' es unario (operador unario) o binario (resta). Es unario si:
- Está al inicio de la expresión (`i == 0`), o
- El carácter anterior es un operador o paréntesis de apertura (`'('`, `'+'`, `'-'`, `'*'`, `'/'`, `'^'`).

**4. Explica por qué el factorial se trata como operador unario y qué restricción impone el código.**

El factorial (`!`) es unario porque actúa sobre un solo operando (el número a la izquierda). La restricción que impone es:
- Requiere que el operando sea entero (la función `factorialInt()` solo acepta enteros).
- Si el operando no es entero, se lanza un error: `"el factorial requiere un operando entero"`.

**5. Explica cómo la RPN se va construyendo durante la evaluación y no al final.**

En `evaluateExpression()`, cada vez que se lee un operando (número), se agrega a la RPN con `appendRpn(rpn, operand)`. Cada vez que se evalúa un operador (porque tiene mayor prioridad y se extrae de la pila `operators`), se agrega a la RPN con `appendRpn(rpn, op)`. Así, la RPN se construye incrementalmente en el mismo orden en que se procesan los tokens, no al final de la evaluación.

**6. Explica qué significa la relación entre operador del tope y símbolo actual.**

La función `orderBetween(top, current)` determina qué hacer con los operadores según su prioridad. Según `OperatorPriority.h`:

| Relación | Significado | Acción |
|----------|-------------|--------|
| `<` | El operador actual tiene **mayor prioridad** que el tope | Se apila el operador actual (`operators.push(current)`) |
| `=` | Tienen igual prioridad (caso paréntesis) | Se descarta el '(' (`operators.pop()`) |
| `>` | El operador del tope tiene **mayor prioridad** | Se evalúa el operador del tope antes de continuar |

**Tabla de prioridades (de `pri`):**

| Operador | Prioridad relativa |
|----------|-------------------|
| `!` (factorial) | Mayor prioridad |
| `^` (potencia) | Siguiente |
| `*` y `/` | Media |
| `+` y `-` | Menor |
| `(` | Abre contexto |
| `)` | Cierra contexto |
| `\0` (EOE) | Fin de expresión |

**7. Explica por qué una expresión mal formada debe terminar en error y no en un valor arbitrario.**

Porque devolver un valor arbitrario (ej: 0) podría ocultar errores de sintaxis. Un usuario podría pensar que su expresión es válida cuando no lo es. Lanzar una excepción (`std::runtime_error`) permite detectar el error temprano y corregir la expresión.

**8. ¿Qué ventaja conceptual tiene obtener a la vez el valor y la RPN?**

Obtener tanto el valor como la RPN permite:
- **Depuración:** Verificar que la conversión a RPN fue correcta comparando con lo esperado.
- **Transparencia:** Muestra el paso intermedio del algoritmo Shunting-yard.
- **Reutilización:** La RPN puede ser evaluada nuevamente o utilizada en otro contexto.
- **Educación:** Ayuda a entender cómo se transforma una expresión infija a postfija.

#### Experimento 3: Batería de expresiones

#include <iostream>
#include <string>
#include "ExpressionEvaluator.h"

void test(const std::string& expr, const std::string& expectedRPN, double expectedValue) {
    std::cout << "Expresion: " << expr << std::endl;
    try {
        auto result = ods::evaluateExpression(expr);
        std::cout << "  RPN esperada: " << expectedRPN << std::endl;
        std::cout << "  RPN obtenida: " << result.rpn << std::endl;
        std::cout << "  Valor esperado: " << expectedValue << std::endl;
        std::cout << "  Valor obtenido: " << result.value << std::endl;
        std::cout << "  Correcto: " << ((result.rpn == expectedRPN && std::abs(result.value - expectedValue) < 1e-9) ? "SI" : "NO") << std::endl;
    } catch (const std::exception& e) {
        std::cout << "  Error: " << e.what() << std::endl;
    }
    std::cout << std::endl;
}

int main() {
    // 1. Válida sin paréntesis
    test("3+4*2", "3 4 2 * +", 11.0);
    
    // 2. Válida sin paréntesis
    test("10-2*3+5", "10 2 3 * - 5 +", 9.0);
    
    // 3. Válida con anidamiento
    test("(3+4)*(2-1)", "3 4 + 2 1 - *", 7.0);
    
    // 4. Válida con anidamiento
    test("2^(3+1)", "2 3 1 + ^", 16.0);
    
    // 5. Con menos unario
    test("-3+5", "0 3 - 5 +", 2.0);  // El evaluador trata -3 como (0-3) en RPN
    
    // 6. Inválida (paréntesis sin cerrar)
    test("(3+4", "", 0.0);
    
    return 0;
}

### Bloque 6 - Backtracking explícito: N-Reinas y laberinto

#### Preguntas teóricas

**1. En Queen, ¿qué significa que dos reinas entren en conflicto?**

Dos reinas entran en conflicto si comparten la misma fila, la misma columna o la misma diagonal. En el código, `Queen` tiene `x` (fila) y `y` (columna). El operador `==` verifica si dos reinas tienen la misma `y` (misma columna) o si están en diagonal (`abs(x1-x2) == abs(y1-y2)`).

**2. En NQueens, ¿qué representa exactamente la pila `solution`?**

La pila `solution` guarda las reinas que ya han sido colocadas en filas anteriores. Cada reina en la pila tiene una fila (`x`) y una columna (`y`). La pila permite retroceder (backtracking) cuando no se encuentra una posición válida en la fila actual: se hace `pop()` para eliminar la reina anterior y probar otra columna.

**3. ¿Qué significa avanzar en columna dentro de una fila y cuándo toca retroceder?**

- **Avanzar:** Incrementar `q.y` (columna) para probar la siguiente columna en la misma fila.
- **Retroceder:** Ocurre cuando `q.y >= n` (se probaron todas las columnas sin éxito). Entonces se hace `pop()` de la pila para volver a la fila anterior, y se incrementa la columna de esa reina para probar la siguiente opción.

**4. ¿Por qué `checks` es una métrica útil para analizar la búsqueda?**

`checks` cuenta el número de verificaciones de conflicto realizadas. Permite medir la eficiencia de la poda:
- Menos `checks` = mejor poda (menos celdas probadas).
- Más `checks` = peor poda (más exploración innecesaria).
No es lo mismo que `solutions` porque se hacen muchas verificaciones antes de encontrar una solución.

**5. ¿Qué cambia cuando `collectPlacements` vale false?**

Cuando `collectPlacements` es `false`, el algoritmo cuenta las soluciones pero **no las guarda** en el vector `placements`. Esto ahorra memoria cuando solo se necesita el número de soluciones, no las configuraciones específicas.

**6. En Maze, ¿qué representa `AVAILABLE`, `ROUTE`, `BACKTRACKED` y `WALL`?**

| Estado | Significado |
|--------|-------------|
| `AVAILABLE` | Celda libre y aún no visitada |
| `ROUTE` | Celda que forma parte del camino actual |
| `BACKTRACKED` | Celda visitada pero que no llevó a la salida (callejón sin salida) |
| `WALL` | Pared, no se puede atravesar |

**7. ¿Qué información codifican `incoming` y `outgoing`?**

- `incoming`: Dirección desde la que se llegó a esta celda (EAST, SOUTH, WEST, NORTH, UNKNOWN). Permite reconstruir el camino en sentido inverso.
- `outgoing`: Próxima dirección a probar para salir de esta celda. Se avanza con `nextESWN()`.

**8. ¿Por qué el algoritmo del laberinto marca y desmarca estado en lugar de solo "moverse"?**

Marca `ROUTE` mientras se avanza y `BACKTRACKED` cuando se retrocede. Esto evita:
- Repetir celdas que ya se probaron y no funcionaron (ciclos).
- Volver a explorar caminos sin salida.
- Permite saber cuándo una celda ya fue completamente explorada.

**9. Compara N-Reinas y laberinto: ¿qué comparten y qué cambia en la representación del estado?**

| Aspecto | N-Reinas | Laberinto |
|---------|----------|-----------|
| **Comparten** | Backtracking, pila explícita, retroceso cuando no hay opciones | Idem |
| **Estado** | Reinas colocadas (`Queen`) | Celdas del camino (`Cell*`) |
| **Restricciones** | No atacarse entre reinas | No chocar con paredes ni repetir celdas |
| **Éxito** | Se completa una fila (`solution.size() >= n`) | Se alcanza la celda destino |
| **Exploración** | Probar columnas en una fila | Probar direcciones (EAST, SOUTH, WEST, NORTH) |

#### Experimento 4: Crecimiento de N-Reinas

#include <iostream>
#include "NQueens.h"

int main() {
    for (int n = 1; n <= 7; ++n) {
        auto result = ods::placeQueens(n, false);
        std::cout << "n=" << n
                  << " soluciones=" << result.solutions
                  << " checks=" << result.checks
                  << std::endl;
    }
    return 0;
}

#### Experimento 5: Laberintos propios

#include <iostream>
#include "Maze.h"

void testMaze(const std::vector<std::string>& layout, int sx, int sy, int tx, int ty, const std::string& name) {
    ods::Maze maze(layout);
    auto path = ods::findPath(maze, sx, sy, tx, ty);
    std::cout << name << ": ";
    if (path.empty()) {
        std::cout << "No hay camino" << std::endl;
    } else {
        std::cout << "Camino encontrado, longitud = " << path.size() << std::endl;
        std::cout << "  Ruta: ";
        for (const auto& p : path) {
            std::cout << "(" << p.first << "," << p.second << ") ";
        }
        std::cout << std::endl;
    }
}

int main() {
    // Laberinto 1: Camino claro
    testMaze({
        "#####",
        "#...#",
        "#.#.#",
        "#...#",
        "#####"
    }, 1, 1, 3, 3, "Laberinto 1 (camino claro)");
    
    // Laberinto 2: Sin salida
    testMaze({
        "#####",
        "#...#",
        "###.#",
        "#...#",
        "#####"
    }, 1, 1, 3, 3, "Laberinto 2 (sin salida)");
    
    // Laberinto 3: Con retrocesos
    testMaze({
        "#####",
        "#.#.#",
        "#...#",
        "#.#.#",
        "#####"
    }, 1, 1, 3, 3, "Laberinto 3 (con retrocesos)");
    
    return 0;
}

### Bloque 7 - Simulación bancaria y experimentación con colas

#### Preguntas teóricas

**1. ¿Qué representa cada Queue<Customer> dentro del vector windows?**

Cada `Queue<Customer>` representa la fila de espera de una ventanilla. Los clientes se atienden en orden FIFO: el primero en llegar es el primero en ser atendido.

**2. ¿Qué criterio usa bestWindow y qué decisión toma cuando hay empate?**

`bestWindow()` selecciona la ventanilla con la cola más corta (`minSize`). Si hay empate (varias ventanillas con el mismo tamaño mínimo), elige la **primera** (menor índice) que encuentra.

**3. ¿Qué significa que la simulación use una semilla (seed)?**

La semilla (`seed`) se usa para inicializar el generador de números aleatorios (`std::mt19937`). Con la misma semilla, la secuencia de números aleatorios es **reproducible**: se obtienen los mismos resultados de llegadas y tiempos de servicio en cada ejecución. Esto permite debuggear y comparar resultados.

**4. ¿Qué relación debe cumplirse entre totalArrivals y totalServed, y por qué?**

`totalArrivals` es el número de clientes que llegaron. `totalServed` es el número que completaron su atención. Siempre se cumple `totalArrivals >= totalServed` porque:
- Al final de la simulación pueden quedar clientes en las colas sin atender.
- Si `servTime` es muy corto, algunos clientes no alcanzan a ser atendidos.

**5. ¿Qué representa la línea de tiempo (timeline) en el resultado?**

`timeline` es un vector de `BankSimulationStep`. Cada paso (`step`) contiene:
- `now`: el instante de tiempo actual.
- `queues`: para cada ventanilla, los tiempos restantes de atención de los clientes en esa cola.

Permite visualizar cómo evolucionan las colas a lo largo del tiempo.

**6. ¿Por qué esta aplicación necesita colas y no pilas?**

Porque la atención bancaria debe respetar el orden de llegada (FIFO): el primer cliente en llegar debe ser el primero en ser atendido. Una pila (LIFO) atendería al último que llegó, lo que no es realista ni justo.

**7. ¿Qué simplificación del mundo real introduce este simulador?**

- Tiempos de llegada y servicio son aleatorios uniformes (no siguen distribuciones reales como Poisson o exponencial).
- No hay diferenciación entre tipos de clientes.
- No hay tiempo de descanso de ventanillas.
- La política es solo "cola más corta" (no considera tiempos de espera acumulados).
- Todas las ventanillas son idénticas en velocidad de atención.

**8. ¿Qué cambiaría si la política ya no fuera "cola más corta" sino otra?**

Si se cambiara la política, por ejemplo a "ventanilla fija por cliente" o "prioridad al que lleva más tiempo esperando", habría que modificar `bestWindow()` y posiblemente añadir estructuras adicionales (ej: colas de prioridad). El resto de la simulación (llegadas, atención) se mantendría igual.

#### Experimento 6: Variación de parámetros

#include <iostream>
#include "BankSimulation.h"

void runSimulation(int nWin, int servTime, unsigned seed) {
    auto sim = ods::simulate(nWin, servTime, seed);
    std::cout << "nWin=" << nWin << " servTime=" << servTime << " seed=" << seed
              << " | llegadas=" << sim.totalArrivals
              << " atendidos=" << sim.totalServed
              << " por_atender=" << (sim.totalArrivals - sim.totalServed);
    
    // Mostrar tamaño final de cada cola
    auto lastStep = sim.timeline.back();
    std::cout << " | colas_finales=[";
    for (size_t i = 0; i < lastStep.queues.size(); ++i) {
        std::cout << lastStep.queues[i].size();
        if (i + 1 < lastStep.queues.size()) std::cout << ",";
    }
    std::cout << "]" << std::endl;
}

int main() {
    std::cout << "=== Experimento 6: Variacion de parametros ===" << std::endl;
    
    // Variar número de ventanillas
    runSimulation(2, 100, 12345U);
    runSimulation(4, 100, 12345U);
    runSimulation(8, 100, 12345U);
    
    // Variar duración
    runSimulation(3, 50, 12345U);
    runSimulation(3, 200, 12345U);
    runSimulation(3, 500, 12345U);
    
    // Misma semilla (reproducible)
    runSimulation(3, 100, 12345U);
    runSimulation(3, 100, 12345U);  // misma semilla, mismo resultado
    
    // Diferente semilla
    runSimulation(3, 100, 99999U);
    runSimulation(3, 100, 88888U);
    
    return 0;
}

### Bloque 8 - Cierre comparativo y preparación de sustentación

**¿Qué cambia cuando pasamos de "usar pilas y colas como ADTs básicos" a "usarlas como mecanismos de control para resolver problemas"?**

**Afirmación sobre LIFO y FIFO:**  
Cuando usamos pilas (LIFO) y colas (FIFO) como ADTs básicos, solo nos importan las operaciones (`push`, `pop`, `enqueue`, `dequeue`). Cuando las usamos como mecanismos de control, aprovechamos su comportamiento natural: la pila para "lo último pendiente" (conversión de base, paréntesis, RPN) y la cola para "lo primero pendiente" (simulación bancaria). La elección de una u otra estructura determina la correctitud del algoritmo.

**Afirmación sobre recursión implícita frente a estructura explícita:**  
En la conversión de base, la recursión implícita usa la pila del sistema para almacenar los residuos; la versión iterativa con pila explícita hace lo mismo pero con control explícito. Usar una pila explícita permite evitar desbordamiento y da mayor control al programador, además de ser más eficiente en memoria.

**Afirmación sobre evaluación de expresiones:**  
Evaluar expresiones requiere **dos pilas** (operandos y operadores) y una tabla de prioridades (`orderBetween`). No basta con usar una pila básica; la lógica de precedencia y el manejo de paréntesis requieren decisiones de control basadas en la comparación entre el operador actual y el del tope.

**Afirmación sobre backtracking:**  
En N-Reinas y laberinto, la pila actúa como **memoria de exploración**: guarda el estado parcial (reinas colocadas o celdas del camino). Cuando no hay opciones válidas, se retrocede (`pop`) y se prueba otra alternativa. Sin pila explícita, habría que usar recursión (pila implícita) o manejar manualmente el retroceso.

**Afirmación sobre simulación:**  
En la simulación bancaria, la cola (FIFO) modela el orden de atención. Si usáramos una pila (LIFO), el último cliente en llegar sería atendido primero, lo que no es realista. La cola permite mantener el orden de llegada y calcular estadísticas como la longitud de fila y el tiempo de espera.

**Afirmación sobre correctitud experimental:**  
Pasar pruebas unitarias no basta. Es necesario diseñar experimentos controlados (cambiar semillas, variar parámetros, probar casos borde) para verificar que la estructura se comporta correctamente en todas las situaciones. Los experimentos (tablas de conversión, baterías de paréntesis, medición de `checks`, variación de `nWin` y `seed`) proporcionan evidencia reproducible de correctitud.

**Comparación entre conversión de base, paréntesis, N-Reinas, laberinto y banco:**

| Problema | Estructura principal | Rol de la estructura | Tipo de control |
|----------|---------------------|---------------------|-----------------|
| Conversión de base | Stack (explícito o implícito) | Almacenar residuos en orden inverso | Lineal (recursivo o iterativo) |
| Paréntesis balanceados | Stack | Guardar aperturas pendientes, verificar cierres | Secuencial con detección temprana de errores |
| Evaluación de expresiones | 2 Stacks (operandos + operadores) | Respetar precedencia, construir RPN, evaluar | Basado en prioridades (tabla `orderBetween`) |
| N-Reinas | Stack | Guardar reinas colocadas, retroceder al fallar | Backtracking con poda por conflictos |
| Laberinto | Stack | Guardar celdas del camino, retroceder al no haber salida | Backtracking con direcciones (`outgoing`) |
| Simulación bancaria | Queue (múltiples) | Mantener orden de llegada, seleccionar cola más corta | Simulación basada en eventos discretos |

**Conclusión final:**  
Pasar de ADTs básicos a mecanismos de control implica usar las propiedades inherentes de LIFO y FIFO para **guiar el flujo del algoritmo**, no solo almacenar datos. La pila permite manejar profundidad (recursión, backtracking, parsing), mientras que la cola permite manejar amplitud (simulación, orden de llegada). La correctitud no solo se prueba, sino que se **experimenta** mediante casos borde y variación de parámetros.


#### Autoevaluación breve

**Qué puedo defender con seguridad:**
- La diferencia entre LIFO (pila) y FIFO (cola) y cuándo usar cada una.
- Que en conversión de base, la pila almacena residuos para invertir el orden.
- Que la verificación de paréntesis necesita una pila para recordar aperturas pendientes.
- Que la evaluación de expresiones requiere dos pilas (operandos y operadores) y una tabla de prioridades.
- Que N-Reinas y laberinto usan backtracking con pila explícita para guardar el estado parcial.
- Que la simulación bancaria usa colas FIFO para modelar el orden de atención.
- Que los experimentos (tablas de conversión, baterías de expresiones, variación de parámetros) proporcionan evidencia reproducible.

**Qué todavía confundo:**
- La implementación exacta de `orderBetween` y la tabla de prioridades (cómo se construye la matriz).
- Por qué `checks` no crece monótonamente con n en N-Reinas (n=5 tiene más soluciones que n=6 pero menos checks).
- Cómo se podría extender el simulador bancario con prioridades o diferentes distribuciones de llegada.
- La diferencia entre `spread()` y `gather()` en SEList (de semanas anteriores).

**Qué experimento me dio mejor evidencia:**
- **Experimento 4 (N-Reinas):** La tabla de `n` vs `checks` muestra claramente el crecimiento exponencial y la eficiencia de la poda.
- **Experimento 6 (Banco):** Variar `nWin`, `servTime` y `seed` demuestra la reproducibilidad y el impacto de los parámetros.
- **Experimento 1 (Conversión de base):** Confirmar que recursivo e iterativo producen los mismos resultados valida ambas implementaciones.

**Qué evidencia usaría en una sustentación:**
- Tablas de resultados de los experimentos (conversión, paréntesis, N-Reinas, banco).
- Capturas de ejecución de los demos (`demo_paren_rpn`, `demo_nqueens`, `demo_bank`).
- Explicación del invariante en cada estructura (por qué la pila/cola mantiene el estado correcto).
- Comparación de implementaciones recursiva vs iterativa con ejemplos concretos.
- Código de `orderBetween` y `bestWindow` para justificar decisiones de diseño.

