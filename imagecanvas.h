#ifndef IMAGECANVAS_H
#define IMAGECANVAS_H

#include <QImage>
#include <QWidget>

class ImageCanvas : public QWidget
{
    Q_OBJECT
public:
    explicit ImageCanvas(QWidget *parent = nullptr);
    void setImage(const QImage &image, double displayScale);
    void zoom(double factor);
    const QImage &image() const { return img; }

signals:
    void statusChanged(const QString &text);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    void updateSize();
    void report(const char *type, QMouseEvent *event);

    QImage img;
    QPoint origin{20, 10};   // 影像左上角在畫布上的位置
    double scale = 1.0;      // 只影響顯示，不改來源影像
};

#endif
