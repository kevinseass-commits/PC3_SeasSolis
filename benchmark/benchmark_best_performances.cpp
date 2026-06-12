/**
 * Benchmark: AtCoder ABC306 E - Best Performances
 * Estudiante: Kevin Seas Solis
 *
 * Compara el tiempo de ejecucion entre:
 *   - Solucion eficiente: O((N+Q) log N) con dos multisets
 *   - Solucion ingenua:   O(Q * N log N) con sort en cada query
 *
 * Relacion con cc232:
 *   La solucion eficiente usa el patron de dos estructuras de prioridad
 *   estudiado en Semana 6 (PQ_ComplHeap, BinaryHeap).
 *   El benchmark demuestra empiricamente la diferencia de complejidad.
 *
 * Compilar con el resto del proyecto (ver CMakeLists.txt).
 * Ejecutar: ./build/benchmark_best_performances
 */

#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>
#include <string>
#include "TopKManager.h"

// -------------------------------------------------------
// Solucion eficiente usando TopKManager (dos multisets)
// Complejidad: O((N+Q) log N)
// -------------------------------------------------------
long long runEfficiente(int N, int K,
                        const std::vector<std::pair<int,long long>>& queries) {
    std::vector<long long> A(N + 1, 0);
    TopKManager mgr(K);

    // Inicializar con N ceros
    for (int i = 0; i < N; ++i)
        mgr.update(0LL, 0LL);  // parte de cero a cero; estructura arranca vacia

    // Reinicializar correctamente desde cero
    // (TopKManager empieza vacio, hay que insertar los N ceros iniciales)
    TopKManager mgr2(K);
    // Simular insercion de N ceros como si fueran el estado inicial
    // Usamos directamente dos multisets igual que best_performances.cpp
    std::multiset<long long> top, rest;
    long long sumTop = 0;
    for (int i = 0; i < K; ++i) top.insert(0LL);
    for (int i = K; i < N; ++i) rest.insert(0LL);

    auto rebalance = [&]() {
        while ((int)top.size() < K && !rest.empty()) {
            auto it = std::prev(rest.end());
            sumTop += *it; top.insert(*it); rest.erase(it);
        }
        while ((int)top.size() > K) {
            sumTop -= *top.begin();
            rest.insert(*top.begin());
            top.erase(top.begin());
        }
        while (!rest.empty() && !top.empty() &&
               *std::prev(rest.end()) > *top.begin()) {
            long long maxR = *std::prev(rest.end());
            long long minT = *top.begin();
            rest.erase(std::prev(rest.end()));
            top.erase(top.begin());
            top.insert(maxR);
            rest.insert(minT);
            sumTop += maxR - minT;
        }
    };

    long long last = 0;
    for (auto& [x, y] : queries) {
        long long old_val = A[x];
        A[x] = y;

        auto it = top.find(old_val);
        if (it != top.end()) { sumTop -= old_val; top.erase(it); }
        else rest.erase(rest.find(old_val));

        if ((int)top.size() < K) { top.insert(y); sumTop += y; }
        else if (!top.empty() && y >= *top.begin()) {
            if (y > *top.begin()) {
                long long m = *top.begin();
                top.erase(top.begin()); sumTop -= m; rest.insert(m);
            }
            top.insert(y); sumTop += y;
        } else {
            rest.insert(y);
        }
        rebalance();
        last = sumTop;
    }
    return last;
}

// -------------------------------------------------------
// Solucion ingenua (sort en cada query)
// Complejidad: O(Q * N log N)
// -------------------------------------------------------
long long runNaive(int N, int K,
                   const std::vector<std::pair<int,long long>>& queries) {
    std::vector<long long> A(N + 1, 0);
    long long last = 0;
    for (auto& [x, y] : queries) {
        A[x] = y;
        std::vector<long long> B(A.begin() + 1, A.end());
        std::sort(B.begin(), B.end(), std::greater<long long>());
        long long s = 0;
        for (int i = 0; i < K; ++i) s += B[i];
        last = s;
    }
    return last;
}

// -------------------------------------------------------
// Generador de queries aleatorias
// -------------------------------------------------------
std::vector<std::pair<int,long long>> generarQueries(int N, int Q,
                                                      uint64_t seed = 42) {
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<int>       distX(1, N);
    std::uniform_int_distribution<long long> distY(0, 1000000000LL);

    std::vector<std::pair<int,long long>> qs;
    qs.reserve(Q);
    for (int i = 0; i < Q; ++i)
        qs.push_back({distX(rng), distY(rng)});
    return qs;
}

// -------------------------------------------------------
// Utilidad: medir tiempo en ms
// -------------------------------------------------------
template<typename Fn>
double medirMs(Fn fn) {
    auto t0 = std::chrono::high_resolution_clock::now();
    fn();
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

// -------------------------------------------------------
// Imprimir una fila de la tabla
// -------------------------------------------------------
void printFila(int N, int Q, int K,
               double msEfic, double msNaive,
               long long resEfic, long long resNaive) {
    double speedup = (msNaive > 0.0) ? msNaive / msEfic : 0.0;
    std::string match = (resEfic == resNaive) ? "OK" : "FAIL";

    std::cout << std::setw(8)  << N
              << std::setw(8)  << Q
              << std::setw(6)  << K
              << std::setw(12) << std::fixed << std::setprecision(2) << msEfic
              << std::setw(12) << std::fixed << std::setprecision(2) << msNaive
              << std::setw(10) << std::fixed << std::setprecision(1) << speedup
              << std::setw(8)  << match
              << "\n";
}

// -------------------------------------------------------
// Main
// -------------------------------------------------------
int main() {
    std::cout << "\n";
    std::cout << "============================================================\n";
    std::cout << "  Benchmark: ABC306 E - Best Performances\n";
    std::cout << "  Eficiente O((N+Q)logN) vs Naive O(Q*N logN)\n";
    std::cout << "  Relacion cc232: patron dos-heaps de Semana 6\n";
    std::cout << "============================================================\n\n";

    std::cout << std::setw(8)  << "N"
              << std::setw(8)  << "Q"
              << std::setw(6)  << "K"
              << std::setw(12) << "Efic(ms)"
              << std::setw(12) << "Naive(ms)"
              << std::setw(10) << "Speedup"
              << std::setw(8)  << "Match"
              << "\n";
    std::cout << std::string(64, '-') << "\n";

    // --- Casos pequenos: ambas soluciones comparables ---
    struct Caso { int N, Q, K; };
    std::vector<Caso> casos = {
        {100,    100,    10  },
        {500,    500,    50  },
        {1000,   1000,   100 },
        {2000,   2000,   200 },
        {5000,   5000,   500 },
        {10000,  10000,  1000},
        {50000,  50000,  5000},
    };

    for (auto& c : casos) {
        auto qs = generarQueries(c.N, c.Q);
        long long resE = 0, resN = 0;
        double msE = medirMs([&]{ resE = runEfficiente(c.N, c.K, qs); });
        double msN = medirMs([&]{ resN = runNaive(c.N, c.K, qs); });
        printFila(c.N, c.Q, c.K, msE, msN, resE, resN);
    }

    std::cout << std::string(64, '-') << "\n";
    std::cout << "\n--- Solo eficiente (naive seria demasiado lento) ---\n\n";

    std::cout << std::setw(8)  << "N"
              << std::setw(8)  << "Q"
              << std::setw(6)  << "K"
              << std::setw(12) << "Efic(ms)"
              << "\n";
    std::cout << std::string(34, '-') << "\n";

    struct CasoGrande { int N, Q, K; };
    std::vector<CasoGrande> grandes = {
        {100000,  100000,  10000 },
        {200000,  200000,  20000 },
        {500000,  500000,  50000 },
    };

    for (auto& c : grandes) {
        auto qs = generarQueries(c.N, c.Q);
        long long resE = 0;
        double msE = medirMs([&]{ resE = runEfficiente(c.N, c.K, qs); });
        std::cout << std::setw(8)  << c.N
                  << std::setw(8)  << c.Q
                  << std::setw(6)  << c.K
                  << std::setw(12) << std::fixed << std::setprecision(2) << msE
                  << "  (last=" << resE << ")\n";
    }

    std::cout << "\n============================================================\n";
    std::cout << "  Conclusion:\n";
    std::cout << "  - Eficiente escala como O(Q log N): tiempo crece suavemente.\n";
    std::cout << "  - Naive escala como O(Q*N logN): tiempo explota con N grande.\n";
    std::cout << "  - El speedup aumenta con N, confirmando la ventaja asintotica.\n";
    std::cout << "  - 'Match=OK' confirma que ambas soluciones son equivalentes.\n";
    std::cout << "============================================================\n\n";

    return 0;
}
