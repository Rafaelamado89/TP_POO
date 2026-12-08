//
// Created by Luis Vieira on 07/11/2026.
//

#ifndef FABRICA_H
#define FABRICA_H

#include <iosfwd>
#include <string>
#include <vector>

class Engenheiro;
class Maquina;
class Posicao;
class ResumoInstante;
class Terreno;

// A area da fabrica e o estado da simulacao: o terreno e a maquina de cada posicao, os creditos, o instante,
// o total enviado para a Terra e o resumo do ultimo instante. E a dona dos terrenos, das maquinas e dos
// engenheiros.
// Nao faz I/O com o utilizador: o que ha para mostrar devolve-o em texto.
class Fabrica {
public:
    explicit Fabrica(int nl, int nc);
    ~Fabrica();

    // E dona de memoria dinamica: a copia gerada so copiaria os ponteiros. A copia e profunda (para o grava e o
    // recupera): terrenos e maquinas clonados, engenheiros novos com o mesmo numero e nome, mas livres (p. 7).
    // A atribuicao usa o idioma swap: recebe por valor (a copia faz-se na chamada) e troca com o this.
    Fabrica(const Fabrica& outra);
    Fabrica& operator=(Fabrica outra);

    static int maxLinhas();
    static int maxColunas();
    static bool dimensoesValidas(int nl, int nc);
    static Fabrica* carrega(const std::string& nomeFicheiro, std::string& erro);   // nullptr se falhar
    void distribuiAleatorio();

    int getLinhas() const;
    int getColunas() const;
    char getCaracter(int l, int c) const;
    bool contem(const Posicao& p) const;

    std::string descricaoPosicao(const Posicao& p) const;
    std::string descricaoArea(const Posicao& centro, int raio) const;
    std::string descricaoEstado() const;

    int getInstante() const;
    int getCreditos() const;
    int getNumMaquinas() const;
    int getNumEngenheiros() const;
    const std::string& getResumoUltimoInstante() const;

    // Fica sempre com a maquina: se a compra falhar, apaga-a (e diz porque em "erro")
    bool compra(Maquina* nova, const Posicao& p, std::string& erro);
    Maquina* getMaquina(const Posicao& p);               // nullptr se nao houver maquina
    const Maquina* getMaquina(const Posicao& p) const;
    bool vende(const Posicao& p, int& ganho, std::string& erro);   // os engenheiros da maquina ficam livres
    // false se nao for possivel (erro diz porque). Se a maquina nao for melhoravel ou ja estiver no maximo, nada
    // acontece: devolve true com custo a 0 (e erro diz porque)
    bool melhora(const Posicao& p, int& custo, std::string& erro);
    void recebeCreditos(int quantia);

    // Engenheiros: a Fabrica cria-os e apaga-os; a maquina e o engenheiro so se conhecem um ao outro, e so a
    // Fabrica mexe nas duas pontas (assim nunca fica um ponteiro para um engenheiro ou uma maquina apagados)
    bool contrata(const std::string& nome, int& id, std::string& erro);
    bool atribui(int id, const Posicao& p, std::string& erro);
    bool despede(int id, std::string& erro);

    void avancaInstante();

private:
    int indice(int l, int c) const;
    int indice(const Posicao& p) const;
    Maquina* destinoDe(int l, int c) const;
    std::string descricaoMaquina(int i) const;
    void contaEnvios(const ResumoInstante& resumo);
    void pagaSalarios(ResumoInstante& resumo);
    int debita(int quantia);
    bool removeMaquina(const Posicao& p);
    void libertaEngenheiros(const Maquina* m);
    int procuraEngenheiro(int id) const;
    void removeEngenheiro(int i);
    std::string posicaoDe(const Maquina* m) const;
    void trocaEsgotados(ResumoInstante& resumo);
    void liberta();

    bool leMapa(std::istream& ficheiro, std::string& erro);
    static Terreno* criaTerreno(char caracter);
    void coloca(char caracter, int quantos, int& livres);

    inline static const int numTiposItem = 7;

    int nLinhas;
    int nColunas;
    std::vector<Terreno*> grelha;      // um terreno por posicao, indice l * nColunas + c (a fabrica e a dona)
    std::vector<Maquina*> maquinas;
    std::vector<Engenheiro*> engenheiros;
    int creditos;
    int instante;
    int enviados[numTiposItem];
    std::string resumoUltimoInstante;
};

#endif //FABRICA_H
