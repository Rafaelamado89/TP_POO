//
// Created by Luis Vieira on 08/12/2026.
//

#ifndef RESUMOINSTANTE_H
#define RESUMOINSTANTE_H

#include <string>
#include <vector>

class Item;

// O que aconteceu num instante. A Fabrica cria um em cada instante e passa-o, por referencia, a todas as
// maquinas: cada maquina escreve o que fez (ou porque parou) e o lancador regista os envios. No fim do instante
// a Fabrica le-o para somar os creditos e os totais e para o mostrar no painel.
// Assim a maquina nao precisa de conhecer a Fabrica nem de mexer nos creditos, e nao faz I/O.
class ResumoInstante {
public:
    ResumoInstante();

    // A Fabrica diz em que posicao esta a maquina que vai atuar: as linhas seguintes comecam por ela
    // ("ae: refinou p"). A maquina nunca precisa de saber onde esta. "" = sem posicao.
    void setPosicao(const std::string& lc);

    // Uma linha do resumo (ex.: "refinou p", "parada: a saida nao aceita")
    void aconteceu(const std::string& texto);

    // Um item enviado com sucesso para a Terra: guarda o simbolo e soma o valor (nao guarda o item, que o
    // lancador apaga logo a seguir) e escreve a linha do envio no resumo
    void enviou(const Item& item);

    std::string getTexto() const;                // as linhas, separadas por '\n' ("" se nada aconteceu)
    int getCreditosGanhos() const;
    int getNumEnvios() const;
    char getSimboloEnvio(int i) const;

private:
    std::string posicao;
    std::vector<std::string> linhas;
    std::vector<char> simbolosEnviados;
    int creditosGanhos;
};

#endif //RESUMOINSTANTE_H
