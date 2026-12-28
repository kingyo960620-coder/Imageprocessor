#include "imageprocessor.h"
#include "histogram.h"
#include "imagecanvas.h"

#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QScrollArea>
#include <QStatusBar>
#include <QToolBar>
#include <QVBoxLayout>

ImageProcessor::ImageProcessor(QWidget *parent)
    : QMainWindow(parent), canvas(new ImageCanvas)
{
    setWindowTitle(QStringLiteral("影像處理"));

    auto *area = new QScrollArea;
    area->setWidget(canvas);
    setCentralWidget(area);
    connect(canvas, &ImageCanvas::statusChanged, this,
            [this](const QString &s) { statusBar()->showMessage(s); });

    QToolBar *bar = addToolBar(QStringLiteral("工具"));
    connect(bar->addAction(QStringLiteral("開啟檔案")), &QAction::triggered,
            this, &ImageProcessor::openFile);
    connect(bar->addAction(QStringLiteral("色塊測試圖")), &QAction::triggered,
            this, &ImageProcessor::loadTestImage);
    connect(bar->addAction(QStringLiteral("放大")), &QAction::triggered,
            this, [this] { canvas->zoom(2.0); });
    connect(bar->addAction(QStringLiteral("縮小")), &QAction::triggered,
            this, [this] { canvas->zoom(0.5); });
    flipAction = bar->addAction(QStringLiteral("水平翻轉"));
    connect(flipAction, &QAction::triggered, this, &ImageProcessor::showFlipped);
    histogramAction = bar->addAction(QStringLiteral("直方圖"));
    connect(histogramAction, &QAction::triggered,
            this, &ImageProcessor::showHistogram);

    flipAction->setEnabled(false);          // 未開圖時停用
    histogramAction->setEnabled(false);

    histogramWindow.setWindowTitle(QStringLiteral("直方圖"));
    auto *layout = new QVBoxLayout(&histogramWindow);
    chartLabel = new QLabel;
    countLabel = new QLabel;
    countLabel->setWordWrap(true);
    layout->addWidget(chartLabel);
    layout->addWidget(countLabel);

    flipWindow.setWindowTitle(QStringLiteral("水平翻轉預覽"));
    resize(600, 400);
}

void ImageProcessor::openFile()
{
    const QString path = QFileDialog::getOpenFileName(
        this, QStringLiteral("開啟影像"), QString(),
        QStringLiteral("影像 (*.png *.jpg *.jpeg *.bmp)"));
    if (path.isEmpty())
        return;

    const QImage image(path);
    if (image.isNull()) {
        QMessageBox::warning(this, QStringLiteral("錯誤"),
                             QStringLiteral("無法讀取影像"));
        return;
    }
    showImage(image, 1.0);
}

void ImageProcessor::loadTestImage()
{
    QImage image(3, 2, QImage::Format_RGB32);
    const QColor colors[2][3] = {{Qt::red, Qt::green, Qt::blue},
                                 {Qt::yellow, Qt::magenta, Qt::cyan}};
    for (int y = 0; y < 2; ++y)
        for (int x = 0; x < 3; ++x)
            image.setPixelColor(x, y, colors[y][x]);
    showImage(image, 40.0);
}

void ImageProcessor::showImage(const QImage &image, double scale)
{
    canvas->setImage(image, scale);
    flipAction->setEnabled(true);
    histogramAction->setEnabled(true);
    histogramWindow.close();                // 避免留下舊圖的結果
    flipWindow.close();
}

void ImageProcessor::showHistogram()
{
    if (canvas->image().isNull())
        return;

    const Histogram bins = calcHist(canvas->image());
    chartLabel->setPixmap(QPixmap::fromImage(drawHistogram(bins)));

    QStringList nonZero;
    qint64 total = 0;
    for (int g = 0; g < 256; ++g) {
        total += bins[g];
        if (bins[g] > 0 && nonZero.size() < 10)
            nonZero << QStringLiteral("H[%1]=%2").arg(g).arg(bins[g]);
    }
    countLabel->setText(QStringLiteral("總和 %1\n非零 bin（最多列 10 個）：%2")
                            .arg(total).arg(nonZero.join(QStringLiteral(", "))));
    histogramWindow.show();
    histogramWindow.raise();
}

void ImageProcessor::showFlipped()
{
    const QImage flipped = canvas->image().mirrored(true, false); // 來源不變
    QPixmap pixmap = QPixmap::fromImage(flipped);
    if (flipped.width() < 100)
        pixmap = pixmap.scaled(flipped.size() * 40);
    flipWindow.setPixmap(pixmap);
    flipWindow.adjustSize();
    flipWindow.show();
}
