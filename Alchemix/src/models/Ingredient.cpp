#include "Ingredient.h"

Ingredient::Ingredient()
    : id(0), name(""), cost(0), traitDescription("") {
}

Ingredient::Ingredient(int id, const QString& name, int cost, const QString& description)
    : id(id), name(name), cost(cost), traitDescription(description) {
}

int Ingredient::getId() const {
    return id;
}

QString Ingredient::getName() const {
    return name;
}

int Ingredient::getCost() const {
    return cost;
}

QString Ingredient::getTraitDescription() const {
    return traitDescription;
}
