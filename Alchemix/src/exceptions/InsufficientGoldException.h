#ifndef INSUFFICIENTGOLDEXCEPTION_H
#define INSUFFICIENTGOLDEXCEPTION_H

#include "GameException.h"

class InsufficientGoldException : public GameException {
public:
    InsufficientGoldException(int requiredGold, int availableGold);
};

#endif
