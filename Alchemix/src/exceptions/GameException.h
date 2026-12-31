#ifndef GAMEEXCEPTION_H
#define GAMEEXCEPTION_H

#include <QString>

class GameException {
protected:
    QString errorMessage;

public:
    GameException(const QString& message);
    virtual ~GameException();

    QString getMessage() const;
};

#endif
