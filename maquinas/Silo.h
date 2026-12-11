#ifndef SILO_H
#define SILO_H

#include "Maquina.h"

class Silo : public Maquina {
public:
    explicit Silo(Direcao saida);
    ~Silo();

    bool recebe(Item* item) override;
    void atua(Maquina* destino, Terreno* terreno, ResumoInstante& resumo) override;
    void fimInstante() override;
    int custoMelhoria() const override;
    bool melhora() override;
    std::string getDescricao() const override;
    Maquina* clona() const override;

protected:
    Silo(const Silo& outra);

private:
    Item* retiraMaisAntigo();

    Item** itens;   // itens[0] e o mais antigo
    int numItens;
    int novos;      // quantos chegaram neste instante: so saem a partir do seguinte
    int probPerda;
};

#endif //SILO_H
