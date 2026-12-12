#include "Silo.h"
#include <sstream>
#include "Aleatorio.h"
#include "Item.h"
#include "ResumoInstante.h"
#include "Settings.h"

Silo::Silo(Direcao saida)
    : Maquina('S', Settings::silo_custo, saida),
      itens(nullptr), numItens(0), novos(0), probPerda(Settings::silo_prob_perda) {}

Silo::Silo(const Silo& outra)
    : Maquina(outra), itens(nullptr), numItens(outra.numItens), novos(0), probPerda(outra.probPerda) {
    if (numItens > 0) {
        itens = new Item*[numItens];
        for (int i = 0; i < numItens; i++) {
            itens[i] = outra.itens[i]->clona();
        }
    }
}

Maquina* Silo::clona() const { return new Silo(*this); }

Silo::~Silo() {
    for (int i = 0; i < numItens; i++) {
        delete itens[i];
    }
    delete[] itens;
}

// O array cresce uma posicao de cada vez, para nao usar mais memoria do que a necessaria
bool Silo::recebe(Item* novo) {
    if (novo == nullptr) {
        return false;
    }
    Item** maior = new Item*[numItens + 1];
    for (int i = 0; i < numItens; i++) {
        maior[i] = itens[i];
    }
    maior[numItens] = novo;
    delete[] itens;
    itens = maior;
    numItens++;
    novos++;
    return true;
}

void Silo::fimInstante() {
    Maquina::fimInstante();
    novos = 0;
}

Item* Silo::retiraMaisAntigo() {
    Item* antigo = itens[0];
    if (numItens == 1) {
        delete[] itens;
        itens = nullptr;
    } else {
        Item** menor = new Item*[numItens - 1];
        for (int i = 1; i < numItens; i++) {
            menor[i - 1] = itens[i];
        }
        delete[] itens;
        itens = menor;
    }
    numItens--;
    return antigo;
}

void Silo::atua(Maquina* destino, Terreno*, ResumoInstante& resumo) {
    int antigos = numItens - novos;   // os que ja ca estavam no inicio do instante

    if (antigos > 0 && Aleatorio::entre(1, 100) <= probPerda) {
        Item* perdido = retiraMaisAntigo();
        resumo.aconteceu("perdeu " + std::string(1, perdido->getSimbolo()));
        delete perdido;
        --antigos;
    }
    if (antigos > 0) {
        if (destino != nullptr && destino->recebe(itens[0])) {
            retiraMaisAntigo();   // o destino ficou com ele: nao se apaga
        } else {
            resumo.aconteceu("parado: a saida nao aceita");
        }
    }
}

int Silo::custoMelhoria() const { return Settings::silo_melhoria_custo; }

bool Silo::melhora() {
    if (probPerda == 0) {
        return false;
    }
    probPerda -= Settings::silo_melhoria_reducao_prob;
    if (probPerda < 0) {
        probPerda = 0;
    }
    return true;
}

std::string Silo::getDescricao() const {
    std::ostringstream texto;
    texto << "silo, itens: " << numItens << " (";
    for (int i = 0; i < numItens; i++) {
        texto << itens[i]->getSimbolo();
    }
    texto << "), perda: " << probPerda << "%";
    return texto.str();
}
