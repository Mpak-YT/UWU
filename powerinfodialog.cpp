#include "powerinfodialog.h"
#include "animationwidget.h"
#include <QCoreApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QProcess>
#include <QDateTime>
#include <QFile>
#include <windows.h>
#include <powrprof.h>
#pragma comment(lib, "PowrProf.lib")
#include <iostream>

PowerInfoDialog::PowerInfoDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Power Information");
    resize(700, 400);

    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    QVBoxLayout *infoLayout = new QVBoxLayout();

    QLabel *infoLabel = new QLabel(this);
    infoLabel->setObjectName("infoLabel");
    infoLayout->addWidget(infoLabel);

    QPushButton *sleepBtn = new QPushButton("Sleep", this);
    QPushButton *hibernateBtn = new QPushButton("Hibernate", this);
    infoLayout->addWidget(sleepBtn);
    infoLayout->addWidget(hibernateBtn);

    mainLayout->addLayout(infoLayout);

    // Main animation widget
    AnimationWidget *playWidget = new AnimationWidget(this);
    playWidget->setFixedSize(200, 200);
    mainLayout->addWidget(playWidget);

    QVector<QPixmap> playFrames;
    QString playPath = QCoreApplication::applicationDirPath() + "/Niko/PLAY/";
    for (int i = 1; i <= 4; ++i) {
        QString path = playPath + QString("NikoPlay%1.png").arg(i);
        std::cout << "Trying to load frame: " << path.toStdString() << std::endl;
        playFrames.append(QPixmap(path));
    }
    playWidget->setFrames(playFrames);
    playWidget->setAnimationMode(AnimationWidget::PingPong);
    playWidget->setPosition(QPoint(playWidget->width() / 2, playWidget->height() / 2)); // Set initial position
    playWidget->startTimer(150);

    // Bulb animation widget
    bulbLabel = new QLabel(this);
    bulbLabel->setFixedSize(64, 64);
    QString bulbPath = QCoreApplication::applicationDirPath() + "/Niko/PLAY/bulb.png";
    QPixmap bulbPixmap(bulbPath);
    if (bulbPixmap.isNull()) {
        std::cout << "Failed to load bulb image: " << bulbPath.toStdString() << std::endl;
        bulbLabel->setText("Image not found");
    } else {
        bulbLabel->setPixmap(bulbPixmap);
    }
    bulbLabel->setAlignment(Qt::AlignCenter);
    bulbLabel->move(width() -145, height() / 2 + 10);
    bulbLabel->raise();
    bulbLabel->show();

    connect(sleepBtn, &QPushButton::clicked, this, &PowerInfoDialog::sleepMode);
    connect(hibernateBtn, &QPushButton::clicked, this, &PowerInfoDialog::hibernateMode);

    // Получаем тип батареи один раз
    batteryType = getBatteryType();

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &PowerInfoDialog::updateInfo);
    timer->start(1000);
    updateInfo();
}

PowerInfoDialog::~PowerInfoDialog() {}

QString PowerInfoDialog::getBatteryType() {
    QString batteryType = "Unknown";
    QProcess ps;
    ps.start("powershell", QStringList() << "-Command" << "Get-WmiObject Win32_Battery | Select-Object -ExpandProperty Chemistry");
    ps.waitForFinished(500);
    QString output = ps.readAllStandardOutput().trimmed();
    if (!output.isEmpty()) {
        bool ok = false;
        int chem = output.toInt(&ok);
        if (ok) {
            switch (chem) {
                case 1: batteryType = "Other"; break;
                case 2: batteryType = "Unknown"; break;
                case 3: batteryType = "Lead Acid"; break;
                case 4: batteryType = "Nickel Cadmium"; break;
                case 5: batteryType = "Nickel Metal Hydride"; break;
                case 6: batteryType = "Lithium-ion"; break;
                case 7: batteryType = "Zinc air"; break;
                case 8: batteryType = "Lithium Polymer"; break;
                default: batteryType = "Other"; break;
            }
        }
    }
    return batteryType;
}

void PowerInfoDialog::updateInfo() {
    SYSTEM_POWER_STATUS sps;
    QString info;
    static qint64 batteryStartTime = 0;
    static bool wasOnBattery = false;

    if (GetSystemPowerStatus(&sps)) {
        info += "Power Type: ";
        bool onBattery = (sps.ACLineStatus == 0);
        info += onBattery ? "Battery" : (sps.ACLineStatus == 1 ? "AC" : "Unknown");
        info += "\nBattery Type: ";
        if (sps.BatteryFlag == 128) {
            info += "No battery";
        } else if (batteryType == "Unknown") {
            info += "Тип не определен или не поддерживается";
        } else {
            info += batteryType;
        }
        info += "\nBattery Level: ";
        info += QString::number(sps.BatteryLifePercent) + "%";
        info += "\nPower Saving Mode: ";
        info += (sps.SystemStatusFlag == 1) ? "Battery Saver" : "Normal";
        info += "\nBattery Life Time (осталось): ";
        info += (sps.BatteryLifeTime != -1) ? QString::number(sps.BatteryLifeTime / 60) + " min" : "Unknown";

        // Засечь время работы от батареи
        if (onBattery) {
            if (!wasOnBattery) {
                batteryStartTime = QDateTime::currentSecsSinceEpoch();
            }
            qint64 elapsed = QDateTime::currentSecsSinceEpoch() - batteryStartTime;
            info += "\nВремя работы от батареи: ";
            info += QString::number(elapsed / 60) + " мин";
        } else {
            if (wasOnBattery && batteryStartTime != 0) {
                batteryStartTime = 0;
            }
        }
        wasOnBattery = onBattery;
    } else {
        info = "Cannot get power info.";
    }
    setInfoText(info);
}

void PowerInfoDialog::setInfoText(const QString &text) {
    QLabel *label = findChild<QLabel*>("infoLabel");
    if (label) label->setText(text);
}

void PowerInfoDialog::sleepMode() {
    QProcess::startDetached("cmd.exe", {"/c", "rundll32.exe powrprof.dll,SetSuspendState 0,1,0"});
}

void PowerInfoDialog::hibernateMode() {
    QProcess::startDetached("cmd.exe", {"/c", "rundll32.exe powrprof.dll,SetSuspendState Hibernate"});
}
