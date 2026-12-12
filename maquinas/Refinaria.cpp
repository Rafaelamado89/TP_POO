#include "Refinaria.h"
#include "Item.h"
#include "ResumoInstante.h"
#include "Settings.h"

Refinaria::Refinaria(Direcao saida)
    : Maquina('R', Settings::refinaria_custo, saida), item(nullptr), instantesRestantes(0) {}

Refinaria::Refinaria(const Refinaria& outra)
    : Maquina(outra), item(outra.item == nullptr ? nullptr : outra.item->clona()),
      instantesRestantes(outra.instantesRestantes) {}

Refinaria::~Refinaria() {
    delete item;
}

Maquina* Refinaria::clona() const { return new Refinaria(*this); }

bool Refinaria::recebe(Item* novo) {
    if (novo == nullptr || item != nullptr || !novo->isMateriaPrima()) {
        return false;
    }
    item = novo;
    instantesRestantes = duracaoEfetiva(Settings::refinaria_duracao);
    marcaAtividade();
    return true;
}

void Refinaria::atua(Maquina* destino, Terreno*, ResumoInstante& resumo) {
    if (item == nullptr || agiuNesteInstante) {
        return;
    }
    if (item->isMateriaPrima()) {
        if (--instantesRestantes > 0) {
            return;
        }
        Item* produto = item->refina();
        resumo.aconteceu("refinou " + std::string(1, item->getSimbolo()) + " em " +
                         std::string(1, produto->getSimbolo()));
        delete item;
        item = produto;
        marcaAtividade();
        return;
    }
    if (destino != nullptr && destino->recebe(item)) {
        item = nullptr;
    } else {
        resumo.aconteceu("parada: a saida nao aceita");
    }
}

std::string Refinaria::getDescricao() const {
    if (item == nullptr) {
        return "refinaria, item: nenhum";
    }
    if (item->isMateriaPrima()) {
        return "refinaria, a refinar: " + item->getNome() + " (faltam " + std::to_string(instantesRestantes) +
               " instantes)";
    }
    return "refinaria, produto por entregar: " + item->getNome();
}
