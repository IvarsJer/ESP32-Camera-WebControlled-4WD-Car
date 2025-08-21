#include <WiFi.h>
#include "esp_camera.h"
#include "camera_pins.h"
#include "esp_http_server.h"
#include "app_httpd.h"
extern int gpLed;



// ===== CONFIGURE WIFI =====
const char* ssid = "WiFi Name";
const char* password = "Password";

// ===== MOTOR AND LIGHT PINS =====
const int motorPin1 = 12;
const int motorPin2 = 13;
const int motorPin3 = 14;
const int motorPin4 = 15;
const int lightPin  = 4;  // Built-in flash LED

bool lightState = false;


// ===== CAMERA INIT =====
void initCamera() {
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
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_QVGA;
  config.jpeg_quality = 12;
  config.fb_count = 1;

  esp_camera_init(&config);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("🚗 Booting...");

  // WiFi
  Serial.println("📡 Connecting to Wi-Fi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("✅ Connected! IP address: ");
  Serial.println(WiFi.localIP());

  // Camera and robot init
  Serial.println("📷 Initializing camera...");
  initCamera();
  Serial.println("✅ Camera initialized.");

  robot_setup(); // optional: needed if using PWM motor control

  Serial.println("🌐 Starting camera server...");
  startCameraServer();
  Serial.println("✅ Web server ready.");
}



void loop() {
  // Nothing here
}
