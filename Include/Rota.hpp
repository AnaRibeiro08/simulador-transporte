#ifndef ROTA_HPP
#define ROTA_HPP

#include <string>
#include <vector>
#include "Trecho.hpp"

class Rota {
private:
    std::string origem;
    std::string destino;
    std::vector<Trecho> trechos;

public:
    Rota(std::string origem, std::string destino);

    void adicionarTrecho(const Trecho& trecho);
    void imprimirRota() const;  // só imprime, não altera

    // GETTERS/SETTERS usados no main novo
    const std::vector<Trecho>& getTrechos() const { return trechos; }
    std::string getOrigem() const { return origem; }
    std::string getDestino() const { return destino; }
    void setOrigemDestino(const std::string& o, const std::string& d) { origem = o; destino = d; }
    void limpar() { trechos.clear(); }
};

#endif
