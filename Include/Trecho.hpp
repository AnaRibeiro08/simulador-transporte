#ifndef TRECHO_HPP
#define TRECHO_HPP

#include <memory>
#include "Transporte.hpp"
#include "Uber.hpp" // para detectar Uber no cálculo com multiplicador (opcional)

class Trecho {
private:
    std::shared_ptr<Transporte> transporte;
    double distancia;           // km
    double multiplicadorCusto;  // 1.0 = normal

public:
    // OBS: terceiro parâmetro com default (permite usar 2 ou 3 args)
    Trecho(std::shared_ptr<Transporte> transporte, double distancia, double mult = 1.0);

    // Métodos de cálculo (agora const)
    double getTempo() const;
    double getCusto() const;

    void exibirResumo() const;

    // GETTERS para o main formatar a tabela
    std::shared_ptr<Transporte> getTransporte() const { return transporte; }
    double getDistancia() const { return distancia; }
};

#endif
