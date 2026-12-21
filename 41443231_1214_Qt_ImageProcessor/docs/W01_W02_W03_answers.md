# ImageProcessor (41443231_1214) — W01 / W02 / W03 作答整理

## W01
- (1) 直方圖提供灰階分布與頻率；不足處為缺乏空間位置與結構；需回原圖回答區域/邊緣問題。
- (2) 操作：開圖 → 觸發直方圖 → 查看結果；統計來源應為未受視圖縮放污染的 QImage；純檢視放大不應改變直方圖。
- (3) 測試圖 A (3x2)：非零灰階 64(2), 128(1), 255(2)，總像素 6，最高柱 64 與 255（皆為 2）；錯誤判準為各 bin 加總須等於 6。

## W02
- (1) 提示詞已納入 Qt 6 Widgets、C++17、既有 MainWindow/ImageProcessor、影像來源、預期輸出與空圖行為。
- (2) 資料流：QAction::triggered() -> MainWindow::onShowHistogram() -> ImageProcessor::computeGrayHistogram() -> HistogramWidget::paintEvent()。
- (3) 風險為未檢查 isNull/格式或除以零；以 Format_Grayscale8 轉換與守衛修正。

## W03
- (1) 檔名：`imageprocessor.cpp`、`histogramwidget.cpp`、`mainwindow.cpp`；像素計數：`result.bins[v] += 1;`；柱高換算：`const int barH = static_cast<int>((static_cast<double>(count) / m_data.maxBinCount) * plotH);`。
- (2) 取捨：拒絕直接統計顯示用 QPixmap，改以 m_sourceImage 為統計來源並於開新圖時清除直方圖。
- (3) 證據檔名：T0_disabled_action.png、T1_A_hist.png、T1_A_bins.csv、T2_B_hist_1.png、T2_B_hist_2.png、T3_zoom_hist.png、T4_flip_preview.png、T4_A_hist_check.png。
