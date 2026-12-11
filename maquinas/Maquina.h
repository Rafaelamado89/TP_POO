#ifndef MAQUINA_H
#define MAQUINA_H

#include <string>
#include <vector>
#include "Direcao.h"

class Engenheiro;
class Item;
class ResumoInstante;
class Terreno;

class Maquina {
public:
    Maquina(char simbolo, int custo, Direcao saida);
    virtual ~Maquina();

    Maquina& operator=(const Maquina&) = delete;

    virtual char getSimbolo() const;
    int getCusto() const;
    Direcao getSaida() const;
    void setSaida(Direcao saida);

    virtual bool recebe(Item* item) = 0;
    virtual void atua(Maquina* destino, Terreno* terreno, ResumoInstante& resumo) = 0;
    virtual int custoMelhoria() const;   // 0 = nao melhoravel
    virtual bool melhora();              // false se ja esta no maximo
    virtual std::string getDescricao() const = 0;

    virtual Maquina* clona() const = 0;

    void associa(Engenheiro* e);
    void desassocia(Engenheiro* e);
    int getNumEngenheiros() const;
    const Engenheiro* getEngenheiro(int i) const;

    // Cada engenheiro reduz a duracao, mas nunca abaixo de maquina_duracao_minima
    int duracaoEfetiva(int base) const;

    virtual void fimInstante();

protected:
    // Os engenheiros nao passam para a copia
    Maquina(const Maquina& outra);

    // Recebeu ou produziu um item neste instante: so o entrega no seguinte (avanca 1 posicao por instante)
    bool agiuNesteInstante;
    void marcaAtividade();

private:
    char simbolo;
    int custo;
    Direcao saida;
    std::vector<Engenheiro*> engenheiros;
};

#endif //MAQUINA_H
