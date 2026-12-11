#ifndef REFINARIA_H
#define REFINARIA_H

#include "Maquina.h"

class Refinaria : public Maquina {
public:
    explicit Refinaria(Direcao saida);
    ~Refinaria();

    bool recebe(Item* item) override;
    void atua(Maquina* destino, Terreno* terreno, ResumoInstante& resumo) override;
    std::string getDescricao() const override;
    Maquina* clona() const override;

protected:
    Refinaria(const Refinaria& outra);

private:
    Item* item;
    int instantesRestantes;
};

#endif //REFINARIA_H
