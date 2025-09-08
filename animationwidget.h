#include <QList>
#include <QRect>

#pragma once
#include <QWidget>
#include <QTimer>
#include <QPixmap>
#include <QVector>
#include <QPainter>
#include <QMouseEvent>
#include <QStringList>
#include <QFile>

class AnimationWidget : public QWidget {
    Q_OBJECT
public:
    enum Direction { Down, Left, Right, Up };
    enum AnimationMode { Loop, PingPong };    
private:
    AnimationMode animationMode = Loop;
    int pingPongDirection = 1;
    bool stopOnClick = false;
    QList<QRect> obstacles;
    QVector<QPixmap> frames;
    int currentFrame;
    QPoint position;
    QPoint targetPosition;
    QTimer *timer;
    Direction direction;
    bool mouseTrackingEnabled = false; // Reintroduce mouseTrackingEnabled
    void updateDirection(const QPoint &mousePos);
    int frameOffsetForDirection() const;
    QStringList frameFolders; // Папки для направлений

public:
    void stopTimer();
    explicit AnimationWidget(QWidget *parent = nullptr);
    void setAnimationMode(AnimationMode mode);
    void startTimer(int interval);
    void setFrames(const QVector<QPixmap> &frames); // Все кадры
    void setPosition(const QPoint &pos);           // Задать положение
    QPoint getPosition() const;
    int getCurrentFrame() const;
    void setObstacles(const QList<QRect> &obstacles);
    void stopAnimation();
    void resumeAnimation();
    void setTargetPosition(const QPoint &pos); // Установить целевую позицию
    void setFrameFolders(const QStringList &folders); // Задать папки для кадров
    void setMouseTrackingEnabled(bool enabled);
    void setDirection(Direction dir); // Установить направление

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void nextFrame();
};
