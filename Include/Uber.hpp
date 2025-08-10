#ifndef UBER_HPP
#define UBER_HPP

#include "Transporte.hpp"

class Uber : public Transporte {
public:
    Uber();
    ~Uber() override = default; // garante que o vtable seja emitido
};

#endif
