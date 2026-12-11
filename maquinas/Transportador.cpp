#include "Transportador.h"
#include <sstream>
#include "Item.h"
#include "Settings.h"

Transportador::Transportador(Direcao saida)
    : Maquina('>', Settings::transportador_custo, saida), item(nullptr) {}

Transportador::Transportador(const Transportador& outra)
    : Maquina(outra), item(outra.item == nullptr ? nullptr : outra.item->clona()) {}

Transportador::~Transportador() {
    delete item;
}

Maquina* Transportador::clona() const { return new Transportador(*this); }

char Transportador::getSimbolo() const {
    if (item != nullptr) {
        return item->getSimbolo();
    }
    switch (getSaida()) {
        case Cima:
            return '^';
        case Baixo:
            return 'v';
        case Esquerda:
            return '<';
        default:
            return '>';
    }
}

bool Transportador::recebe(Item* novo) {
    if (novo == nullptr || item != nullptr) {
        return false;
    }
    item = novo;
    marcaAtividade();
    return true;
}

void Transportador::atua(Maquina* destino, Terreno*, ResumoInstante&) {
    if (item == nullptr || agiuNesteInstante) {
        return;
    }
    if (destino != nullptr && destino->recebe(item)) {
        item = nullptr;
    }
}

std::string Transportador::getDescricao() const {
    std::ostringstream texto;
    texto << "transportador, item: ";
    if (item == nullptr) {
        texto << "nenhum";
    } else {
        texto << item->getNome();
    }
    return texto.str();
}
