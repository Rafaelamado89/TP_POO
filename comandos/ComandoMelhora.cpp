#include "ComandoMelhora.h"

#include <sstream>
#include <string>
#include "Fabrica.h"
#include "Posicao.h"
#include "Settings.h"
#include "Simulador.h"

ComandoMelhora::ComandoMelhora() : Comando("melhora", "melhora <lc>") {
}

bool ComandoMelhora::executa(Simulador& sim, std::istringstream& args) {
    std::string txtPosicao;
    if (!(args >> txtPosicao) || !semMaisParametros(args)) {
        return erroSintaxe(sim);
    }
    Posicao p;
    if (!posicaoNaFabrica(sim, txtPosicao, p)) {
        return false;
    }
    int custo = 0;
    std::string erro;
    const int antes = sim.getFabrica().getNumEngenheiros();
    if (!sim.getFabrica().melhora(p, custo, erro)) {
        sim.informa("Nao foi possivel melhorar: " + erro);
        return false;
    }
    if (custo == 0) {
        sim.informa("Nada acontece: " + erro);   // nao e melhoravel ou ja esta no maximo (p. 6)
        return true;
    }
    sim.informa("Maquina de " + p.getTexto() + " melhorada por " + std::to_string(custo) + " creditos");
    avisaSaidaEngenheiros(sim, antes);
    sim.mostraEcra();
    return true;
}

std::string ComandoMelhora::getAjuda() const {
    return formataAjuda(
        "<lc> a posicao da maquina, linha e coluna (ex.: hi)",
        "melhora a maquina dessa posicao, pagando o custo da melhoria: perfuradora (-" +
        std::to_string(Settings::perfuradora_melhoria_reducao_prob) + "% de perda, " +
        std::to_string(Settings::perfuradora_melhoria_custo) + " creditos), oficina (-" +
        std::to_string(Settings::oficina_melhoria_reducao_duracao) + " instante de producao, " +
        std::to_string(Settings::oficina_melhoria_custo) + " creditos), silo (-" +
        std::to_string(Settings::silo_melhoria_reducao_prob) + "% de perda, " +
        std::to_string(Settings::silo_melhoria_custo) + " creditos) ou lancador (-" +
        std::to_string(Settings::lancador_melhoria_reducao_prob) + "% de perda, " +
        std::to_string(Settings::lancador_melhoria_custo) + " creditos); se a maquina nao for melhoravel, nada "
        "acontece (tal como se ja tiver todas as melhorias)",
        "ainda nao ha fabrica; falta a posicao ou ha parametros a mais; posicao invalida ou fora da fabrica; "
        "nao ha maquina nessa posicao; os creditos nao chegam",
        "melhora hi");
}
