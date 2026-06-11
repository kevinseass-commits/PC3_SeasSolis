#pragma once

#include <cassert>
#include <set>
#include <cstdint>
#include <stdexcept>

/**
 * TopKManager - Mantiene dinámicamente la suma de los K elementos más grandes.
 *
 * Inspirado en el patrón de dos heaps de la librería cc232 (Semana 6):
 *   - top:  multiset con los K elementos mayores (análogo al max-heap de los tops)
 *   - rest: multiset con los elementos restantes
 *
 * Invariante:
 *   - |top| == min(K, N_insertados)
 *   - todo elemento en top >= todo elemento en rest
 *   - sumTop == suma de los elementos en top
 *
 * Complejidad por operación: O(log N)
 */
class TopKManager {
public:
    explicit TopKManager(int k) : K_(k), sumTop_(0) {}

    /**
     * Actualiza el valor del índice i de old_val a new_val.
     * Si el índice ya tiene un valor, se elimina ese valor de la estructura.
     */
    void update(long long old_val, long long new_val) {
        // Eliminar old_val de donde esté
        remove_value(old_val);
        // Insertar new_val
        insert_value(new_val);
        // Re-balancear
        rebalance();
    }

    long long sumTop() const { return sumTop_; }

    int topSize()  const { return static_cast<int>(top_.size()); }
    int restSize() const { return static_cast<int>(rest_.size()); }

    /**
     * Verifica el invariante: |top| == K (o menos si hay pocos elementos)
     * y todo elemento de top >= todo elemento de rest.
     */
    bool checkInvariant() const {
        int expected = static_cast<int>(top_.size() + rest_.size());
        int sz = static_cast<int>(top_.size());
        int expected_top = std::min(K_, expected);
        if (sz != expected_top) return false;

        // Verificar que el mínimo de top >= máximo de rest
        if (!top_.empty() && !rest_.empty()) {
            if (*top_.begin() < *rest_.rbegin()) return false;
        }

        // Verificar suma
        long long s = 0;
        for (auto v : top_) s += v;
        if (s != sumTop_) return false;

        return true;
    }

    /**
     * Imprime estado interno útil para depuración.
     */
    void debugPrint(std::ostream& out) const {
        out << "[top(" << top_.size() << ")]: ";
        for (auto it = top_.rbegin(); it != top_.rend(); ++it)
            out << *it << " ";
        out << "\n[rest(" << rest_.size() << ")]: ";
        for (auto it = rest_.rbegin(); it != rest_.rend(); ++it)
            out << *it << " ";
        out << "\nsumTop = " << sumTop_ << "\n";
    }

private:
    int K_;
    long long sumTop_;
    std::multiset<long long> top_;   // K mayores
    std::multiset<long long> rest_;  // el resto

    void remove_value(long long val) {
        auto it = top_.find(val);
        if (it != top_.end()) {
            sumTop_ -= val;
            top_.erase(it);
        } else {
            auto it2 = rest_.find(val);
            if (it2 != rest_.end()) {
                rest_.erase(it2);
            }
        }
    }

    void insert_value(long long val) {
        // Si top no está lleno, insertar directamente en top
        if (static_cast<int>(top_.size()) < K_) {
            top_.insert(val);
            sumTop_ += val;
        } else if (!top_.empty() && val > *top_.begin()) {
            // val es mayor que el mínimo de top: reemplazar
            long long minTop = *top_.begin();
            top_.erase(top_.begin());
            sumTop_ -= minTop;
            rest_.insert(minTop);

            top_.insert(val);
            sumTop_ += val;
        } else {
            rest_.insert(val);
        }
    }

    void rebalance() {
        // Si top tiene menos de K y rest tiene elementos, mover el mayor de rest a top
        while (static_cast<int>(top_.size()) < K_ && !rest_.empty()) {
            auto it = std::prev(rest_.end());
            long long val = *it;
            rest_.erase(it);
            top_.insert(val);
            sumTop_ += val;
        }
        // Si top tiene más de K (no debería pasar, pero por seguridad)
        while (static_cast<int>(top_.size()) > K_) {
            long long minTop = *top_.begin();
            top_.erase(top_.begin());
            sumTop_ -= minTop;
            rest_.insert(minTop);
        }
    }
};
