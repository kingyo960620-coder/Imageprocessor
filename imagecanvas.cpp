#include "imagecanvas.h"

#include <QDebug>
#include <QMouseEvent>
#include <QPainter>
#include <QtMath>

ImageCanvas::ImageCanvas(QWidget *parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    updateSize();
}

void ImageCanvas::setImage(const QImage &image, double displayScale)
{
    img = image;
    scale = displayScale;
    updateSize();
    emit statusChanged(QString());
}

void ImageCanvas::zoom(double factor)
{
    scale = qBound(0.125, scale * factor, 80.0);
    updateSize();
}

void ImageCanvas::updateSize()
{
    const QSize shown = img.size() * scale;
    setFixedSize(qMax(200, origin.x() + shown.width() + 60),
                 qMax(120, origin.y() + shown.height() + 30));
    update();
}

void ImageCanvas::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    if (!img.isNull())
        painter.drawImage(QRect(origin, img.size() * scale), img);
}

void ImageCanvas::report(const char *type, QMouseEvent *event)
{
    const QPoint p = event->position().toPoint();
    const bool left = event->buttons() & Qt::LeftButton;
    qDebug() << type << p << (left ? "left=down" : "left=up");

    QString text = QStringLiteral("畫布(%1,%2) ").arg(p.x()).arg(p.y());
    const int x = qFloor((p.x() - origin.x()) / scale);
    const int y = qFloor((p.y() - origin.y()) / scale);
    if (img.valid(x, y)) {                        // 範圍內才讀像素
        const QColor c = img.pixelColor(x, y);
        text += QStringLiteral("影像(%1,%2) RGB(%3,%4,%5) 灰階=%6")
                    .arg(x).arg(y).arg(c.red()).arg(c.green()).arg(c.blue()).arg(qGray(c.rgb()));
    } else {
        text += QStringLiteral("影像外");
    }
    emit statusChanged(text);
}

void ImageCanvas::mousePressEvent(QMouseEvent *event)   { report("press", event); }
void ImageCanvas::mouseMoveEvent(QMouseEvent *event)    { report("move", event); }
void ImageCanvas::mouseReleaseEvent(QMouseEvent *event) { report("release", event); }

void ImageCanvas::leaveEvent(QEvent *)
{
    emit statusChanged(QStringLiteral("影像外"));
}
