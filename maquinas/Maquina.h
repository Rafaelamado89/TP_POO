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

    // As maquinas sao donas dos seus itens: a copia gerada so copiaria os ponteiros
    Maquina(const Maquina&) = delete;
    Maquina& operator=(const Maquina&) = delete;

    virtual char getSimbolo() const;   // o transportador muda de simbolo consoante leva ou nao um item
    int getCusto() const;
    Direcao getSaida() const;
    void setSaida(Direcao saida);

    virtual bool recebe(Item* item) = 0;
    virtual void atua(Maquina* destino, Terreno* terreno, ResumoInstante& resumo) = 0;
    virtual int custoMelhoria() const;   // 0 = nao melhoravel (por omissao)
    virtual bool melhora();              // aplica a melhoria; false se ja esta no maximo (quem cobra e a Fabrica)
    virtual std::string getDescricao() const = 0;

    // Os engenheiros so sao conhecidos (a dona e a Fabrica, que e quem chama estas funcoes)
    void associa(Engenheiro* e);
    void desassocia(Engenheiro* e);
    int getNumEngenheiros() const;
    const Engenheiro* getEngenheiro(int i) const;

    // A duracao de uma operacao com os engenheiros associados: base - engenheiros x engenheiro_reducao_duracao,
    // nunca abaixo de maquina_duracao_minima (p. 5). Sem engenheiros, a base.
    int duracaoEfetiva(int base) const;

    virtual void fimInstante();

protected:
    // "Acabei de receber (ou produzir) um item neste instante": o item so avanca no instante seguinte.
    // E isto que garante que um item anda no maximo uma posicao por instante, seja qual for a ordem
    // pela qual a fabrica chama as maquinas.
    bool agiuNesteInstante;
    void marcaAtividade();

private:
    char simbolo;
    int custo;
    Direcao saida;
    std::vector<Engenheiro*> engenheiros;
};

#endif //MAQUINA_H
