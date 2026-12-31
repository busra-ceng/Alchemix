#ifndef INVALIDPOTIONEXCEPTION_H
#define INVALIDPOTIONEXCEPTION_H

#include "GameException.h"

class InvalidPotionException : public GameException {
public:
    InvalidPotionException(const QString& reason);
};

#endif
