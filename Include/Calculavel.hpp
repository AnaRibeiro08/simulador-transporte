#ifndef CALCULAVEL_HPP
#define CALCULAVEL_HPP

class Calculavel {
public:
    virtual double calcularTempo(double distancia) = 0;
    virtual double calcularCusto(double distancia) = 0;
    virtual ~Calculavel() {}
};

#endif
