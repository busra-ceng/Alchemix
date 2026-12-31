#ifndef POTIONBOOK_H
#define POTIONBOOK_H

#include <QMap>
#include <QString>
#include <QVector>
#include "Ingredient.h"
#include "PotionRequest.h"

class PotionBook {
private:
    QVector<PotionRequest> requests;
    QVector<Ingredient> ingredientsInfo;

public:
    PotionBook();

    QVector<PotionRequest> getAllRequests() const;
    QVector<Ingredient> getAllIngredients() const;
    QMap<int, int> getRemediesForRequest(int reqId) const;
    QString getIngredientTraits(int ingId) const;
};

#endif // POTIONBOOK_H
