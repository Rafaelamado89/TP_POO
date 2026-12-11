#ifndef PERFURADORA_H
#define PERFURADORA_H

#include "Maquina.h"

class Perfuradora : public Maquina {
public:
    explicit Perfuradora(Direcao saida);
    ~Perfuradora();

    bool recebe(Item* item) override;
    void atua(Maquina* destino, Terreno* terreno, ResumoInstante& resumo) override;
    int custoMelhoria() const override;
    bool melhora() override;
    std::string getDescricao() const override;
    Maquina* clona() const override;

protected:
    Perfuradora(const Perfuradora& outra);

private:
    Item* item;
    int instantes;
    int probPerda;
};

#endif //PERFURADORA_H
