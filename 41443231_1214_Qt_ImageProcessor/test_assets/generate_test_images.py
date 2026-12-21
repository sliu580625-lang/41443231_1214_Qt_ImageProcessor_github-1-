from pathlib import Path
import csv
from PIL import Image

out = Path(__file__).resolve().parent
out.mkdir(parents=True, exist_ok=True)

# 測試圖 A (3x2)：第一列 0, 64, 64；第二列 128, 255, 255
img_a = Image.new("L", (3, 2))
pixels_a = [0, 64, 64, 128, 255, 255]
img_a.putdata(pixels_a)
img_a.save(out / "test_A_3x2.png")

# 測試圖 B (2x2)：全 0
img_b = Image.new("L", (2, 2))
pixels_b = [0, 0, 0, 0]
img_b.putdata(pixels_b)
img_b.save(out / "test_B_2x2.png")

# T4 參考水平翻轉圖（第一列 64, 64, 0；第二列 255, 255, 128）
img_a_flip = Image.new("L", (3, 2))
img_a_flip.putdata([64, 64, 0, 255, 255, 128])
img_a_flip.save(out / "test_A_flip_ref.png")

# T1 期望 bins CSV
bins_a = {v: pixels_a.count(v) for v in sorted(set(pixels_a))}
with (out / "T1_A_bins.csv").open("w", newline="", encoding="utf-8") as f:
    writer = csv.writer(f)
    writer.writerow(["bin", "count"])
    for k, v in bins_a.items():
        writer.writerow([k, v])

print("Generated test_A_3x2.png, test_B_2x2.png, test_A_flip_ref.png, T1_A_bins.csv")
