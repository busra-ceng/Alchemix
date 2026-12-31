#include "InsufficientGoldException.h"

InsufficientGoldException::InsufficientGoldException(int requiredGold, int availableGold)
    : GameException("Not enough gold! Required: " + QString::number(requiredGold) +
                    ", Available: " + QString::number(availableGold)) {
}
