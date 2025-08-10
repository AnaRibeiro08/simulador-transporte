#ifndef TRANSPORTE_HPP
#define TRANSPORTE_HPP

#include <string>
#include "Calculavel.hpp"

class Transporte : public Calculavel {
protected:
    std::string tipo;
    double velocidadeMedia;
    double custoPorKm;

public:
    Transporte(std::string tipo, double velocidade, double custo);
    std::string getTipo() const;
    double calcularTempo(double distancia) override;
    double calcularCusto(double distancia) override;
    virtual ~Transporte() {}
};

#endif
