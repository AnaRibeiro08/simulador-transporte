#include "Trecho.hpp"
#include <iostream>
#include <iomanip>

Trecho::Trecho(std::shared_ptr<Transporte> t, double d, double mult)
    : transporte(std::move(t)), distancia(d), multiplicadorCusto(mult) {}

double Trecho::getTempo() const {
    return transporte->calcularTempo(distancia);
}

double Trecho::getCusto() const {
    // se for Uber e multiplicador diferente de 1, aplica “dinâmica”
    if (multiplicadorCusto != 1.0 && std::dynamic_pointer_cast<Uber>(transporte)) {
        return transporte->calcularCusto(distancia) * multiplicadorCusto;
    }
    return transporte->calcularCusto(distancia);
}

void Trecho::exibirResumo() const {
    std::cout << "- Transporte: " << transporte->getTipo() << "\n"
              << "  Distância: " << distancia << " km\n"
              << "  Tempo:     " << std::fixed << std::setprecision(2) << getTempo() << " h\n"
              << "  Custo:     R$ " << std::fixed << std::setprecision(2) << getCusto() << "\n";
}
