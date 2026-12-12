#include "Oficina.h"
#include <sstream>
#include "Item.h"
#include "KitHabitat.h"
#include "ResumoInstante.h"
#include "Settings.h"

Oficina::Oficina(Direcao saida)
    : Maquina('O', Settings::oficina_custo, saida), placasFerro(0), silicioPuro(0), agua(0), aProduzir(false),
      instantesRestantes(0), kitsPorEntregar(0), melhorias(0) {}

Oficina::Oficina(const Oficina& outra)
    : Maquina(outra), placasFerro(outra.placasFerro), silicioPuro(outra.silicioPuro), agua(outra.agua),
      aProduzir(outra.aProduzir), instantesRestantes(outra.instantesRestantes),
      kitsPorEntregar(outra.kitsPorEntregar), melhorias(outra.melhorias) {}

Oficina::~Oficina() {}

Maquina* Oficina::clona() const { return new Oficina(*this); }

bool Oficina::receitaCompleta() const {
    return placasFerro == Settings::oficina_receita_placas_ferro &&
           silicioPuro == Settings::oficina_receita_silicio_puro &&
           agua == Settings::oficina_receita_agua;
}

// O ingrediente fica contado e o item e apagado
bool Oficina::recebe(Item* novo) {
    if (novo == nullptr || aProduzir || kitsPorEntregar > 0) {
        return false;
    }
    char c = novo->getSimbolo();
    if (c == 'p' && placasFerro < Settings::oficina_receita_placas_ferro) {
        placasFerro++;
    } else if (c == 'i' && silicioPuro < Settings::oficina_receita_silicio_puro) {
        silicioPuro++;
    } else if (c == 'a' && agua < Settings::oficina_receita_agua) {
        agua++;
    } else {
        return false;
    }
    delete novo;
    return true;
}

void Oficina::atua(Maquina* destino, Terreno*, ResumoInstante& resumo) {
    if (agiuNesteInstante) {
        return;
    }
    if (kitsPorEntregar > 0) {
        Item* kit = new KitHabitat();
        if (destino != nullptr && destino->recebe(kit)) {
            --kitsPorEntregar;
        } else {
            delete kit;
            resumo.aconteceu("parada: a saida nao aceita");
        }
        return;
    }
    if (aProduzir) {
        if (--instantesRestantes > 0) {
            return;
        }
        aProduzir = false;
        kitsPorEntregar = Settings::oficina_receita_kits_produzidos;
        resumo.aconteceu("produziu " + std::to_string(kitsPorEntregar) + " k");
        marcaAtividade();
        return;
    }
    if (receitaCompleta()) {
        placasFerro = 0;
        silicioPuro = 0;
        agua = 0;
        aProduzir = true;
        instantesRestantes = duracaoEfetiva(Settings::oficina_duracao -
                                            melhorias * Settings::oficina_melhoria_reducao_duracao);
    }
}

int Oficina::custoMelhoria() const { return Settings::oficina_melhoria_custo; }

bool Oficina::melhora() {
    if (melhorias >= Settings::oficina_melhoria_max) {
        return false;
    }
    ++melhorias;
    return true;
}

std::string Oficina::getDescricao() const {
    std::ostringstream texto;
    texto << "oficina, placas: " << placasFerro << ", silicio puro: " << silicioPuro << ", agua: " << agua;
    if (aProduzir) {
        texto << ", a produzir (faltam " << instantesRestantes << " instantes)";
    }
    if (kitsPorEntregar > 0) {
        texto << ", kits por entregar: " << kitsPorEntregar;
    }
    texto << ", melhorias: " << melhorias << "/" << Settings::oficina_melhoria_max;
    return texto.str();
}
