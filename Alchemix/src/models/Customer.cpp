#include "Customer.h"

Customer::Customer(const QString& name, const QString& dlg, const PotionRequest& req)
    : name(name), dialogue(dlg), request(req) {}

Customer::~Customer() = default;

QString Customer::getName() const {
    return name;
}

QString Customer::getDialogue() const {
    return dialogue;
}

PotionRequest Customer::getRequest() const {
    return request;
}

double Customer::evaluateAccuracy(const Potion& potion) const {
    return request.calculateAccuracy(potion);
}

bool Customer::isSatisfiedBy(const Potion& potion) const {
    // Satisfaction threshold is 70% accuracy.
    return evaluateAccuracy(potion) >= 70.0;
}
