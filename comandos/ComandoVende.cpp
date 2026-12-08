#include "ComandoVende.h"

#include <sstream>
#include <string>
#include "Fabrica.h"
#include "Posicao.h"
#include "Settings.h"
#include "Simulador.h"

ComandoVende::ComandoVende() : Comando("vende", "vende <lc>") {
}

bool ComandoVende::executa(Simulador& sim, std::istringstream& args) {
    std::string txtPosicao;
    if (!(args >> txtPosicao) || !semMaisParametros(args)) {
        return erroSintaxe(sim);
    }
    Posicao p;
    if (!posicaoNaFabrica(sim, txtPosicao, p)) {
        return false;
    }

    int ganho = 0;
    std::string erro;
    if (!sim.getFabrica().vende(p, ganho, erro)) {
        sim.informa("Nao foi possivel vender: " + erro);
        return false;
    }
    sim.informa("Maquina vendida por " + std::to_string(ganho) + " creditos");
    sim.mostraEcra();
    return true;
}

std::string ComandoVende::getAjuda() const {
    return formataAjuda(
        "<lc> a posicao da maquina, linha e coluna (ex.: ce)",
        "vende a maquina dessa posicao: a fabrica recebe " + std::to_string(Settings::maquina_percentagem_venda) +
        "% do custo de compra, os itens que a maquina tiver perdem-se e os engenheiros que la estavam ficam "
        "livres",
        "ainda nao ha fabrica; falta a posicao ou ha parametros a mais; posicao invalida ou fora da fabrica; "
        "nao ha maquina nessa posicao",
        "vende ce");
}
