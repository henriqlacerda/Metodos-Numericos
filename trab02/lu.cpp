#include "lu.h"

#include <cmath>

// confere se a matriz é quadrada
static bool ehQuadrada(const Matriz& A) {
    int n = A.size();
    if (n == 0) return false;
    for (int i = 0; i < n; i++)
        if ((int)A[i].size() != n) return false;
    return true;
}

// Doolittle: primeiro acha a linha k de U, depois a coluna k de L
bool fatoracaoLU(const Matriz& A, Matriz& L, Matriz& U) {
    if (!ehQuadrada(A)) return false;
    int n = A.size();

    L.assign(n, Vetor(n, 0.0));
    U.assign(n, Vetor(n, 0.0));

    for (int k = 0; k < n; k++) {
        for (int j = k; j < n; j++) {
            double soma = 0;
            for (int s = 0; s < k; s++) soma += L[k][s] * U[s][j];
            U[k][j] = A[k][j] - soma;
        }

        // pivô nulo, sem pivotamento não dá pra continuar
        if (!std::isfinite(U[k][k]) || std::fabs(U[k][k]) < EPS) return false;

        L[k][k] = 1;
        for (int i = k + 1; i < n; i++) {
            double soma = 0;
            for (int s = 0; s < k; s++) soma += L[i][s] * U[s][k];
            L[i][k] = (A[i][k] - soma) / U[k][k];
        }
    }
    return true;
}

// L y = b (diagonal de L é 1, então não divide)
Vetor substituicaoProgressiva(const Matriz& L, const Vetor& b) {
    int n = L.size();
    if ((int)b.size() != n) return {};

    Vetor y(n);
    for (int i = 0; i < n; i++) {
        double soma = 0;
        for (int j = 0; j < i; j++) soma += L[i][j] * y[j];
        y[i] = b[i] - soma;
    }
    return y;
}

// U x = y, começa pela última linha
Vetor substituicaoRegressiva(const Matriz& U, const Vetor& y) {
    int n = U.size();
    if ((int)y.size() != n) return {};

    Vetor x(n);
    for (int i = n - 1; i >= 0; i--) {
        if (std::fabs(U[i][i]) < EPS) return {};
        double soma = 0;
        for (int j = i + 1; j < n; j++) soma += U[i][j] * x[j];
        x[i] = (y[i] - soma) / U[i][i];
    }
    return x;
}

// A d = f  ->  L y = f  ->  U d = y
bool resolveLU(const Matriz& A, const Vetor& f, Vetor& d) {
    if (!ehQuadrada(A) || f.size() != A.size()) return false;

    Matriz L, U;
    if (!fatoracaoLU(A, L, U)) return false;

    Vetor y = substituicaoProgressiva(L, f);
    if (y.size() != A.size()) return false;

    Vetor x = substituicaoRegressiva(U, y);
    if (x.size() != A.size()) return false;

    d = x;
    return true;
}
