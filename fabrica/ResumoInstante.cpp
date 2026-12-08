//
// Created by Luis Vieira on 08/12/2026.
//

#include "ResumoInstante.h"

#include <stdexcept>
#include "Item.h"

ResumoInstante::ResumoInstante() : creditosGanhos(0) {}

void ResumoInstante::aconteceu(const std::string& texto) {
    linhas.push_back(texto);
}

void ResumoInstante::enviou(const Item& item) {
    simbolosEnviados.push_back(item.getSimbolo());
    creditosGanhos += item.getValor();
    aconteceu("enviou " + item.getNome() + " para a Terra (+" + std::to_string(item.getValor()) + ")");
}

std::string ResumoInstante::getTexto() const {
    std::string texto;
    for (const std::string& linha : linhas) {
        if (!texto.empty()) {
            texto += '\n';
        }
        texto += linha;
    }
    return texto;
}

int ResumoInstante::getCreditosGanhos() const {
    return creditosGanhos;
}

int ResumoInstante::getNumEnvios() const {
    return static_cast<int>(simbolosEnviados.size());
}

char ResumoInstante::getSimboloEnvio(int i) const {
    if (i < 0 || i >= getNumEnvios()) {
        throw std::out_of_range("ResumoInstante: envio fora da lista");
    }
    return simbolosEnviados[i];
}
