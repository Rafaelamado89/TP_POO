#include "ComandoGrava.h"

#include <sstream>
#include <string>
#include "Fabrica.h"
#include "Simulador.h"

ComandoGrava::ComandoGrava() : Comando("grava", "grava <nome>") {
}

bool ComandoGrava::executa(Simulador& sim, std::istringstream& args) {
    std::string nome;
    if (!(args >> nome) || !semMaisParametros(args)) {
        return erroSintaxe(sim);
    }
    sim.grava(nome);
    sim.informa("Copia '" + nome + "' guardada (instante " + std::to_string(sim.getFabrica().getInstante()) + ")");
    return true;
}

std::string ComandoGrava::getAjuda() const {
    return formataAjuda(
        "<nome> o nome da copia (uma palavra)",
        "guarda em memoria uma copia da fabrica e de tudo o que nela esta (terreno, maquinas e itens, creditos, "
        "instante e engenheiros, sem a associacao a maquinas); se ja houver uma copia com esse nome, e "
        "substituida. A fabrica continua a ser usada normalmente.",
        "ainda nao ha fabrica; falta o nome ou ha parametros a mais",
        "grava antes");
}
