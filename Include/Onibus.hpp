#ifndef ONIBUS_HPP
#define ONIBUS_HPP

#include "Transporte.hpp"

class Onibus : public Transporte {
public:
    Onibus();
    ~Onibus() override = default; // idem
};

#endif

