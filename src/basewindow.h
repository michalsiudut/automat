#ifndef AUTOMAT_BASEWINDOW_H
#define AUTOMAT_BASEWINDOW_H

#include <QWidget>
#include <QTimer>
#include "paymentview.h"
#include "paymentwindows.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class baseWindow;
}
QT_END_NAMESPACE

class BaseWindow : public QWidget {
    Q_OBJECT

public:
    explicit BaseWindow(QWidget *parent = nullptr);
    ~BaseWindow() override;

private slots:
    void updateDateTime();
    void openPaymentWindows();  // nowy slot
    void changeNormalAmount(bool a);
    void updateButtonState();
    void changeReducedAmount(bool a);
    void resetAmounts();
    void updateSum();
    signals:
    void sig_sendSum(double sum);
    void sig_sendPaymentData(double sum, int normalAmount, int reducedAmount);


private:
    Ui::baseWindow *ui;
    QTimer timer;
    double sum = 0;
    int normalAmount = 0;
    int reducedAmount = 0;
    PaymentView *paymentView = nullptr;
    PaymentWindows *paymentWindow = nullptr;
};

#endif // AUTOMAT_BASEWINDOW_H
