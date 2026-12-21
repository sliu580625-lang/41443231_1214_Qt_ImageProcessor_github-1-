#include "mainwindow.h"
#include "imageprocessor.h"
#include <QDockWidget>
#include <QFile>
#include <QFileDialog>
#include <QMenuBar>
#include <QMessageBox>
#include <QScrollArea>
#include <QTextStream>
#include <QToolBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("ImageProcessor [41443231_1214]"));

    auto* scroll = new QScrollArea(this);
    m_imageLabel = new QLabel(scroll);
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setText(QStringLiteral("尚未載入影像（請由「檔案 → 開圖」載入）"));
    scroll->setWidget(m_imageLabel);
    scroll->setWidgetResizable(true);
    setCentralWidget(scroll);

    auto* dock = new QDockWidget(QStringLiteral("灰階直方圖"), this);
    m_histWidget = new HistogramWidget(dock);
    dock->setWidget(m_histWidget);
    addDockWidget(Qt::RightDockWidgetArea, dock);

    QMenu* fileMenu = menuBar()->addMenu(QStringLiteral("檔案"));
    m_actOpen = fileMenu->addAction(QStringLiteral("開圖"));
    m_actSave = fileMenu->addAction(QStringLiteral("另存影像"));
    m_actExportCsv = fileMenu->addAction(QStringLiteral("匯出直方圖 CSV"));

    QMenu* viewMenu = menuBar()->addMenu(QStringLiteral("檢視"));
    m_actZoomIn = viewMenu->addAction(QStringLiteral("放大"));
    m_actZoomOut = viewMenu->addAction(QStringLiteral("縮小"));
    m_actZoomReset = viewMenu->addAction(QStringLiteral("重設縮放 (100%)"));

    QMenu* imgMenu = menuBar()->addMenu(QStringLiteral("影像"));
    m_actFlipH = imgMenu->addAction(QStringLiteral("水平翻轉"));
    m_actRotate90 = imgMenu->addAction(QStringLiteral("順時針旋轉 90°"));
    m_actCropHalf = imgMenu->addAction(QStringLiteral("中心裁切 50%"));
    m_actHistogram = imgMenu->addAction(QStringLiteral("直方圖"));

    QToolBar* tb = addToolBar(QStringLiteral("主工具列"));
    tb->addAction(m_actOpen);
    tb->addAction(m_actSave);
    tb->addSeparator();
    tb->addAction(m_actZoomIn);
    tb->addAction(m_actZoomOut);
    tb->addAction(m_actZoomReset);
    tb->addSeparator();
    tb->addAction(m_actFlipH);
    tb->addAction(m_actRotate90);
    tb->addAction(m_actCropHalf);
    tb->addAction(m_actHistogram);

    connect(m_actOpen, &QAction::triggered, this, &MainWindow::onOpenImage);
    connect(m_actSave, &QAction::triggered, this, &MainWindow::onSaveImage);
    connect(m_actExportCsv, &QAction::triggered, this, &MainWindow::onExportHistogramCsv);
    connect(m_actHistogram, &QAction::triggered, this, &MainWindow::onShowHistogram);
    connect(m_actFlipH, &QAction::triggered, this, &MainWindow::onFlipHorizontal);
    connect(m_actRotate90, &QAction::triggered, this, &MainWindow::onRotate90CW);
    connect(m_actCropHalf, &QAction::triggered, this, &MainWindow::onCropCenterHalf);
    connect(m_actZoomIn, &QAction::triggered, this, &MainWindow::onZoomIn);
    connect(m_actZoomOut, &QAction::triggered, this, &MainWindow::onZoomOut);
    connect(m_actZoomReset, &QAction::triggered, this, &MainWindow::onZoomReset);

    updateActionStates();
}

void MainWindow::onOpenImage() {
    const QString path = QFileDialog::getOpenFileName(
        this, QStringLiteral("開啟影像"), QString(),
        QStringLiteral("Images (*.png *.jpg *.jpeg *.bmp)"));
    if (path.isEmpty()) return;

    QImage loaded(path);
    if (loaded.isNull()) {
        QMessageBox::warning(this, QStringLiteral("開圖失敗"), QStringLiteral("無法讀取所選影像檔案。"));
        return;
    }

    m_sourceImage = loaded;
    m_sourceName = QFileInfo(path).fileName();
    m_zoomFactor = 1.0;
    m_histWidget->clearHistogram();
    refreshImageView();
    updateActionStates();
}

void MainWindow::onSaveImage() {
    if (m_sourceImage.isNull()) return;
    const QString path = QFileDialog::getSaveFileName(
        this, QStringLiteral("另存影像"), m_sourceName,
        QStringLiteral("PNG (*.png);;BMP (*.bmp);;JPEG (*.jpg)"));
    if (path.isEmpty()) return;

    if (!m_sourceImage.save(path)) {
        QMessageBox::warning(this, QStringLiteral("存檔失敗"), QStringLiteral("無法寫入影像檔案。"));
    }
}

void MainWindow::onShowHistogram() {
    if (m_sourceImage.isNull()) {
        m_histWidget->clearHistogram();
        return;
    }
    const HistogramResult hist = ImageProcessor::computeGrayHistogram(m_sourceImage);
    m_histWidget->setHistogram(hist, m_sourceName);
}

void MainWindow::onExportHistogramCsv() {
    if (m_sourceImage.isNull()) return;
    const HistogramResult hist = ImageProcessor::computeGrayHistogram(m_sourceImage);
    m_histWidget->setHistogram(hist, m_sourceName);

    const QString path = QFileDialog::getSaveFileName(
        this, QStringLiteral("匯出直方圖 CSV"), QStringLiteral("histogram_bins.csv"),
        QStringLiteral("CSV (*.csv)"));
    if (path.isEmpty()) return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, QStringLiteral("匯出失敗"), QStringLiteral("無法開啟 CSV 檔案。"));
        return;
    }
    QTextStream out(&file);
    out << m_histWidget->exportBinsCsvSummary();
}

void MainWindow::onFlipHorizontal() {
    if (m_sourceImage.isNull()) return;
    m_sourceImage = ImageProcessor::flipHorizontal(m_sourceImage);
    refreshImageView();
}

void MainWindow::onRotate90CW() {
    if (m_sourceImage.isNull()) return;
    m_sourceImage = ImageProcessor::rotate90Clockwise(m_sourceImage);
    refreshImageView();
}

void MainWindow::onCropCenterHalf() {
    if (m_sourceImage.isNull()) return;
    const int w = m_sourceImage.width();
    const int h = m_sourceImage.height();
    QRect cropRect(w / 4, h / 4, qMax(1, w / 2), qMax(1, h / 2));
    QImage cropped = ImageProcessor::cropImage(m_sourceImage, cropRect);
    if (!cropped.isNull()) {
        m_sourceImage = cropped;
        refreshImageView();
    }
}

void MainWindow::onZoomIn() {
    if (m_sourceImage.isNull()) return;
    m_zoomFactor *= 1.5;
    refreshImageView();
}

void MainWindow::onZoomOut() {
    if (m_sourceImage.isNull()) return;
    m_zoomFactor = qMax(0.25, m_zoomFactor / 1.5);
    refreshImageView();
}

void MainWindow::onZoomReset() {
    if (m_sourceImage.isNull()) return;
    m_zoomFactor = 1.0;
    refreshImageView();
}

void MainWindow::refreshImageView() {
    if (m_sourceImage.isNull()) {
        m_imageLabel->clear();
        m_imageLabel->setText(QStringLiteral("尚未載入影像"));
        return;
    }
    const QSize targetSize = m_sourceImage.size() * m_zoomFactor;
    QPixmap scaled = QPixmap::fromImage(m_sourceImage)
                         .scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    m_imageLabel->setPixmap(scaled);
    m_imageLabel->resize(scaled.size());
}

void MainWindow::updateActionStates() {
    const bool hasImage = !m_sourceImage.isNull();
    m_actSave->setEnabled(hasImage);
    m_actExportCsv->setEnabled(hasImage);
    m_actHistogram->setEnabled(hasImage);
    m_actFlipH->setEnabled(hasImage);
    m_actRotate90->setEnabled(hasImage);
    m_actCropHalf->setEnabled(hasImage);
    m_actZoomIn->setEnabled(hasImage);
    m_actZoomOut->setEnabled(hasImage);
    m_actZoomReset->setEnabled(hasImage);
}
