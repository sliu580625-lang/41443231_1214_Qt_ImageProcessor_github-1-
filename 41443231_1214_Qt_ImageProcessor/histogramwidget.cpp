#include "histogramwidget.h"
#include <QPainter>
#include <QStringList>

HistogramWidget::HistogramWidget(QWidget* parent)
    : QWidget(parent) {
    setMinimumSize(540, 280);
}

void HistogramWidget::setHistogram(const HistogramResult& data, const QString& sourceLabel) {
    m_data = data;
    m_sourceLabel = sourceLabel;
    update();
}

void HistogramWidget::clearHistogram() {
    m_data = HistogramResult{};
    m_sourceLabel.clear();
    update();
}

QString HistogramWidget::exportBinsCsvSummary() const {
    QStringList lines;
    lines << QStringLiteral("bin,count");
    for (int i = 0; i < 256; ++i) {
        if (m_data.bins[i] > 0) {
            lines << QStringLiteral("%1,%2").arg(i).arg(m_data.bins[i]);
        }
    }
    return lines.join(QStringLiteral("\n"));
}

void HistogramWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter p(this);
    p.fillRect(rect(), Qt::white);

    if (!m_data.valid || m_data.maxBinCount <= 0) {
        p.setPen(Qt::gray);
        p.drawText(rect(), Qt::AlignCenter, QStringLiteral("無可顯示的直方圖資料（請先開圖並觸發直方圖）"));
        return;
    }

    const int marginL = 44;
    const int marginR = 16;
    const int marginT = 36;
    const int marginB = 46;
    const int plotW = qMax(1, width() - marginL - marginR);
    const int plotH = qMax(1, height() - marginT - marginB);

    p.setPen(Qt::black);
    p.drawText(marginL, 18,
               QStringLiteral("來源：%1 | 總像素：%2 | 非零灰階：%3 | 最大柱高：%4")
                   .arg(m_sourceLabel)
                   .arg(m_data.totalPixels)
                   .arg(m_data.nonZeroBins)
                   .arg(m_data.maxBinCount));

    p.drawRect(marginL, marginT, plotW, plotH);

    for (int i = 0; i < 256; ++i) {
        const int count = m_data.bins[i];
        if (count == 0) continue;

        const double x0 = marginL + (static_cast<double>(i) / 256.0) * plotW;
        const double x1 = marginL + (static_cast<double>(i + 1) / 256.0) * plotW;
        const int barW = qMax(2, static_cast<int>(x1 - x0));
        const int barH = static_cast<int>((static_cast<double>(count) / m_data.maxBinCount) * plotH);
        const int yTop = marginT + plotH - barH;

        p.fillRect(QRect(static_cast<int>(x0), yTop, barW, barH), Qt::darkBlue);
    }

    p.drawText(marginL, height() - 22, QStringLiteral("0"));
    p.drawText(marginL + plotW / 2 - 12, height() - 22, QStringLiteral("128"));
    p.drawText(marginL + plotW - 24, height() - 22, QStringLiteral("255"));

    QStringList nonZeroList;
    for (int i = 0; i < 256; ++i) {
        if (m_data.bins[i] > 0) {
            nonZeroList << QStringLiteral("%1:%2").arg(i).arg(m_data.bins[i]);
        }
    }
    p.setPen(Qt::darkGray);
    p.drawText(marginL, height() - 6, QStringLiteral("分布：%1").arg(nonZeroList.join(QStringLiteral(", "))));
}
