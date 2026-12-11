#ifndef LANCADOR_H
#define LANCADOR_H

#include "Maquina.h"

class Lancador : public Maquina {
public:
    explicit Lancador(Direcao saida);
    ~Lancador();

    bool recebe(Item* item) override;
    void atua(Maquina* destino, Terreno* terreno, ResumoInstante& resumo) override;
    int custoMelhoria() const override;
    bool melhora() override;
    std::string getDescricao() const override;
    Maquina* clona() const override;

protected:
    Lancador(const Lancador& outra);

private:
    Item* item;
    int instantesRestantes;   // de recarga; 0 = carregado
    int probPerda;
};

#endif //LANCADOR_H
