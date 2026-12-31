#include "InvalidPotionException.h"

InvalidPotionException::InvalidPotionException(const QString& reason)
    : GameException("Invalid potion: " + reason) {
}
