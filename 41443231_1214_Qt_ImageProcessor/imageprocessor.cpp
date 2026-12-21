#include "imageprocessor.h"
#include <QTransform>

HistogramResult ImageProcessor::computeGrayHistogram(const QImage& image) {
    HistogramResult result;
    if (image.isNull() || image.width() <= 0 || image.height() <= 0) {
        return result;
    }

    QImage gray = (image.format() == QImage::Format_Grayscale8)
                      ? image
                      : image.convertToFormat(QImage::Format_Grayscale8);

    const int w = gray.width();
    const int h = gray.height();

    for (int y = 0; y < h; ++y) {
        const uchar* row = gray.constScanLine(y);
        for (int x = 0; x < w; ++x) {
            const int v = static_cast<int>(row[x]);
            result.bins[v] += 1;
            result.totalPixels += 1;
            if (result.bins[v] > result.maxBinCount) {
                result.maxBinCount = result.bins[v];
            }
        }
    }

    int nonZero = 0;
    for (int i = 0; i < 256; ++i) {
        if (result.bins[i] > 0) {
            ++nonZero;
        }
    }
    result.nonZeroBins = nonZero;
    result.valid = (result.totalPixels > 0);
    return result;
}

QImage ImageProcessor::flipHorizontal(const QImage& image) {
    if (image.isNull()) {
        return QImage();
    }
    return image.mirrored(true, false);
}

QImage ImageProcessor::rotate90Clockwise(const QImage& image) {
    if (image.isNull()) {
        return QImage();
    }
    QTransform transform;
    transform.rotate(90.0);
    return image.transformed(transform, Qt::SmoothTransformation);
}

QImage ImageProcessor::cropImage(const QImage& image, const QRect& rect) {
    if (image.isNull()) {
        return QImage();
    }
    QRect bounded = rect.intersected(image.rect());
    if (bounded.isEmpty()) {
        return QImage();
    }
    return image.copy(bounded);
}
