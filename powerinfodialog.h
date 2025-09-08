#pragma once
#include <QDialog>
#include <QTimer>
#include <QPropertyAnimation> // Include QPropertyAnimation header
#include <QLabel>

class AnimationWidget; // Forward declaration

class PowerInfoDialog : public QDialog {
    Q_OBJECT
public:
    explicit PowerInfoDialog(QWidget *parent = nullptr);
    ~PowerInfoDialog();

private slots:
    void updateInfo();
    void sleepMode();
    void hibernateMode();

private:
    QLabel *bulbLabel;
    QPropertyAnimation *bulbAnimation;
    QTimer *timer;
    QString batteryType;
    void getPowerInfo();
    void setInfoText(const QString &text);
    QString getBatteryType();
};
