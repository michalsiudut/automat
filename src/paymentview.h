#ifndef AUTOMAT_PAYMENTVIEW_H
#define AUTOMAT_PAYMENTVIEW_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
    class PaymentView;
}
QT_END_NAMESPACE

class PaymentView : public QWidget {
    Q_OBJECT

public:
    explicit PaymentView(QWidget *parent = nullptr);
    ~PaymentView() override;
signals:
    void sig_sumChanged(double sum);

private:
    Ui::PaymentView *ui;
    double restSum = 0.0;
    void restSumAdd(double value);

};

#endif // AUTOMAT_PAYMENTVIEW_H
