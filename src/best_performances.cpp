#include <iostream>
#include <vector>
#include <set>
#include "TopKManager.h"

/**
 * Solución: AtCoder ABC306 E - Best Performances
 *
 * Idea:
 *   Mantenemos dos multisets: top (K mayores) y rest (el resto).
 *   sumTop = suma de los K mayores.
 *
 *   Para cada update (X_i, Y_i):
 *     1. Eliminar A[X_i] (valor viejo) de la estructura.
 *     2. Insertar Y_i.
 *     3. Re-balancear top para que tenga exactamente K elementos.
 *     4. Imprimir sumTop.
 */
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, K, Q;
    std::cin >> N >> K >> Q;

    std::vector<long long> A(N + 1, 0);

    // Dos multisets: top tiene los K mayores, rest el resto
    std::multiset<long long> top;   // K elementos mayores
    std::multiset<long long> rest;  // N-K elementos menores
    long long sumTop = 0;

    // Inicializar: N ceros, K en top, N-K en rest
    for (int i = 0; i < K; ++i) {
        top.insert(0LL);
        sumTop += 0;
    }
    for (int i = K; i < N; ++i) {
        rest.insert(0LL);
    }

    auto rebalance = [&]() {
        // Mover de rest a top si top está corto
        while ((int)top.size() < K && !rest.empty()) {
            auto it = std::prev(rest.end());
            sumTop += *it;
            top.insert(*it);
            rest.erase(it);
        }
        // Mover de top a rest si top tiene demasiado
        while ((int)top.size() > K) {
            sumTop -= *top.begin();
            rest.insert(*top.begin());
            top.erase(top.begin());
        }
        // Balancear: si el máximo de rest > mínimo de top, intercambiar
        while (!rest.empty() && !top.empty() && *std::prev(rest.end()) > *top.begin()) {
            long long maxRest = *std::prev(rest.end());
            long long minTop  = *top.begin();
            rest.erase(std::prev(rest.end()));
            top.erase(top.begin());
            top.insert(maxRest);
            rest.insert(minTop);
            sumTop += maxRest - minTop;
        }
    };

    for (int q = 0; q < Q; ++q) {
        int x; long long y;
        std::cin >> x >> y;

        long long old_val = A[x];
        A[x] = y;

        // Eliminar old_val de donde esté
        auto it = top.find(old_val);
        if (it != top.end()) {
            sumTop -= old_val;
            top.erase(it);
        } else {
            rest.erase(rest.find(old_val));
        }

        // Insertar y en el lugar correcto
        if ((int)top.size() < K) {
            top.insert(y);
            sumTop += y;
        } else if (!top.empty() && y >= *top.begin()) {
            // y es >= al mínimo de top: va al top
            // pero primero revisamos si desplaza al mínimo
            if (y > *top.begin()) {
                long long minTop = *top.begin();
                top.erase(top.begin());
                sumTop -= minTop;
                rest.insert(minTop);
            } else {
                // y == minTop: simplemente va al top (hay espacio porque eliminamos old_val)
                // En realidad, como top puede tener menos de K, simplemente insertamos
            }
            top.insert(y);
            sumTop += y;
        } else {
            rest.insert(y);
        }

        rebalance();

        std::cout << sumTop << "\n";
    }

    return 0;
}
