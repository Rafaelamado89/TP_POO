#include "Lancador.h"
#include "Aleatorio.h"
#include "Item.h"
#include "ResumoInstante.h"
#include "Settings.h"

Lancador::Lancador(Direcao saida)
    : Maquina('L', Settings::lancador_custo, saida), item(nullptr), instantesRestantes(0), probPerda(Settings::lancador_prob_perda) {}

Lancador::Lancador(const Lancador& outra)
    : Maquina(outra), item(outra.item == nullptr ? nullptr : outra.item->clona()),
      instantesRestantes(outra.instantesRestantes), probPerda(outra.probPerda) {}

Lancador::~Lancador() {
    delete item;
}

Maquina* Lancador::clona() const { return new Lancador(*this); }

bool Lancador::recebe(Item* novo) {
    if (novo == nullptr || item != nullptr) {
        return false;
    }
    item = novo;
    marcaAtividade();
    return true;
}

// A recarga conta mesmo sem item: so lanca de lancador_recarga em lancador_recarga instantes
void Lancador::atua(Maquina*, Terreno*, ResumoInstante& resumo) {
    if (instantesRestantes > 0) {
        --instantesRestantes;
    }
    if (instantesRestantes > 0 || item == nullptr || agiuNesteInstante) {
        return;
    }
    if (Aleatorio::entre(1, 100) <= probPerda) {
        resumo.aconteceu("perdeu " + std::string(1, item->getSimbolo()) + " no lancamento");
    } else {
        resumo.enviou(*item);
    }
    delete item;
    item = nullptr;
    instantesRestantes = duracaoEfetiva(Settings::lancador_recarga);
}

int Lancador::custoMelhoria() const { return Settings::lancador_melhoria_custo; }

bool Lancador::melhora() {
    if (probPerda == 0) {
        return false;
    }
    probPerda -= Settings::lancador_melhoria_reducao_prob;
    if (probPerda < 0) {
        probPerda = 0;
    }
    return true;
}

std::string Lancador::getDescricao() const {
    std::string texto = "lancador, item: ";
    texto += (item == nullptr ? "nenhum" : item->getNome());
    if (instantesRestantes > 0) {
        texto += ", recarga: faltam " + std::to_string(instantesRestantes) + " instantes";
    } else {
        texto += ", carregado";
    }
    return texto + ", perda: " + std::to_string(probPerda) + "%";
}
