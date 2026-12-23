import cv2
import numpy as np

INPUT_VIDEO = "video.mp4"   # Your source video
OUTPUT_FILE = "video.bin"   # Output binary file for ESP32
WIDTH, HEIGHT = 128, 64     # OLED resolution
TARGET_FPS = 15             # Match this in your ESP32 code

cap = cv2.VideoCapture(INPUT_VIDEO)
src_fps = cap.get(cv2.CAP_PROP_FPS)
frame_skip = max(1, int(round(src_fps / TARGET_FPS)))

frame_count = 0
saved_frames = 0

with open(OUTPUT_FILE, "wb") as f:
    while True:
        ret, frame = cap.read()
        if not ret:
            break
        if frame_count % frame_skip == 0:
            # Resize to OLED dimensions and convert to grayscale
            resized = cv2.resize(frame, (WIDTH, HEIGHT))
            gray = cv2.cvtColor(resized, cv2.COLOR_BGR2GRAY)
            # Convert to pure black & white (adjust threshold 127 if needed)
            _, bw = cv2.threshold(gray, 127, 255, cv2.THRESH_BINARY)
            
            # Pack 8 horizontal pixels into 1 byte (MSB first, matching Adafruit drawBitmap)
            packed = np.packbits(bw.flatten() > 0)
            f.write(packed.tobytes())
            saved_frames += 1
        frame_count += 1

cap.release()
print(f"Done! Saved {saved_frames} frames ({saved_frames * 1024} bytes) to {OUTPUT_FILE}")