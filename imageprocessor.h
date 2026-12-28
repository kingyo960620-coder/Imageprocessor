#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QLabel>
#include <QMainWindow>

class ImageCanvas;
class QAction;

class ImageProcessor : public QMainWindow
{
    Q_OBJECT
public:
    explicit ImageProcessor(QWidget *parent = nullptr);

private:
    void openFile();
    void loadTestImage();
    void showImage(const QImage &image, double scale);
    void showHistogram();
    void showFlipped();

    ImageCanvas *canvas;
    QAction *histogramAction;
    QAction *flipAction;
    QWidget histogramWindow;   // 重用同一個視窗
    QLabel *chartLabel;
    QLabel *countLabel;
    QLabel flipWindow;
};

#endif
