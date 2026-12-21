#pragma once

#include "imageprocessor.h"
#include <QWidget>

class HistogramWidget : public QWidget {
    Q_OBJECT
public:
    explicit HistogramWidget(QWidget* parent = nullptr);
    void setHistogram(const HistogramResult& data, const QString& sourceLabel);
    void clearHistogram();
    QString exportBinsCsvSummary() const;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    HistogramResult m_data;
    QString m_sourceLabel;
};
