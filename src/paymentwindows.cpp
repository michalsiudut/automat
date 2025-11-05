#include "paymentwindows.h"
#include "ui_PaymentWindows.h"
#include <QDateTime>
#include "SignalBus.h"
#include "summary.h"


PaymentWindows::PaymentWindows(QWidget *parent)
    : QWidget(parent), ui(new Ui::PaymentWindows) {
    ui->setupUi(this);

    this->setAttribute(Qt::WA_DeleteOnClose);

    timer.setInterval(1000);
    connect(&timer, &QTimer::timeout, this, &PaymentWindows::updateDateTime);
    timer.start();
    updateDateTime();
    connect(ui->backButton, &QPushButton::clicked, this, &PaymentWindows::sig_backToMain);

    connect(&SignalBus::instance(), &SignalBus::sumChanged,
        this, &PaymentWindows::receiveSum);

}

PaymentWindows::~PaymentWindows() {
    delete ui;
}

void PaymentWindows::updateDateTime() {
    const auto now = QDateTime::currentDateTime();
    ui->dateTime->setText(now.toString("dd.MM.yyyy hh:mm:ss"));
}

void PaymentWindows::setSum(double sum) {
    global = sum;
    globalSet = true;
    ui->toPayValue->setText(QString::number(sum, 'f', 2) + " zł");
}

void PaymentWindows::receiveSum(double a) {
    ui->paidValue->setText(QString::number(a, 'f', 2) + " zł");
    if (!globalSet) return;


    if (a >= global) {

        Summary* summary = new Summary();
        summary->setAttribute(Qt::WA_DeleteOnClose);
        summary->setData(normalAmount, reducedAmount, a);
        summary->show();

        this->hide();

        emit sig_paymentCompleted();
        QTimer::singleShot(10000, this, [this]() {
            emit sig_backToMain();
            this->close();
        });


    }
}

void PaymentWindows::setPaymentData(double sum, int normalAmount, int reducedAmount) {
    this->allSum = sum;
    this->normalAmount = normalAmount;
    this->reducedAmount = reducedAmount;
}
