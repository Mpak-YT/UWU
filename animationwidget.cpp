#include "animationwidget.h"
#include <QDebug>
#include <iostream>

void AnimationWidget::stopAnimation() {
    stopOnClick = true;
}
void AnimationWidget::resumeAnimation() {
    stopOnClick = false;
}

void AnimationWidget::setPosition(const QPoint &pos) {
    position = pos;
    update();
}
QPoint AnimationWidget::getPosition() const {
    return position;
}

void AnimationWidget::startTimer(int interval) {
    if (timer)
        timer->start(interval);
}
void AnimationWidget::stopTimer() {
    if (timer) timer->stop();
}


void AnimationWidget::setDirection(AnimationWidget::Direction dir) {
    direction = dir;
}

void AnimationWidget::setAnimationMode(AnimationWidget::AnimationMode mode) {
    animationMode = mode;
}


AnimationWidget::AnimationWidget(QWidget *parent)
    : QWidget(parent), currentFrame(0), position(100, 100), targetPosition(100, 100), direction(Down), mouseTrackingEnabled(false)
{
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &AnimationWidget::nextFrame);
    timer->start(150);
}



void AnimationWidget::setFrames(const QVector<QPixmap> &frames_) {
    frames.clear();
    for (int i = 0; i < frames_.size(); ++i) {
        if (frames_[i].isNull())
            std::cout << "Frame NOT loaded: " << i << std::endl;
        else
            std::cout << "Frame loaded: " << i << std::endl;
        frames.append(frames_[i]);
    }
    currentFrame = 0;
    update();
}


int AnimationWidget::getCurrentFrame() const {
    return currentFrame;
}

void AnimationWidget::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    if (frames.isEmpty()) {
        std::cout << "No frames to draw!" << std::endl;
        return;
    }
    int offset = frameOffsetForDirection();
    int frameIdx = offset + currentFrame;
    if (frameIdx >= frames.size() || frames[frameIdx].isNull()) {
        std::cout << "Frame " << frameIdx << " is NULL or out of range, nothing to draw!" << std::endl;
        return;
    }
    QPixmap scaled = frames[frameIdx];
    QPoint drawPos = position - QPoint(scaled.width() / 2, scaled.height() / 2);
    painter.drawPixmap(drawPos, scaled);
        std::cout << "[AnimationWidget] paintEvent: geometry=" << geometry().x() << "," << geometry().y() << ", size=" << geometry().width() << "x" << geometry().height() << std::endl;
}

void AnimationWidget::nextFrame() {
    if (!frames.isEmpty() && !stopOnClick) {
        currentFrame = (currentFrame + 1) % 4;
        if (mouseTrackingEnabled) { // Only apply movement if mouse tracking is enabled
            int step = 17;
            QPoint delta = targetPosition - position;
            updateDirection(delta);
            double distance = std::sqrt(delta.x() * delta.x() + delta.y() * delta.y());
            QPoint nextPos = position;
            if (distance > step) {
                double k = step / distance;
                int moveX = int(delta.x() * k);
                int moveY = int(delta.y() * k);
                nextPos += QPoint(moveX, moveY);
            } else {
                nextPos = targetPosition;
            }
            // Корректные границы: центр анимации не выходит за пределы виджета
            int animW = 64, animH = 64;
            if (!frames.isEmpty()) {
                int offset = frameOffsetForDirection();
                int frameIdx = offset + currentFrame;
                if (frameIdx < frames.size()) {
                    animW = frames[frameIdx].width() / 4;
                    animH = frames[frameIdx].height() / 4;
                }
            }
            int halfW = animW / 2+10;
            int halfH = animH / 2+10;
            int minX = halfW;
            int maxX = width() - halfW;
            int minY = halfH;
            int maxY = height() - halfH;
            nextPos.setX(qBound(minX, nextPos.x(), maxX));
            nextPos.setY(qBound(minY, nextPos.y(), maxY));
            position = nextPos;
        }
        update();
    }
    if (frames.size() <= 1) {
        currentFrame = 0;
        update();
        return;
    }
}

void AnimationWidget::updateDirection(const QPoint &delta) {
    if (qAbs(delta.x()) > qAbs(delta.y())) {
        direction = (delta.x() > 0) ? Right : Left;
    } else {
        direction = (delta.y() > 0) ? Down : Up;
    }
}

void AnimationWidget::setMouseTrackingEnabled(bool enabled) {
    mouseTrackingEnabled = enabled;
    setMouseTracking(enabled);
}


void AnimationWidget::mouseMoveEvent(QMouseEvent *event) {
    if (mouseTrackingEnabled) {
        QPoint mousePos = event->pos();
        targetPosition = mousePos;
    }
}



int AnimationWidget::frameOffsetForDirection() const {
    switch (direction) {
        case Down: return 0;
        case Left: return 4;
        case Right: return 8;
        case Up: return 12;
    }
    return 0;
}

void AnimationWidget::mousePressEvent(QMouseEvent *event) {
    QWidget::mousePressEvent(event); // Всегда передаём событие дальше, не мешаем кнопкам
}


void AnimationWidget::setTargetPosition(const QPoint &pos) {
    targetPosition = pos;
}

void AnimationWidget::setObstacles(const QList<QRect> &obstacles_)
{
    obstacles = obstacles_;
}

void AnimationWidget::setFrameFolders(const QStringList &folders) {
    frameFolders = folders;
    // Загружаем кадры для всех направлений относительно папки с .exe
    QVector<QPixmap> allFrames;
    for (const QString &folder : frameFolders) {
        QString dirPath = QCoreApplication::applicationDirPath() + "/Niko/" + folder + "/";
        int i=1;
        QString path;
        while(QFile::exists(path = dirPath + QString("Niko%1.png").arg(i))) {
            QPixmap pix(path);
            allFrames.append(pix);
            i++;
        }
    }
    setFrames(allFrames);
}