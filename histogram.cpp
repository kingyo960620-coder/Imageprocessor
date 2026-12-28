#include "histogram.h"

#include <QPainter>
#include <algorithm>

Histogram calcHist(const QImage &image)
{
    Histogram bins{};                       // 每次呼叫都從 256 個零開始
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x)
            ++bins[qGray(image.pixel(x, y))];
    return bins;
}

QImage drawHistogram(const Histogram &bins)
{
    const int margin = 10, barWidth = 2, plotHeight = 200;
    const int baseline = margin + plotHeight;
    QImage chart(256 * barWidth + 2 * margin, baseline + margin,
                 QImage::Format_RGB32);
    chart.fill(Qt::white);

    QPainter painter(&chart);
    painter.fillRect(margin, baseline, 256 * barWidth, 1, Qt::gray);

    const int maxCount = *std::max_element(bins.begin(), bins.end());
    if (maxCount == 0)
        return chart;

    for (int g = 0; g < 256; ++g) {
        if (bins[g] == 0)
            continue;
        const int h = qRound(plotHeight * double(bins[g]) / maxCount);
        painter.fillRect(margin + g * barWidth, baseline - h,
                         barWidth, h, Qt::black);
    }
    return chart;
}
