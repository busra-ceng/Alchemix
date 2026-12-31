#include "OutOfStockException.h"

OutOfStockException::OutOfStockException(const QString& itemName)
    : GameException("Out of stock: " + itemName) {
}
