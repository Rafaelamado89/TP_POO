//
// Created by Rafael on 07/11/2026.
//

#ifndef ITEM_H
#define ITEM_H
#include <string>

class Item {
  public:
    Item(const std::string& nome, char simbolo, int valor);
    virtual ~Item();

    char getSimbolo() const;
    int getValor() const;
    const std::string& getNome() const;

  virtual Item* clona() const = 0;

  // So a materia-prima se refina
  virtual bool isMateriaPrima() const;
  virtual Item* refina() const;

  private:
    char simbolo;
    int valor;
    std::string nome;

};

#endif //ITEM_H
