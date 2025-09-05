/*
  Authored by
  Moses Jaguar
  622023006
*/

#include "Global.h"

void setup() {
  Serial.begin(115200);
  Serial.println("Mulai setup untuk Robot Deteksi Warna...");

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;

  config.pixel_format = PIXFORMAT_RGB565;

  config.frame_size = FRAMESIZE_QQVGA;

  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.grab_mode = CAMERA_GRAB_LATEST;
  config.fb_count = 1;


  // ---------------- Inisialisasi kamera --------------------------
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Inisialisasi kamera gagal dengan error 0x%x", err);
    ESP.restart();
  }

  sensor_t* s = esp_camera_sensor_get();

  if (s->id.PID == OV3660_PID) {
    s->set_vflip(s, 1);  
    s->set_brightness(s, 1);
    s->set_saturation(s, 0);
  }

  Serial.println("Setup selesai. Kamera siap untuk deteksi warna.");
  Motion(0, 0);

  // ------------- Init Oled --------------------- //
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  // if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
  //   Serial.println(F("SSD1306 allocation failed"));
  //   for (;;)
  //     ;  // Don't proceed, loop forever
  // }

  // display.display();
  // delay(2000); // Pause for 2 seconds
  // display.clearDisplay();
}

void loop() {

  // HSV_callibration();
  run();
}

void run() {
  // --------- Ambil gambar dari kamera ------------ //
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Gagal mengambil frame");
    return;
  }
  int red_count = 0;
  int yellow_count = 0;
  int green_count = 0;


  int PIXEL_STEP = 5;  // Hanya proses 1 dari 5 piksel untuk optimasi

  // ----------- Proses Gambar dengan Optimasi -------------- //
  for (int y = 0; y < fb->height; y += PIXEL_STEP) {
    for (int x = 0; x < fb->width; x += PIXEL_STEP) {
      int index = (y * fb->width + x) * 2;
      uint16_t color = (fb->buf[index] << 8) | fb->buf[index + 1];

      uint8_t r = (color >> 11) & 0x1F;
      uint8_t g = (color >> 5) & 0x3F;
      uint8_t b = color & 0x1F;
      r = r << 3;
      g = g << 2;
      b = b << 3;

      float h, s, v;
      rgb2hsv(r, g, b, h, s, v);

      if (s > 0.20 && v > 0.40) {
        if ((h >= 0 && h < 15) || (h >= 340 && h <= 360)) {
          red_count++;
        } else if (h >= 30 && h < 60) {
          yellow_count++;
        } else if (h >= 80 && h < 120) {
          green_count++;
        }
      }
    }
  }

  esp_camera_fb_return(fb);  // harus di return

  Serial.printf("Merah: %d, Kuning: %d, Hijau: %d\n", red_count, yellow_count, green_count);  // debug

  int DETECTION_THRESHOLD = 10;  // Minimal piksel terdeteksi untuk ambil keputusan

  if (red_count > green_count && red_count > yellow_count && red_count > DETECTION_THRESHOLD) {
    Serial.println("KEPUTUSAN: MERAH -> Berhenti");
    Motion(0, 0);
    digitalWrite(LED_PIN, LOW);  // Contoh indikator
    // OledPrint(2);
  } else if (yellow_count > red_count && yellow_count > green_count && yellow_count > DETECTION_THRESHOLD) {
    Serial.println("KEPUTUSAN: KUNING -> Pelan (PWM 100)");
    Motion(0, 0);
    // OledPrint(1);
  } else if (green_count > red_count && green_count > yellow_count && green_count > DETECTION_THRESHOLD) {
    Serial.println("KEPUTUSAN: HIJAU -> Maju Penuh (PWM 255)");
    Motion(255, 0);
    digitalWrite(LED_PIN, HIGH);
    // OledPrint(0);
  } else {
    Serial.println("KEPUTUSAN: Tidak ada warna dominan, berhenti.");
    Motion(0, 0);
    digitalWrite(LED_PIN, LOW);
    // OledPrint(9); // asal aja xixixi programmer males
  }
}
void HSV_callibration() {
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) { return; }

  // Tentukan koordinat piksel tengah
  int centerX = fb->width / 2;
  int centerY = fb->height / 2;

  // Dapatkan warna dari piksel tengah
  int index = (centerY * fb->width + centerX) * 2;
  uint16_t color = (fb->buf[index] << 8) | fb->buf[index + 1];

  // Konversi ke RGB888 dan HSV
  uint8_t r = (color >> 11) & 0x1F;
  uint8_t g = (color >> 5) & 0x3F;
  uint8_t b = color & 0x1F;
  r <<= 3;
  g <<= 2;
  b <<= 3;
  float h, s, v;
  rgb2hsv(r, g, b, h, s, v);

  esp_camera_fb_return(fb);

  // Cetak nilai HSV dari piksel tengah secara terus-menerus
  Serial.print("H: ");
  Serial.print(h, 1);  // 1 angka di belakang koma
  Serial.print("\t | S: ");
  Serial.print(s, 2);
  Serial.print("\t | V: ");
  Serial.println(v, 2);

  delay(100);  // Jeda singkat agar tidak terlalu cepat
}
