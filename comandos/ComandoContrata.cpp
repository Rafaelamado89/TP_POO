#include "ComandoContrata.h"

#include <sstream>
#include <string>
#include "Fabrica.h"
#include "Settings.h"
#include "Simulador.h"

ComandoContrata::ComandoContrata() : Comando("contrata", "contrata <nome>") {
}

bool ComandoContrata::executa(Simulador& sim, std::istringstream& args) {
    std::string nome;
    if (!(args >> nome) || !semMaisParametros(args)) {
        return erroSintaxe(sim);
    }
    int id = 0;
    std::string erro;
    const int antes = sim.getFabrica().getNumEngenheiros();
    if (!sim.getFabrica().contrata(nome, id, erro)) {
        sim.informa("Nao foi possivel contratar: " + erro);
        return false;
    }
    sim.informa("Contratado o engenheiro " + std::to_string(id) + " (" + nome + "), livre");
    avisaSaidaEngenheiros(sim, antes + 1);   // se os creditos ficaram a 0, saem todos, incluindo este (p. 5)
    sim.mostraEcra();
    return true;
}

std::string ComandoContrata::getAjuda() const {
    return formataAjuda(
        "<nome> o nome do engenheiro (uma palavra; pode repetir-se, porque o numero de cada um e unico)",
        "contrata um engenheiro, que fica livre, pagando " + std::to_string(Settings::engenheiro_custo_contratacao) +
        " creditos; depois recebe " + std::to_string(Settings::engenheiro_salario) + " credito(s) de salario por "
        "instante. Mostra o numero que lhe ficou (e o que se usa no atribui e no despede).",
        "ainda nao ha fabrica; falta o nome ou ha parametros a mais; os creditos nao chegam. Se os creditos "
        "ficarem a 0, os engenheiros saem todos (incluindo o contratado)",
        "contrata joaquim");
}
