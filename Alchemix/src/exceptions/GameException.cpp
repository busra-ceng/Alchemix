#include "GameException.h"

GameException::GameException(const QString& message)
    : errorMessage(message) {
}

GameException::~GameException() {
}

QString GameException::getMessage() const {
    return errorMessage;
}
