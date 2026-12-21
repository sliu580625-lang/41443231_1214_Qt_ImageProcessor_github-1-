# ImageProcessor (Qt 6 Widgets / C++17)

專案識別碼：`41443231_1214`

## 包含功能
- 檔案管理：開圖、另存影像、匯出直方圖 CSV（含空圖守衛與按鈕啟用狀態控制）
- 影像處理：灰階直方圖統計（0–255 bins、總像素、非零灰階、最大柱高）、水平翻轉、順時針旋轉 90°、中心裁切 50%
- 檢視操作：放大、縮小、重設縮放（100%），統計來源維持邏輯影像不受顯示縮放影響
- 測試與文件：`test_assets/generate_test_images.py`、`docs/W01_W02_W03_answers.md`

## 建置方式
- **qmake**：在 Qt Creator 開啟 `ImageProcessor.pro` 並建置。
- **CMake**：開啟 `CMakeLists.txt` 或執行 `cmake -B build && cmake --build build`。
