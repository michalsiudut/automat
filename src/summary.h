#ifndef AUTOMAT_SUMMARY_H
#define AUTOMAT_SUMMARY_H

#include <QWidget>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
    class Summary;
}
QT_END_NAMESPACE

class Summary : public QWidget {
    Q_OBJECT

public:
    explicit Summary(QWidget *parent = nullptr);
    ~Summary();


    void setData(int normalAmount, int reducedAmount, double paidValue);

    signals:
        void finished();

private:
    Ui::Summary *ui;
    QTimer timer;
    double tmp = 0;
    double tmp2 = 0;
};

#endif // AUTOMAT_SUMMARY_H
