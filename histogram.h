#ifndef HISTOGRAM_H
#define HISTOGRAM_H

#include <QImage>
#include <array>

using Histogram = std::array<int, 256>;

Histogram calcHist(const QImage &image);
QImage drawHistogram(const Histogram &bins);

#endif
