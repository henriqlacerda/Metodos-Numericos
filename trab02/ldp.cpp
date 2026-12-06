#include "ldp.h"

#include <cmath>
#include <cstddef>

namespace {

constexpr double EPS_LDP = 1e-12;

void criar_matriz_identidade(Matriz& matriz_alvo, std::size_t n) {
    matriz_alvo.assign(n, Vetor(n, 0.0));
    for (std::size_t i = 0; i < n; ++i) {
        matriz_alvo[i][i] = 1.0;
    }
}

double calcular_multiplicador(double a, double b) {
    return -a / b;
}

// Zera os elementos abaixo do pivô (eliminação sem pivotamento) e guarda os fatores em L
int pivotear(std::size_t linha, std::size_t coluna, Matriz& matriz_U, Matriz& matriz_L) {
    if (std::fabs(matriz_U[linha][coluna]) < EPS_LDP) {
        return -1;
    }

    const std::size_t n = matriz_U.size();
    for (std::size_t i = linha + 1; i < n; ++i) {
        double multiplicador = calcular_multiplicador(matriz_U[i][coluna], matriz_U[linha][coluna]);
        matriz_L[i][coluna] = -multiplicador;

        for (std::size_t j = coluna; j < n; ++j) {
            matriz_U[i][j] = matriz_U[i][j] + (multiplicador * matriz_U[linha][j]);
        }
        matriz_U[i][coluna] = 0.0;
    }

    return 0;
}

// Resolve L * y = b (triangular inferior)
Vetor substituicoes_retroativasL(const Matriz& matriz_L, const Vetor& b) {
    const std::size_t n = matriz_L.size();
    Vetor y(n, 0.0);

    for (std::size_t i = 0; i < n; ++i) {
        double soma = 0.0;
        for (std::size_t j = 0; j < i; ++j) {
            soma += matriz_L[i][j] * y[j];
        }
        y[i] = (b[i] - soma) / matriz_L[i][i];
    }

    return y;
}

// Resolve P * d = z (triangular superior)
Vetor substituicoes_retroativasU(const Matriz& matriz_P, const Vetor& z) {
    const std::size_t n = matriz_P.size();
    Vetor d(n, 0.0);

    for (std::size_t i = n; i-- > 0;) {
        double soma = 0.0;
        for (std::size_t j = i + 1; j < n; ++j) {
            soma += matriz_P[i][j] * d[j];
        }
        d[i] = (z[i] - soma) / matriz_P[i][i];
    }

    return d;
}

}  // namespace

bool fatoracaoLDP(const Matriz& A, Matriz& L, Vetor& D, Matriz& P) {
    const std::size_t n = A.size();
    if (n == 0) {
        return false;
    }
    for (const Vetor& linha : A) {
        if (linha.size() != n) {
            return false;
        }
    }

    Matriz matriz_U = A;
    criar_matriz_identidade(L, n);
    criar_matriz_identidade(P, n);
    D.assign(n, 0.0);

    // 1. Executa eliminação de Gauss sem pivotação para obter L e U
    for (std::size_t k = 0; k < n; ++k) {
        if (pivotear(k, k, matriz_U, L) != 0) {
            return false;
        }
    }

    // 2. Extrai D = diag(U) e P = D⁻¹ * U (triangular superior com diagonal unitária)
    for (std::size_t i = 0; i < n; ++i) {
        if (std::fabs(matriz_U[i][i]) < EPS_LDP) {
            return false;
        }
        D[i] = matriz_U[i][i];
        P[i][i] = 1.0;

        for (std::size_t j = i + 1; j < n; ++j) {
            P[i][j] = matriz_U[i][j] / D[i];
        }
    }

    return true;
}

bool resolveLDP(const Matriz& A, const Vetor& f, Vetor& d) {
    const std::size_t n = A.size();
    if (n == 0 || f.size() != n) {
        return false;
    }

    Matriz L;
    Vetor D;
    Matriz P;
    if (!fatoracaoLDP(A, L, D, P)) {
        return false;
    }

    // 1. L * y = f
    Vetor y = substituicoes_retroativasL(L, f);

    // 2. D * z = y
    Vetor z(n, 0.0);
    for (std::size_t i = 0; i < n; ++i) {
        z[i] = y[i] / D[i];
    }

    // 3. P * d = z
    d = substituicoes_retroativasU(P, z);
    return true;
}