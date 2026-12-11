#include "Maquina.h"

#include <algorithm>
#include <stdexcept>
#include "Settings.h"

Maquina::Maquina(char simbolo, int custo, Direcao saida)
    : agiuNesteInstante(false), simbolo(simbolo), custo(custo), saida(saida) {}

Maquina::Maquina(const Maquina& outra)
    : agiuNesteInstante(false), simbolo(outra.simbolo), custo(outra.custo), saida(outra.saida) {}

Maquina::~Maquina() {}

char Maquina::getSimbolo() const { return simbolo; }
int Maquina::getCusto() const { return custo; }
Direcao Maquina::getSaida() const { return saida; }
void Maquina::setSaida(Direcao saida) { this->saida = saida; }

void Maquina::marcaAtividade() { agiuNesteInstante = true; }
void Maquina::fimInstante() { agiuNesteInstante = false; }

int Maquina::custoMelhoria() const { return 0; }
bool Maquina::melhora() { return false; }

void Maquina::associa(Engenheiro* e) {
    if (e != nullptr && std::find(engenheiros.begin(), engenheiros.end(), e) == engenheiros.end()) {
        engenheiros.push_back(e);
    }
}

void Maquina::desassocia(Engenheiro* e) {
    auto it = std::find(engenheiros.begin(), engenheiros.end(), e);
    if (it != engenheiros.end()) {
        engenheiros.erase(it);
    }
}

int Maquina::getNumEngenheiros() const { return static_cast<int>(engenheiros.size()); }

const Engenheiro* Maquina::getEngenheiro(int i) const {
    if (i < 0 || i >= getNumEngenheiros()) {
        throw std::out_of_range("Maquina: engenheiro fora da lista");
    }
    return engenheiros[i];
}

int Maquina::duracaoEfetiva(int base) const {
    const int reduzida = base - getNumEngenheiros() * Settings::engenheiro_reducao_duracao;
    if (reduzida < Settings::maquina_duracao_minima) {
        return std::min(base, Settings::maquina_duracao_minima);   // os engenheiros nunca a fazem aumentar
    }
    return reduzida;
}
