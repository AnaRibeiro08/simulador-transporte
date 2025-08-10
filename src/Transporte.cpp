#include "Transporte.hpp"

Transporte::Transporte(std::string tipo, double velocidade, double custo)
    : tipo(tipo), velocidadeMedia(velocidade), custoPorKm(custo) {}

std::string Transporte::getTipo() const {
    return tipo;
}

double Transporte::calcularTempo(double distancia) {
    return distancia / velocidadeMedia;
}

double Transporte::calcularCusto(double distancia) {
    return distancia * custoPorKm;
}
