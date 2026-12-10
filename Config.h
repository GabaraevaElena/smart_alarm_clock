#pragma once
#include <stdint.h>

struct ClockSettings {
 uint32_t magic=0x57534731;
 uint16_t minute=7*60+30;
 uint16_t angle=10; // Первый тест — 10°. После проверки поставьте 180° на сайте.
 uint16_t riseSeconds=900;
 uint16_t holdSeconds=60;
 uint8_t maxLight=180;
 bool enabled=false;
 bool reverse=false;
};

struct NetworkSettings {
 uint32_t magic=0x574e5431;
 char ssid[33]={0};
 char password[64]={0};
};

// Классический ESP32 с фотографии. Номера — GPIO, не порядковые номера ножек.
constexpr uint8_t DIR_PIN = 32;
constexpr uint8_t STEP_PIN = 33;
constexpr uint8_t CLK_PIN = 25;
constexpr uint8_t DIO_PIN = 26;
constexpr uint8_t SENSOR_PIN = 13;
constexpr uint8_t ADXL_SDA_PIN = 22;
constexpr uint8_t ADXL_SCL_PIN = 21;
constexpr uint8_t LED_PIN = 17; // Сигнал управления модулем света.
// 1 — один адресный WS2812B (DIN), 0 — модуль с активным высоким входом PWM/DIM.
#define LIGHT_IS_WS2812B 1

// A4988: VDD=3.3 В, но VMOT требует отдельного силового питания (например 9 В).
// ENABLE не подключён к ESP32 и кодом не управляется.
// Адаптер должен обеспечивать ENABLE=LOW, RESET=HIGH, SLEEP=HIGH.
constexpr int MOTOR_FULL_STEPS = 200; // 17HS4401: проверить маркировку мотора.
constexpr int MICROSTEPS = 1; // Первый пуск: MS1=MS2=MS3=OFF, полный шаг.
constexpr double GEAR_RATIO = 1.0; // Оборотов вала мотора на оборот рычага.
constexpr int MAX_STEP_RATE = 400; // Импульсов STEP в секунду.
constexpr int JOG_STEPS = MICROSTEPS; // Малое перемещение: 1 полный шаг вала.
constexpr uint32_t RETURN_SECONDS = 300;
constexpr uint8_t CLOCK_BRIGHTNESS = 4; // 0..7.
constexpr int MOSCOW_OFFSET_SECONDS = 3 * 3600;
constexpr int PANEL_MARKS = 8; // Метки на панели; не расчёт лунного календаря.

constexpr char AP_NAME[] = "WeggUp-Setup";
constexpr char AP_PASSWORD[] = "Morning2026"; // Можно заменить: 8..63 символа.
static_assert(DIR_PIN < 34 && STEP_PIN < 34 && LED_PIN < 34, "Output GPIO required");
static_assert(MICROSTEPS==1 || MICROSTEPS==2 || MICROSTEPS==4 || MICROSTEPS==8 || MICROSTEPS==16,
              "MICROSTEPS must match the A4988 switches");
static_assert(GEAR_RATIO > 0 && GEAR_RATIO <= 100, "Check transmission ratio");

inline int stepsForAngle(int degrees) {
  return (int)(MOTOR_FULL_STEPS * MICROSTEPS * GEAR_RATIO * degrees / 360.0 + 0.5);
}

constexpr uint8_t BUZZ_PIN=2; // BUZZER_PWM -> R2 -> затвор M1
