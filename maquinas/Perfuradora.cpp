#include "Perfuradora.h"
#include <sstream>
#include "Aleatorio.h"
#include "Item.h"
#include "MateriaPrima.h"
#include "ResumoInstante.h"
#include "Settings.h"
#include "Terreno.h"

Perfuradora::Perfuradora(Direcao saida)
    : Maquina('P', Settings::perfuradora_custo, saida), item(nullptr), instantes(0), probPerda(Settings::perfuradora_prob_perda) {}

Perfuradora::Perfuradora(const Perfuradora& outra)
    : Maquina(outra), item(outra.item == nullptr ? nullptr : outra.item->clona()), instantes(outra.instantes),
      probPerda(outra.probPerda) {}

Perfuradora::~Perfuradora() {
    delete item;
}

Maquina* Perfuradora::clona() const { return new Perfuradora(*this); }

bool Perfuradora::recebe(Item*) { return false; }

void Perfuradora::atua(Maquina* destino, Terreno* terreno, ResumoInstante& resumo) {
    if (agiuNesteInstante) {
        return;
    }
    if (item != nullptr) {
        if (destino != nullptr && destino->recebe(item)) {
            item = nullptr;
        } else {
            resumo.aconteceu("parada: a saida nao aceita");
        }
        return;
    }
    if (++instantes < duracaoEfetiva(Settings::perfuradora_periodo)) {
        return;
    }
    instantes = 0;
    Item* extraido = terreno->extrai();
    if (extraido == nullptr) {
        return;   // nao e um deposito (ou esgotou)
    }
    if (Aleatorio::entre(1, 100) <= probPerda) {
        resumo.aconteceu("perdeu " + std::string(1, extraido->getSimbolo()) + " na extracao");
        delete extraido;
        return;
    }
    resumo.aconteceu("extraiu " + std::string(1, extraido->getSimbolo()));
    item = extraido;
    marcaAtividade();
}

int Perfuradora::custoMelhoria() const { return Settings::perfuradora_melhoria_custo; }

bool Perfuradora::melhora() {
    if (probPerda == 0) {
        return false;
    }
    probPerda -= Settings::perfuradora_melhoria_reducao_prob;
    if (probPerda < 0) {
        probPerda = 0;
    }
    return true;
}

std::string Perfuradora::getDescricao() const {
    std::ostringstream texto;
    texto << "perfuradora, ";
    if (item == nullptr) {
        texto << "item: nenhum, progresso: " << instantes << "/" << duracaoEfetiva(Settings::perfuradora_periodo)
              << " instantes";
    } else {
        texto << "item por entregar: " << item->getNome();
    }
    texto << ", perda: " << probPerda << "%";
    return texto.str();
}
