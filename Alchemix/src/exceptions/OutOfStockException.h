#ifndef OUTOFSTOCKEXCEPTION_H
#define OUTOFSTOCKEXCEPTION_H

#include "GameException.h"

class OutOfStockException : public GameException {
public:
    OutOfStockException(const QString& itemName);
};

#endif
