// herb-dryer 조정값 — 핀·하드웨어 한계는 pins.h, 여기는 펌웨어가 고를 수 있는 값만.
// [가정] = 근거 없이 정한 값. 옆에 "정할 방법"을 적고, 벤치·실측으로 정하면 [가정]을 지우고 근거를 쓴다.
// M0에서는 뼈대만: 아직 코드에서 쓰지 않는 값도 이름과 자리를 먼저 정해 둔다.
#pragma once
#include <stdint.h>
#include "pins.h"

constexpr const char *FW_VERSION = "0.0.1-m0";

// ============================================================================
// LEDC (Arduino-ESP32 코어 2.0.17: ledcSetup / ledcAttachPin / ledcWrite(ch, …))
// 채널 2개가 타이머 하나를 공유한다 (ch0·1 = 타이머0, ch2·3 = 타이머1, ch4·5 = 타이머2).
// 주파수가 다른 히터(100Hz)와 팬(25kHz)이 타이머를 같이 쓰지 않게 짝수 채널만 쓴다.
// ============================================================================
constexpr uint8_t LEDC_CH_HEATER   = 0;   // 타이머0, 100Hz
constexpr uint8_t LEDC_CH_FAN_CIRC = 2;   // 타이머1, 25kHz
constexpr uint8_t LEDC_CH_FAN_IN   = 4;   // 타이머2, 25kHz
constexpr uint8_t LEDC_BITS        = 10;  // 0~1023. 25kHz에서 최대 11비트(80MHz/25kHz=3200)라 10비트로 통일
constexpr uint32_t LEDC_MAX        = (1u << LEDC_BITS) - 1;

// ============================================================================
// 히터 (M3에서 사용. 인터록 표 확인 뒤 값 확정)
// ============================================================================
constexpr int      HEATER_SOFTSTART_FROM_PCT = 10;    // 12/1 결정: 0에서 켤 때 10%부터
constexpr uint32_t HEATER_RAMP_MS            = 3000;  // [가정] 10% → 목표까지. PTC 냉간 돌입 전류 시험 뒤 조정
constexpr int      HEATER_HIGH_PCT           = 50;    // [가정] 이 이상이면 순환팬 80~100%

// ============================================================================
// 안전 (M3). 히터가 꺼지는 조건 표와 같은 값이어야 한다.
// ============================================================================
constexpr int      FAN_CIRC_MIN_RPM   = 1000;   // 이 미만이면 히터 즉시 OFF (12/10 요구)
constexpr uint32_t FAN_SPINUP_GRACE_MS = 5000;  // [가정] 팬 기동 유예. 기동 rpm 로그로 정함
constexpr uint8_t  TACH_PULSES_PER_REV = 2;     // 4핀 팬 일반 규격. [가정] 팬 데이터시트로 확인
constexpr uint32_t TACH_MIN_PULSE_US  = 2000;   // [가정] 이보다 짧은 간격의 엣지는 바운스로 버림
                                                // (60mm 팬 6000rpm이어도 펄스 간격 5ms). 펄스 분포 시험으로 정함
constexpr uint32_t TACH_WINDOW_MS     = 1000;   // rpm 계산 창
constexpr uint8_t  SENSOR_FAIL_LIMIT  = 3;      // [가정] 연속 읽기 실패 이 횟수면 오류 래치
constexpr uint32_t SENSOR_STALE_MS    = 5000;   // [가정] 새 값이 이 시간 동안 없으면 실패로 봄
constexpr float    PLENUM_CHAMBER_WARN_C = 10.0f;  // 플레넘−챔버 차가 넘으면 경고(로그·LCD)만
constexpr uint32_t WDT_TIMEOUT_S      = 5;      // [가정] 태스크 워치독. 루프 최장 시간 측정 뒤 조정

// ============================================================================
// 온도 제어 (M4)
// ============================================================================
constexpr float    TARGET_MIN_C     = 35.0f;
constexpr float    TARGET_MAX_C     = 45.0f;
constexpr float    TARGET_DEFAULT_C = 40.0f;  // [가정] 허브 종류별로 팀이 정함
constexpr float    PI_KP            = 8.0f;   // [가정] %/°C. 빈 상자 스텝 응답으로 조정
constexpr float    PI_KI            = 0.02f;  // [가정] %/(°C·s). 같은 시험
constexpr uint32_t CONTROL_PERIOD_MS = 1000;
constexpr float    PREHEAT_DONE_BAND_C = 2.0f;           // [가정] 목표−2°C 도달 = 예열 끝
constexpr uint32_t PREHEAT_TIMEOUT_MS  = 30UL * 60000;   // [가정] 넘으면 오류. 빈 상자 예열 시간 측정
constexpr int      FAN_CIRC_RUN_PCT    = 60;             // 운전 중 최소 (pins.h 주석 60~100%)
constexpr uint32_t COOLDOWN_MIN_MS     = 5UL * 60000;    // [가정] 식힘 최소 시간
constexpr float    COOLDOWN_PLENUM_C   = 35.0f;          // [가정] 플레넘이 이 아래로 오면 식힘 끝

// ============================================================================
// 환기 (M4) — SHT31 RH로 흡기팬 0~30%
// ============================================================================
constexpr float    RH_LOW            = 40.0f;   // 이 아래면 흡기 줄임
constexpr float    RH_HIGH           = 55.0f;   // 이 위면 흡기 늘림
constexpr int      INTAKE_STEP_PCT   = 5;       // [가정]
constexpr uint32_t INTAKE_ADJUST_MS  = 60000;   // [가정] 흡기 조정 간격
constexpr uint32_t VENT_SETTLE_MS    = 5UL * 60000;  // [가정] 환기 바꾼 뒤 "판단 제외" 시간
constexpr bool     INTAKE_USE_POWER_SWITCH = true;   // GPIO2 DFR0457 #3 사용. PWM 0%에서 멈춤이 확인되면 false

// ============================================================================
// 무게·향 측정 구간 (M4)
// ============================================================================
constexpr uint32_t WEIGH_INTERVAL_MS = 30UL * 60000;  // [가정]
constexpr uint32_t WEIGH_SETTLE_MS   = 12000;         // 히터·팬 끄고 기다림 (요구 10~15초)
constexpr uint8_t  WEIGH_SAMPLES     = 20;            // [가정] HX711 10SPS 기준 약 2초
constexpr uint32_t AROMA_INTERVAL_MS = 60UL * 60000;  // [가정]
constexpr uint32_t AROMA_WINDOW_MS   = 10UL * 60000;  // [가정]
constexpr bool     AROMA_INTAKE_OFF  = false;         // true = 흡기 끄고 누설만, false = 고정 PWM
constexpr int      AROMA_INTAKE_PCT  = 10;            // [가정] AROMA_INTAKE_OFF=false일 때
constexpr uint32_t BASELINE_MS       = 30UL * 60000;  // 빈 상자 기준값(BME688) 30분

// ============================================================================
// 종료 판단 (M6)
// ============================================================================
constexpr float    END_RATE_PCT_PER_H = 0.5f;  // [가정] 시작 무게 대비 %/h 이하면 "거의 안 마름"
constexpr uint8_t  END_CONFIRM_N      = 3;     // [가정] 연속 횟수

// ============================================================================
// 로그·UI (M5)
// ============================================================================
constexpr uint32_t LOG_PERIOD_MS   = 10000;    // [가정]
constexpr uint32_t SD_SPI_HZ       = 4000000;  // 12/10 벤치: 이 모듈 10MHz가 상한, 히터선 근처라 4MHz
constexpr uint8_t  LCD_ADDR_A      = 0x27;     // PCF8574
constexpr uint8_t  LCD_ADDR_B      = 0x3F;     // PCF8574A (0x27이 없으면 시도)
constexpr uint32_t BTN_DEBOUNCE_MS = 30;       // [가정]
constexpr uint32_t BTN_LONG_MS     = 1500;     // [가정] 길게 = 시작/정지·오류 확인

// ---- 컴파일 때 확인 -----------------------------------------------------------
static_assert(HEATER_SOFTSTART_FROM_PCT <= HEATER_MAX_DUTY_PCT, "소프트 스타트 시작값이 상한보다 큼");
static_assert(AROMA_INTAKE_PCT <= FAN_IN_MAX_DUTY_PCT, "향 측정 흡기가 흡기 상한보다 큼");
static_assert(TARGET_MAX_C < CHAMBER_MAX_C, "목표 온도가 챔버 절대 최대 이상");
static_assert(FAN_PWM_FREQ_HZ * LEDC_MAX < 80000000UL, "25kHz에서 LEDC 비트 수 초과");
