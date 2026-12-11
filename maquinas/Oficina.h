#ifndef OFICINA_H
#define OFICINA_H

#include "Maquina.h"

class Oficina : public Maquina {
public:
    explicit Oficina(Direcao saida);
    ~Oficina();

    bool recebe(Item* item) override;
    void atua(Maquina* destino, Terreno* terreno, ResumoInstante& resumo) override;
    int custoMelhoria() const override;
    bool melhora() override;
    std::string getDescricao() const override;
    Maquina* clona() const override;

protected:
    Oficina(const Oficina& outra);

private:
    bool receitaCompleta() const;

    int placasFerro;
    int silicioPuro;
    int agua;
    bool aProduzir;
    int instantesRestantes;
    int kitsPorEntregar;
    int melhorias;
};

#endif //OFICINA_H
