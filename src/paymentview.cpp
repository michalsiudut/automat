#include "paymentview.h"

#include <ui_PaymentWindows.h>
#include "SignalBus.h"

#include "ui_paymentview.h"

PaymentView::PaymentView(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::PaymentView)
{
    ui->setupUi(this);
    connect(ui->ten, &QPushButton::clicked, this, [this]() {
   restSumAdd(0.1);
   });
    connect(ui->twenty, &QPushButton::clicked, this, [this]() {
   restSumAdd(0.2);
   });
    connect(ui->fifty, &QPushButton::clicked, this, [this]() {
   restSumAdd(0.5);
   });
    connect(ui->one, &QPushButton::clicked, this, [this]() {
   restSumAdd(1);
   });
    connect(ui->two, &QPushButton::clicked, this, [this]() {
   restSumAdd(2);
   });
 connect(ui->five, &QPushButton::clicked, this, [this]() {
   restSumAdd(5);
   });

}

PaymentView::~PaymentView() {
    delete ui;
}


void PaymentView::restSumAdd(double v) {
 restSum += v;

 emit SignalBus::instance().sumChanged(restSum);
}