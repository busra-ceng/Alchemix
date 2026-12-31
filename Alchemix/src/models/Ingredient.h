#ifndef INGREDIENT_H
#define INGREDIENT_H

#include <QString>

class Ingredient {
private:
    int id;
    QString name;
    int cost;
    QString traitDescription;

public:
    Ingredient();
    Ingredient(int id, const QString& name, int cost, const QString& description);

    int getId() const;
    QString getName() const;
    int getCost() const;
    QString getTraitDescription() const;
};

#endif
