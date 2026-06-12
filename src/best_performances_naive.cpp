#include <iostream>
#include <vector>
#include <algorithm>

/**
 * Solución INGENUA - O(N log N) por query
 * Usada para comparación (reto transversal 4).
 *
 * Por cada update, simplemente ordena A y suma los K mayores.
 * Complejidad total: O(Q * N log N) → inaceptable para N,Q = 5×10^5
 */
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, K, Q;
    std::cin >> N >> K >> Q;

    std::vector<long long> A(N + 1, 0);

    for (int q = 0; q < Q; ++q) {
        int x; long long y;
        std::cin >> x >> y;
        A[x] = y;

        // Copiar A (sin el índice 0) y ordenar descendente
        std::vector<long long> B(A.begin() + 1, A.end());
        std::sort(B.begin(), B.end(), std::greater<long long>());

        long long sum = 0;
        for (int i = 0; i < K; ++i) sum += B[i];
        std::cout << sum << "\n";
    }

    return 0;
}
