#pragma once
#include <QObject>

class SignalBus : public QObject {
    Q_OBJECT
public:
    static SignalBus& instance() {
        static SignalBus instance;
        return instance;
    }

    signals:
     void sumChanged(double sum);


private:
    SignalBus() {}  // prywatny konstruktor singletona
    ~SignalBus() {}
    Q_DISABLE_COPY(SignalBus)
};
