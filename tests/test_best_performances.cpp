#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
#include <random>
#include <set>
#include "TopKManager.h"

// -------------------------------------------------------
// Helper: solución naive para comparación
// -------------------------------------------------------
long long naiveSumTopK(const std::vector<long long>& A, int N, int K) {
    std::vector<long long> B(A.begin() + 1, A.end());
    std::sort(B.begin(), B.end(), std::greater<long long>());
    long long s = 0;
    for (int i = 0; i < K; ++i) s += B[i];
    return s;
}

// -------------------------------------------------------
// Solución eficiente reutilizable
// -------------------------------------------------------
struct BestPerf {
    int N, K;
    std::vector<long long> A;
    std::multiset<long long> top, rest;
    long long sumTop = 0;

    BestPerf(int n, int k) : N(n), K(k), A(n + 1, 0) {
        for (int i = 0; i < K && i < N; ++i) { top.insert(0LL); }
        for (int i = K; i < N; ++i) { rest.insert(0LL); }
    }

    void rebalance() {
        while ((int)top.size() < K && !rest.empty()) {
            auto it = std::prev(rest.end());
            sumTop += *it;
            top.insert(*it);
            rest.erase(it);
        }
        while ((int)top.size() > K) {
            sumTop -= *top.begin();
            rest.insert(*top.begin());
            top.erase(top.begin());
        }
        while (!rest.empty() && !top.empty() && *std::prev(rest.end()) > *top.begin()) {
            long long maxR = *std::prev(rest.end());
            long long minT = *top.begin();
            rest.erase(std::prev(rest.end()));
            top.erase(top.begin());
            top.insert(maxR); rest.insert(minT);
            sumTop += maxR - minT;
        }
    }

    long long update(int x, long long y) {
        long long old = A[x]; A[x] = y;
        auto it = top.find(old);
        if (it != top.end()) { sumTop -= old; top.erase(it); }
        else { rest.erase(rest.find(old)); }
        if ((int)top.size() < K) { top.insert(y); sumTop += y; }
        else if (!top.empty() && y >= *top.begin()) {
            if (y > *top.begin()) {
                long long m = *top.begin(); top.erase(top.begin()); sumTop -= m; rest.insert(m);
            }
            top.insert(y); sumTop += y;
        } else { rest.insert(y); }
        rebalance();
        return sumTop;
    }

    bool checkInvariant() const {
        if ((int)top.size() != std::min(K, N)) return false;
        if (!rest.empty() && !top.empty())
            if (*std::prev(rest.end()) > *top.begin()) return false;
        long long s = 0;
        for (auto v : top) s += v;
        return s == sumTop;
    }
};

// -------------------------------------------------------
// TEST 1: Caso del enunciado
// -------------------------------------------------------
void test_sample() {
    std::cout << "=== TEST 1: Muestra oficial ===\n";
    int N=4, K=2;
    std::vector<std::pair<int,long long>> ops = {
        {1,5},{2,1},{3,3},{4,2},{2,10},{1,0},{4,0},{3,1},{2,0},{3,0}
    };
    std::vector<long long> expected = {5,6,8,8,15,13,13,11,1,0};
    BestPerf bp(N, K);
    bool ok = true;
    for (int i = 0; i < (int)ops.size(); ++i) {
        long long r = bp.update(ops[i].first, ops[i].second);
        bool pass = (r == expected[i]);
        std::cout << "  Update " << (i+1) << ": got=" << r << " expected=" << expected[i]
                  << " [" << (pass ? "OK" : "FAIL") << "]\n";
        assert(pass && "Sample test failed");
        ok = ok && pass;
    }
    std::cout << "  Resultado: " << (ok ? "PASS" : "FAIL") << "\n\n";
}

// -------------------------------------------------------
// TEST 2: Caso mínimo N=1, K=1
// -------------------------------------------------------
void test_minimum() {
    std::cout << "=== TEST 2: Caso mínimo N=1, K=1 ===\n";
    BestPerf bp(1, 1);
    assert(bp.update(1, 7) == 7);
    assert(bp.checkInvariant());
    assert(bp.update(1, 0) == 0);
    assert(bp.checkInvariant());
    std::cout << "  PASS\n\n";
}

// -------------------------------------------------------
// TEST 3: Estructura vacía / todos ceros
// -------------------------------------------------------
void test_all_zeros() {
    std::cout << "=== TEST 3: Todos ceros, luego un update ===\n";
    int N=5, K=3;
    BestPerf bp(N, K);
    // Inicialmente todo 0, f(A)=0
    long long r = bp.update(1, 0); // no-op efectivo
    assert(r == 0);
    assert(bp.checkInvariant());
    std::cout << "  Despues de update(1,0): " << r << " [OK]\n";
    r = bp.update(3, 100);
    assert(r == 100);
    assert(bp.checkInvariant());
    std::cout << "  Despues de update(3,100): " << r << " [OK]\n";
    std::cout << "  PASS\n\n";
}

// -------------------------------------------------------
// TEST 4: Duplicados
// -------------------------------------------------------
void test_duplicates() {
    std::cout << "=== TEST 4: Duplicados y empates ===\n";
    int N=5, K=3;
    BestPerf bp(N, K);
    bp.update(1, 5);
    bp.update(2, 5);
    bp.update(3, 5);
    long long r = bp.update(4, 5);
    assert(r == 15);
    assert(bp.checkInvariant());
    std::cout << "  4 updates con valor=5, K=3: sumTop=" << r << " [OK]\n";
    r = bp.update(1, 0);
    assert(r == 15);
    assert(bp.checkInvariant());
    std::cout << "  Eliminar un 5 (queda 5+5+5=15): " << r << " [OK]\n";
    std::cout << "  PASS\n\n";
}

// -------------------------------------------------------
// TEST 5: Invariante explícito (reto transversal)
// -------------------------------------------------------
void test_invariant() {
    std::cout << "=== TEST 5: Verificacion de invariante ===\n";
    int N=6, K=3;
    BestPerf bp(N, K);
    std::vector<std::pair<int,long long>> ops2 = {{1,10},{2,20},{3,5},{4,15},{5,1},{6,30},{3,25},{2,0}};
    for (auto& [x,y] : ops2) {
        bp.update(x, y);
        bool inv = bp.checkInvariant();
        assert(inv && "Invariante roto tras update");
    }
    std::cout << "  Invariante verificado en cada paso: PASS\n\n";
}

// -------------------------------------------------------
// TEST 6: Comparación contra versión ingenua (reto transversal 4)
// -------------------------------------------------------
void test_vs_naive() {
    std::cout << "=== TEST 6: Comparacion eficiente vs. ingenua ===\n";
    int N=8, K=3;
    std::vector<long long> A_naive(N + 1, 0);
    BestPerf bp(N, K);

    std::vector<std::pair<int,long long>> ops3 = {
        {1,10},{3,7},{2,15},{5,3},{4,12},{6,8},{7,20},{8,1},{2,0},{1,5}
    };

    bool all_match = true;
    for (auto& [x,y] : ops3) {
        A_naive[x] = y;
        long long naive_ans = naiveSumTopK(A_naive, N, K);
        long long fast_ans  = bp.update(x, y);
        bool match = (naive_ans == fast_ans);
        std::cout << "  update(" << x << "," << y << "): naive=" << naive_ans
                  << " fast=" << fast_ans << " [" << (match ? "OK" : "FAIL") << "]\n";
        assert(match && "Mismatch naive vs fast");
        all_match = all_match && match;
    }
    std::cout << "  Resultado: " << (all_match ? "PASS" : "FAIL") << "\n\n";
}

// -------------------------------------------------------
// TEST 7: Prueba aleatoria pequeña (reto transversal 5)
// -------------------------------------------------------
void test_random_small() {
    std::cout << "=== TEST 7: Prueba aleatoria pequena (reto transversal 5) ===\n";
    std::mt19937_64 rng(42);
    int N = 10, K = 4, Q = 50;
    std::vector<long long> A_naive(N + 1, 0);
    BestPerf bp(N, K);

    int failures = 0;
    for (int q = 0; q < Q; ++q) {
        int x = (int)(rng() % N) + 1;
        long long y = (long long)(rng() % 100);
        A_naive[x] = y;
        long long naive_ans = naiveSumTopK(A_naive, N, K);
        long long fast_ans  = bp.update(x, y);
        bool match = (naive_ans == fast_ans);
        if (!match) {
            std::cout << "  FAIL en q=" << q << ": update(" << x << "," << y
                      << ") naive=" << naive_ans << " fast=" << fast_ans << "\n";
            ++failures;
        }
        assert(bp.checkInvariant() && "Invariante roto en prueba aleatoria");
    }
    std::cout << "  " << Q << " operaciones aleatorias: " << (failures == 0 ? "PASS" : "FAIL")
              << " (" << failures << " fallos)\n\n";
}

// -------------------------------------------------------
// TEST 8: Reto específico - sacar del top y volver a insertar
// -------------------------------------------------------
void test_reto_especifico() {
    std::cout << "=== TEST 8 (Reto especifico): Sacar del top K y re-insertar ===\n";
    // N=5, K=2. Valores: [10, 20, 5, 3, 1] => top={20,10}, sumTop=30
    int N=5, K=2;
    BestPerf bp(N, K);
    bp.update(1, 10);
    bp.update(2, 20);
    bp.update(3, 5);
    bp.update(4, 3);
    long long r = bp.update(5, 1);
    std::cout << "  A=[10,20,5,3,1], K=2: sumTop=" << r << " (esperado=30)\n";
    assert(r == 30);
    assert(bp.checkInvariant());

    // Sacar el valor 20 (sale del top K)
    r = bp.update(2, 0);
    std::cout << "  Despues de A[2]=0: A=[10,0,5,3,1], sumTop=" << r << " (esperado=15)\n";
    assert(r == 15);
    assert(bp.checkInvariant());

    // Re-insertar un valor grande en A[2]
    r = bp.update(2, 25);
    std::cout << "  Despues de A[2]=25: A=[10,25,5,3,1], sumTop=" << r << " (esperado=35)\n";
    assert(r == 35);
    assert(bp.checkInvariant());

    std::cout << "  PASS\n\n";
}

// -------------------------------------------------------
// MAIN
// -------------------------------------------------------
int main() {
    std::cout << "============================================\n";
    std::cout << "  PC3 - AtCoder ABC306 E - Best Performances\n";
    std::cout << "  Tests unitarios\n";
    std::cout << "============================================\n\n";

    test_sample();
    test_minimum();
    test_all_zeros();
    test_duplicates();
    test_invariant();
    test_vs_naive();
    test_random_small();
    test_reto_especifico();

    std::cout << "============================================\n";
    std::cout << "  Todos los tests: PASS\n";
    std::cout << "============================================\n";
    return 0;
}
