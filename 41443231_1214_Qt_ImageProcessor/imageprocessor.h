#pragma once

#include <QImage>
#include <array>

struct HistogramResult {
    std::array<int, 256> bins{};
    int totalPixels = 0;
    int nonZeroBins = 0;
    int maxBinCount = 0;
    bool valid = false;
};

class ImageProcessor {
public:
    static HistogramResult computeGrayHistogram(const QImage& image);
    static QImage flipHorizontal(const QImage& image);
    static QImage rotate90Clockwise(const QImage& image);
    static QImage cropImage(const QImage& image, const QRect& rect);
};
