#include "Rota.hpp"
#include <iostream>
#include <iomanip>

Rota::Rota(std::string o, std::string d)
    : origem(std::move(o)), destino(std::move(d)) {}

void Rota::adicionarTrecho(const Trecho& trecho) {
    trechos.push_back(trecho);
}

void Rota::imprimirRota() const {
    double tempoTotal = 0.0, custoTotal = 0.0;

    std::cout << "Rota de " << origem << " até " << destino << ":\n\n";
    for (const auto& t : trechos) {
        t.exibirResumo();
        tempoTotal += t.getTempo();
        custoTotal += t.getCusto();
        std::cout << "\n";
    }

    std::cout << "Tempo Total: " << std::fixed << std::setprecision(2) << tempoTotal << " h\n";
    std::cout << "Custo Total: R$ " << std::fixed << std::setprecision(2) << custoTotal << "\n";
}
