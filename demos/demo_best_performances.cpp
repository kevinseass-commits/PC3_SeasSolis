#include <iostream>
#include <vector>
#include <algorithm>
#include "TopKManager.h"

/**
 * Demo: muestra el estado interno de TopKManager
 * y compara con la solución ingenua en cada paso.
 */

long long naiveSumK(const std::vector<long long>& A, int N, int K) {
    std::vector<long long> B(A.begin() + 1, A.end());
    std::sort(B.begin(), B.end(), std::greater<long long>());
    long long s = 0;
    for (int i = 0; i < K; ++i) s += B[i];
    return s;
}

int main() {
    int N = 4, K = 2;
    std::vector<std::pair<int,long long>> ops = {
        {1,5},{2,1},{3,3},{4,2},{2,10},{1,0},{4,0},{3,1},{2,0},{3,0}
    };
    std::vector<long long> expected = {5,6,8,8,15,13,13,11,1,0};
    std::vector<long long> A_naive(N + 1, 0);

    // Versión eficiente (manual para mostrar top/rest)
    std::multiset<long long> top, rest;
    long long sumTop = 0;
    for (int i = 0; i < K; ++i) top.insert(0LL);
    for (int i = K; i < N; ++i) rest.insert(0LL);

    std::vector<long long> A(N + 1, 0);

    auto rebalance = [&]() {
        while ((int)top.size() < K && !rest.empty()) {
            auto it = std::prev(rest.end());
            sumTop += *it; top.insert(*it); rest.erase(it);
        }
        while ((int)top.size() > K) {
            sumTop -= *top.begin(); rest.insert(*top.begin()); top.erase(top.begin());
        }
        while (!rest.empty() && !top.empty() && *std::prev(rest.end()) > *top.begin()) {
            long long maxR = *std::prev(rest.end()), minT = *top.begin();
            rest.erase(std::prev(rest.end())); top.erase(top.begin());
            top.insert(maxR); rest.insert(minT); sumTop += maxR - minT;
        }
    };

    std::cout << "N=" << N << " K=" << K << "\n";
    std::cout << "-----------------------------------------------\n";

    for (int i = 0; i < (int)ops.size(); ++i) {
        int x = ops[i].first; long long y = ops[i].second;
        A_naive[x] = y;

        long long old = A[x]; A[x] = y;
        auto it = top.find(old);
        if (it != top.end()) { sumTop -= old; top.erase(it); }
        else rest.erase(rest.find(old));

        if ((int)top.size() < K) { top.insert(y); sumTop += y; }
        else if (!top.empty() && y >= *top.begin()) {
            if (y > *top.begin()) {
                long long m = *top.begin(); top.erase(top.begin()); sumTop -= m; rest.insert(m);
            }
            top.insert(y); sumTop += y;
        } else rest.insert(y);
        rebalance();

        long long naive = naiveSumK(A_naive, N, K);

        std::cout << "Update " << (i+1) << ": A[" << x << "]=" << y << "\n";
        std::cout << "  top (K mayores): [";
        for (auto it2 = top.rbegin(); it2 != top.rend(); ++it2)
            std::cout << *it2 << (std::next(it2) != top.rend() ? "," : "");
        std::cout << "]\n";
        std::cout << "  rest:            [";
        for (auto it2 = rest.rbegin(); it2 != rest.rend(); ++it2)
            std::cout << *it2 << (std::next(it2) != rest.rend() ? "," : "");
        std::cout << "]\n";
        std::cout << "  sumTop=" << sumTop << "  naive=" << naive
                  << "  esperado=" << expected[i]
                  << "  [" << (sumTop == expected[i] ? "OK" : "FAIL") << "]\n";
        std::cout << "-----------------------------------------------\n";
    }

    return 0;
}
