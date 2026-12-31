#include "PotionBook.h"
#include "CustomerFactory.h"
#include "Shop.h"

PotionBook::PotionBook() {
    // Read from the existing sources so the data is defined in one place only.
    ingredientsInfo = Shop().getCatalog();

    requests = CustomerFactory::getRequestCatalog();
}

QVector<PotionRequest> PotionBook::getAllRequests() const {
    return requests;
}

QVector<Ingredient> PotionBook::getAllIngredients() const {
    return ingredientsInfo;
}

QMap<int, int> PotionBook::getRemediesForRequest(int reqId) const {
    for (const PotionRequest& request : requests) {
        if (request.getId() == reqId) {
            return request.getEffectiveIngredients();
        }
    }
    return QMap<int, int>();
}

QString PotionBook::getIngredientTraits(int ingId) const {
    for (const Ingredient& ingredient : ingredientsInfo) {
        if (ingredient.getId() == ingId) {
            return ingredient.getTraitDescription();
        }
    }
    return QString();
}
