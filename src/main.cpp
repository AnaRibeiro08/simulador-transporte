#include <iostream>
#include <iomanip>
#include <memory>
#include <limits>
#include <string>
#include "Rota.hpp"
#include "Bicicleta.hpp"
#include "Onibus.hpp"
#include "Uber.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

using std::cin;
using std::cout;
using std::endl;
using std::fixed;
using std::left;
using std::right;
using std::setprecision;
using std::setw;
using std::shared_ptr;
using std::string;

// ----------------- helpers -----------------
void prepararConsole() {
#ifdef _WIN32
    // melhora acentos no Windows (quando possível)
    SetConsoleOutputCP(CP_UTF8);
#endif
    //std::ios::sync_with_stdio(false);//
   // cin.tie(nullptr);
}

int lerOpcao(int de, int ate) {
    int op;
    while (true) {
        cout << "> "<< std::flush;
        if (cin >> op && op >= de && op <= ate) {
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return op;
        }
        cout << "Entrada inválida. Digite um número de " << de << " a " << ate << ".\n";
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double lerDoublePositivo(const string& texto) {
    double v;
    while (true) {
        cout << texto << std::flush;
        if (cin >> v && v > 0.0) {
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return v;
        }
        cout << "Valor inválido. Digite um número maior que zero.\n";
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

string lerLinha(const string& texto) {
    cout << texto <<std::flush;
    string s;
    std::getline(cin, s);
    return s;
}

string formatTempo(double horas) {
    // converte 0.48 h -> "0h 29m"
    if (horas < 0) horas = 0;
    long totalMin = static_cast<long>(horas * 60.0 + 0.5); // arredonda
    long h = totalMin / 60;
    long m = totalMin % 60;
    return std::to_string(h) + "h " + (m < 10 ? "0" : "") + std::to_string(m) + "m";
}

shared_ptr<Transporte> escolherTransporte() {
    cout << "\nEscolha o transporte:\n"
         << "  1) Bicicleta (15 km/h, R$0,00/km)\n"
         << "  2) Ônibus    (40 km/h, R$0,10/km)\n"
         << "  3) Uber      (50 km/h, R$2,00/km)\n";
    int op = lerOpcao(1, 3);
    if (op == 1) return std::make_shared<Bicicleta>();
    if (op == 2) return std::make_shared<Onibus>();
    return std::make_shared<Uber>();
}

void imprimirTabela(const Rota& rota, const std::vector<Trecho>& trechos) {
    cout << "\n";
    cout << "Rota de " << rota.getOrigem() << " até " << rota.getDestino() << "\n\n";

    // cabeçalho
    cout << left  << setw(12) << "Transporte"
         << right << setw(10) << "Dist(km)"
         << right << setw(12) << "Tempo"
         << right << setw(12) << "Custo(R$)"
         << "\n";
    cout << std::string(46, '-') << "\n";

    double totalTempo = 0, totalCusto = 0;
    for (const auto& t : trechos) {
        double tempo = t.getTempo();
        double custo = t.getCusto();
        totalTempo += tempo;
        totalCusto += custo;

        cout << left  << setw(12) << t.getTransporte()->getTipo()
             << right << setw(10) << fixed << setprecision(2) << t.getDistancia()
             << right << setw(12) << formatTempo(tempo)
             << right << setw(12) << fixed << setprecision(2) << custo
             << "\n";
    }

    cout << std::string(46, '-') << "\n";
    cout << left << setw(22) << "Totais:"
         << right << setw(12) << formatTempo(totalTempo)
         << right << setw(12) << fixed << setprecision(2) << totalCusto
         << "\n\n";
}

// ----------------- main -----------------
int main() {
    prepararConsole();

    // origem/destino
    string origem = lerLinha("Origem: ");
    string destino = lerLinha("Destino: ");
    Rota rota(origem, destino);

    while (true) {
        cout << "\n=== Simulador de Transporte ===\n"
             << "1) Adicionar trecho\n"
             << "2) Mostrar rota\n"
             << "3) Limpar rota\n"
             << "4) Trocar origem/destino\n"
             << "5) Sair\n";
        int op = lerOpcao(1, 5);

        if (op == 1) {
            auto tr = escolherTransporte();
            double dist = lerDoublePositivo("Distância do trecho (km): ");
            // opcional: multiplicador de pico só para Uber
            double mult = 1.0;
            if (std::dynamic_pointer_cast<Uber>(tr)) {
                cout << "Multiplicador dinâmico (1.0 = normal). Ex.: 1.3 para 30% a mais.\n";
                mult = lerDoublePositivo("Digite o multiplicador: ");
                if (mult < 0.01) mult = 1.0;
            }
            rota.adicionarTrecho(Trecho(tr, dist, mult));
            cout << "Trecho adicionado!\n";
        }
        else if (op == 2) {
            const auto& trechos = rota.getTrechos();
            if (trechos.empty()) {
                cout << "Nenhum trecho adicionado ainda.\n";
            } else {
                imprimirTabela(rota, trechos);
            }
        }
        else if (op == 3) {
            rota.limpar();
            cout << "Rota limpa.\n";
        }
        else if (op == 4) {
            origem = lerLinha("Nova origem: ");
            destino = lerLinha("Novo destino: ");
            rota.setOrigemDestino(origem, destino);
            cout << "Atualizado!\n";
        }
        else { // 5
            cout << "Até mais!\n";
            break;
        }
    }
    return 0;
}
