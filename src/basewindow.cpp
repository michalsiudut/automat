#include "basewindow.h"
#include "ui_baseWindow.h"
#include "QDateTime"

BaseWindow::BaseWindow(QWidget *parent)
    : QWidget(parent), ui(new Ui::baseWindow) {
    ui->setupUi(this);
    timer.setInterval(1000);
    connect(&timer, &QTimer::timeout, this, &BaseWindow::updateDateTime);
    timer.start();
    updateDateTime();
    connect(this, &BaseWindow::sig_sendSum, paymentWindow, &PaymentWindows::setSum);


    connect(ui->buyButton, &QPushButton::clicked, this, &BaseWindow::openPaymentWindows);


    connect(ui->normalTickedAdd, &QPushButton::clicked, this, [this]() {
    changeNormalAmount(true);
    });

    connect(ui->normalTicketMinus, &QPushButton::clicked, this, [this]() {
    changeNormalAmount(false);
    });

    connect(ui->reducedTicketMinus, &QPushButton::clicked, this, [this]() {
    changeReducedAmount(true);
    });

    connect(ui->reducedTickedMinus, &QPushButton::clicked, this, [this]() {
    changeReducedAmount(false);
    });

    updateButtonState();

}

BaseWindow::~BaseWindow() {
    delete ui;
}

void BaseWindow::updateDateTime() {
    const auto now = QDateTime::currentDateTime();
    ui->dateTime->setText(now.toString("dd.MM.yyyy hh:mm:ss"));
}

void BaseWindow::openPaymentWindows() {

    paymentView = new PaymentView();
    paymentWindow = new PaymentWindows();

    paymentView->move(100, 100);
    paymentView->show();

    paymentWindow->move(100 + paymentView->width() + 10, 100);
    paymentWindow->show();

    connect(this, &BaseWindow::sig_sendPaymentData,
            paymentWindow, &PaymentWindows::setPaymentData);

    emit sig_sendPaymentData(sum, normalAmount, reducedAmount);

    connect(this, &BaseWindow::sig_sendSum, paymentWindow, &PaymentWindows::setSum);

    connect(paymentWindow, &PaymentWindows::sig_paymentCompleted, this, [this]() {
    if (paymentView) {
        paymentView->close();
        paymentView->deleteLater();
        paymentView = nullptr;
    }
});

    connect(paymentWindow, &PaymentWindows::sig_backToMain, this, [this]() {
        if (paymentView) {
            paymentView->close();
            paymentView->deleteLater();
            paymentView = nullptr;
        }
        if (paymentWindow) {
            paymentWindow->close();
            paymentWindow->deleteLater();
            paymentWindow = nullptr;
        }

        resetAmounts();
        this->show();
    });
    emit sig_sendSum(sum);

    paymentView->show();
    paymentWindow->show();

    this->hide();
}

void BaseWindow::changeNormalAmount(bool a) {

    if (a){
        normalAmount += 1;
    }else {
        normalAmount -= 1;
    }
    ui->normalTicketAmount->setValue(normalAmount);
    updateButtonState();
}

void BaseWindow::changeReducedAmount(bool a) {
    if (a){
        reducedAmount += 1;
    }else {
        reducedAmount -= 1;
    }
    ui->reducedTicketAmount->setValue(reducedAmount);
    updateButtonState();
}

void BaseWindow::updateButtonState() {
    if (normalAmount + reducedAmount > 0) {
        ui->buyButton->setEnabled(true);
    }else {
        ui->buyButton->setEnabled(false);
    }
    if (normalAmount > 0) {
        ui->normalTicketMinus->setEnabled(true);
    }else {
        ui->normalTicketMinus->setEnabled(false);
    }
    if (reducedAmount > 0) {
        ui->reducedTickedMinus->setEnabled(true);
    }else {
        ui->reducedTickedMinus->setEnabled(false);
    }
    updateSum();
}
void BaseWindow::updateSum() {
    sum = reducedAmount*2.5 + normalAmount*5;
    ui->sumValue->setText(QString::number(sum, 'f', 2));
}

void BaseWindow::resetAmounts() {
    normalAmount = 0;
    reducedAmount = 0;
    sum = 0;

    ui->normalTicketAmount->setValue(normalAmount);
    ui->reducedTicketAmount->setValue(reducedAmount);
    ui->sumValue->setText(QString::number(sum, 'f', 2));

    updateButtonState();
}
