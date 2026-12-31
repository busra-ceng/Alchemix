#ifndef POTIONREQUEST_H
#define POTIONREQUEST_H

#include <QString>
#include <QMap>

class Potion;

class PotionRequest {
private:
    int id;
    QString title;
    QString description;
    bool isMalicious;
    int minRequiredPotency;
    QMap<int, int> ingredientWeights;

public:
    PotionRequest();
    PotionRequest(int id, const QString& title, const QString& desc, bool malicious, int minPot);

    int getId() const;
    QString getTitle() const;
    QString getDescription() const;
    bool getIsMalicious() const;
    int getMinRequiredPotency() const;

    void addIngredientWeight(int ingId, int weight);
    int getWeightFor(int ingId) const;
    bool isBeneficial(int ingId) const;
    QMap<int, int> getEffectiveIngredients() const;

    int calculatePotency(const Potion& potion) const;
    double calculateAccuracy(const Potion& potion) const;
};

#endif // POTIONREQUEST_H
