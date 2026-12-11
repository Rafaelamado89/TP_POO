//
// Created by Rafael on 07/11/2026.
//

#include "MateriaPrima.h"

MateriaPrima::MateriaPrima(const std::string& nome, char simbolo, int valor) : Item(nome, simbolo, valor) {}

bool MateriaPrima::isMateriaPrima() const { return true; }
