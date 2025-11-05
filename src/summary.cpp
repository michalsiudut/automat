#include "summary.h"
#include "ui_Summary.h"

Summary::Summary(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Summary) {
    ui->setupUi(this);
    QTimer::singleShot(10000, this, [this]() {
        this->close();
    });
}

Summary::~Summary() {
    delete ui;
}

void Summary::setData(int normalAmount, int reducedAmount, double paidValue) {
    ui->Normal->setText(QString::number(normalAmount));
    ui->reduced->setText(QString::number(reducedAmount));
    tmp = normalAmount*5 + reducedAmount*2.5;
    ui->l_2->setText(QString::number(tmp, 'f', 2) + " zł");
    ui->l->setText(QString::number(paidValue, 'f', 2));
    tmp2 = paidValue - tmp;
    ui->rest->setText(QString::number(tmp2, 'f', 2));
}
