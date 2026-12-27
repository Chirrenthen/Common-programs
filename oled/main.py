from pathlib import Path

BIN_FILE = "video.bin"
OUT_INO = "oled_video_embedded.ino"
FPS = 15  # Match the frame rate used when creating video.bin

data = Path(BIN_FILE).read_bytes()
frame_size = (128 * 64) // 8  # 1024 bytes per 128x64 frame

if len(data) < frame_size:
    raise SystemExit(
        f"{BIN_FILE} is only {len(data)} bytes (needs at least {frame_size} bytes for 1 frame)."
    )

total_frames = len(data) // frame_size
print(f"Read {len(data):,} bytes ({total_frames} full 128x64 frames).")
if len(data) > 900_000:
    print("Note: Over ~900 KB - choose 'Huge APP (3MB No OTA/1MB SPIFFS)' in Arduino IDE.")

# Format binary bytes into C hex rows (16 bytes per line)
hex_lines = [
    "  " + ", ".join(f"0x{b:02X}" for b in data[i : i + 16])
    for i in range(0, len(data), 16)
]
hex_array = ",\n".join(hex_lines)

ino_code = f"""#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define OLED_RESET     -1 // Reset pin # (or -1 if sharing reset pin)
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const size_t FRAME_SIZE = (SCREEN_WIDTH * SCREEN_HEIGHT) / 8; // 1024 bytes
const unsigned long FRAME_DELAY_MS = 1000 / {FPS};

// Embedded video.bin ({len(data)} bytes, {total_frames} frames)
const uint8_t video_data[] PROGMEM = {{
{hex_array}
}};

const size_t TOTAL_FRAMES = sizeof(video_data) / FRAME_SIZE;
size_t currentFrame = 0;

void setup() {{
  Serial.begin(115200);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {{
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }}

  display.clearDisplay();
  display.display();

  Serial.printf("Playing %u embedded frames at %d FPS\\n", (unsigned)TOTAL_FRAMES, {FPS});
}}

void loop() {{
  unsigned long frameStart = millis();

  const uint8_t* framePtr = video_data + (currentFrame * FRAME_SIZE);

  display.clearDisplay();
  display.drawBitmap(0, 0, framePtr, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  display.display();

  currentFrame = (currentFrame + 1) % TOTAL_FRAMES;

  unsigned long elapsed = millis() - frameStart;
  if (elapsed < FRAME_DELAY_MS) {{
    delay(FRAME_DELAY_MS - elapsed);
  }}
}}
"""

Path(OUT_INO).write_text(ino_code, encoding="utf-8")
print(f"Done! Created: {OUT_INO}")