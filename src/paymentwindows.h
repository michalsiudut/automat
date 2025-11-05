#ifndef AUTOMAT_PAYMENTWINDOWS_H
#define AUTOMAT_PAYMENTWINDOWS_H

#include <QWidget>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
    class PaymentWindows;
}
QT_END_NAMESPACE

class PaymentWindows : public QWidget {
    Q_OBJECT

public:
    explicit PaymentWindows(QWidget *parent = nullptr);
    ~PaymentWindows() override;


    signals:
        void sig_backToMain();
        void sig_setSum(double sum);
        void sig_getSum();
        void sig_paymentCompleted();


public slots:
    void updateDateTime();
    void setSum(double sum);
    void receiveSum(double sum);
    void setPaymentData(double sum, int normalAmount, int reducedAmount);

private:
    Ui::PaymentWindows *ui;
    QTimer timer;
    double sum = 0;
    double global = 0;
    bool globalSet = false;
    int normalAmount = 0;
    int reducedAmount = 0;
    int allSum = 0;
    PaymentWindows *paymentWindow = nullptr;

};

#endif // AUTOMAT_PAYMENTWINDOWS_H
