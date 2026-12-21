#pragma once

#include "histogramwidget.h"
#include <QAction>
#include <QFileInfo>
#include <QImage>
#include <QLabel>
#include <QMainWindow>

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onOpenImage();
    void onSaveImage();
    void onShowHistogram();
    void onExportHistogramCsv();
    void onFlipHorizontal();
    void onRotate90CW();
    void onCropCenterHalf();
    void onZoomIn();
    void onZoomOut();
    void onZoomReset();

private:
    void refreshImageView();
    void updateActionStates();

    QImage m_sourceImage;
    QString m_sourceName;
    double m_zoomFactor = 1.0;

    QLabel* m_imageLabel = nullptr;
    HistogramWidget* m_histWidget = nullptr;

    QAction* m_actOpen = nullptr;
    QAction* m_actSave = nullptr;
    QAction* m_actHistogram = nullptr;
    QAction* m_actExportCsv = nullptr;
    QAction* m_actFlipH = nullptr;
    QAction* m_actRotate90 = nullptr;
    QAction* m_actCropHalf = nullptr;
    QAction* m_actZoomIn = nullptr;
    QAction* m_actZoomOut = nullptr;
    QAction* m_actZoomReset = nullptr;
};
