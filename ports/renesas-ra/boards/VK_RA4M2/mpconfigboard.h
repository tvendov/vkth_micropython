// MCU config
#define MICROPY_HW_BOARD_NAME       "VK_RA4M2"
#define MICROPY_HW_MCU_NAME         "RA4M2"
#define MICROPY_HW_MCU_SYSCLK       100000000  // ICLK: XTAL 16MHz /2 *25 /2 = 100MHz (PLL=200MHz)
#define MICROPY_HW_MCU_PCLK         50000000   // PCLKB: PLL 200MHz /4 = 50MHz

// Stage G direct-C-path compile-time gates (r16 design В§5).
// Default OFF вЂ” preserves r14 scheduler-trampoline behaviour bit-for-bit.
// Override via CFLAGS_EXTRA=-DMICROPY_HW_LORA_DIRECT_C_PATH=1 for HIL bring-up.
// Sub-gates collapse to the master switch in G.1; G.2/G.3 may set them
// independently for bisection.
#ifndef MICROPY_HW_LORA_DIRECT_C_PATH
#define MICROPY_HW_LORA_DIRECT_C_PATH         (0)
#endif
#ifndef MICROPY_HW_LORA_DIRECT_C_PATH_RX1
#define MICROPY_HW_LORA_DIRECT_C_PATH_RX1     (MICROPY_HW_LORA_DIRECT_C_PATH)
#endif
#ifndef MICROPY_HW_LORA_DIRECT_C_PATH_RX2
#define MICROPY_HW_LORA_DIRECT_C_PATH_RX2     (MICROPY_HW_LORA_DIRECT_C_PATH)
#endif
#ifndef MICROPY_HW_LORA_DIRECT_C_PATH_DIO1
#define MICROPY_HW_LORA_DIRECT_C_PATH_DIO1    (MICROPY_HW_LORA_DIRECT_C_PATH)
#endif

// LoRaWAN receive timing uses the active AGT backend.

// On the LoRaWAN renesas flavour the vendor timer-board.c owns AGT4 and
// AGT5 (free-run cycle-end + sub-second compare-A alarm). Reject Python
// machine.Timer() attempts on those channels so a user cannot half-open
// them and confuse the LoRaWAN state machine. Bit N set => AGT channel N
// reserved. See ports/renesas-ra/ra/ra_timer.c ra_agt_timer_reserve().
#if defined(MICROPY_HW_LORA_STACK_RENESAS) && (MICROPY_HW_LORA_STACK_RENESAS == 1)
#define MICROPY_HW_AGT_RESERVED_MASK (0x30U)  /* bit 4 = AGT4, bit 5 = AGT5 */
#endif

// module config
// #define MICROPY_CONFIG_ROM_LEVEL (MICROPY_CONFIG_ROM_LEVEL_BASIC_FEATURES)
// #define MICROPY_ENABLE_FINALISER    (1)

#define MICROPY_EMIT_THUMB          (1)
#define MICROPY_EMIT_INLINE_THUMB   (1)
#define MICROPY_PY_BUILTINS_COMPLEX (1)
// AES Р·Р° LoRaWAN MIC (CMAC) Рё payload encryption (CTR).
// MICROPY_PY_CRYPTOLIB / _CTR / MICROPY_SSL_AXTLS СЃРµ РїРѕРґР°РІР°С‚ РѕС‚ Makefile (-D)
// РїРѕРґ РµРґРёРЅРЅРёСЏ РїСЂРµРІРєР»СЋС‡РІР°С‚РµР» MICROPY_HW_ENABLE_LORA РІ mpconfigboard.mk.
#define MICROPY_PY_GENERATOR_PEND_THROW (1)
#define MICROPY_PY_MATH             (1)
#define MICROPY_PY_HEAPQ            (1)
#define MICROPY_PY_THREAD           (0) // disable ARM_THUMB_FP using vldr due to RA has single float only
#define MICROPY_HW_MAX_TIMER        (6)
#define MICROPY_HW_MACHINE_TIMER_HARDWARE (1)

// peripheral config
#define MICROPY_HW_ENABLE_RNG       (1)     // SCE9 hardware RNG + AES (LoRaWAN)
#define MICROPY_HW_ENABLE_RTC       (1)
#ifndef MICROPY_HW_RTC_SOURCE
#define MICROPY_HW_RTC_SOURCE       (1)     // Cold boot uses LOCO; external SOSC is selected at runtime.
#endif
// One image supports both physical variants; this is capability, not detection.
#define MICROPY_HW_RTC_OPTIONAL_SUBCLOCK (1)
#ifndef MICROPY_HW_SUBCLK_POPULATED
#define MICROPY_HW_SUBCLK_POPULATED (0)
#endif
#define MICROPY_HW_ENABLE_ADC       (1)
#ifndef MICROPY_HW_ENABLE_DAC
#define MICROPY_HW_ENABLE_DAC       (1)
#endif
#ifndef MICROPY_HW_ENABLE_TOUCHPAD
#define MICROPY_HW_ENABLE_TOUCHPAD  (1)
#endif
// MICROPY_HW_ENABLE_DSP СЃРµ РґРµС„РёРЅРёСЂР° РѕС‚ Makefile (-D) РЅР° Р±Р°Р·Р°
// MICROPY_HW_ENABLE_DSP РІ mpconfigboard.mk. MРїСЂРµ-РґРµС„РёРЅРёСЂР°Р№ С‚СѓРє вЂ” РµРґРёРЅРµРЅ РїСЂРµРІРєР»СЋС‡РІР°С‚РµР».
#define MICROPY_HW_HAS_FLASH        (1)
#define MICROPY_HW_ENABLE_USBDEV    (1)
#define MICROPY_HW_USB_CDC          (1)
#define MICROPY_HW_ENABLE_UART_REPL (0)
#define MICROPY_HW_ENABLE_INTERNAL_FLASH_STORAGE (1)

// UART
#define MICROPY_HW_UART2_TX         (pin_P302)
#define MICROPY_HW_UART2_RX         (pin_P301)

// UART
#define MICROPY_HW_UART0_TX         (pin_P411) // REPL
#define MICROPY_HW_UART0_RX         (pin_P410) // REPL
// #define MICROPY_HW_UART0_CTS      (pin_P413) // NC
// #define MICROPY_HW_UART1_TX       (pin_P709) // Disable (read not work properly)
// #define MICROPY_HW_UART1_RX       (pin_P708) // Disable (read not work properly)
// #define MICROPY_HW_UART1_CTS      (pin_P711) // Disable (read not work properly)
// #define MICROPY_HW_UART2_TX       (pin_P302) // Disable
// #define MICROPY_HW_UART2_RX       (pin_P301) // Disable
// #define MICROPY_HW_UART2_CTS      (pin_P203) // NC
// #define MICROPY_HW_UART3_TX       (pin_P310) // Disable
// #define MICROPY_HW_UART3_RX       (pin_P309) // Disable
// #define MICROPY_HW_UART3_CTS      (pin_P312) // Disable
#define MICROPY_HW_UART4_TX         (pin_P205) // BLE DA14531 (board-wired, not user-available)
#define MICROPY_HW_UART4_RX         (pin_P206) // BLE DA14531 (board-wired, not user-available)
#define MICROPY_HW_UART4_RTS        (pin_P401) // BLE DA14531 RTS / shares pin with I2C0 SDA and UART7 TX
#define MICROPY_HW_UART4_CTS        (pin_P402) // BLE DA14531 CTS / shares pin with UART7 RX
// #define MICROPY_HW_UART5_TX       (pin_P501) // Disable
// #define MICROPY_HW_UART5_RX       (pin_P502) // Disable
// #define MICROPY_HW_UART5_CTS      (pin_P504) // Disable
// #define MICROPY_HW_UART6_TX       (pin_P506) // Disable (read not work properly)
// #define MICROPY_HW_UART6_RX       (pin_P505) // Disable (read not work properly)
// #define MICROPY_HW_UART6_CTS      (pin_P503) // Disable (read not work properly)
#define MICROPY_HW_UART7_TX         (pin_P401) // PMOD B
#define MICROPY_HW_UART7_RX         (pin_P402) // PMOD B
#define MICROPY_HW_UART7_CTS        (pin_P403) // PMOD B
// #define MICROPY_HW_UART8_TX       (pin_P105) // Disable (conflict with USER SW1)
// #define MICROPY_HW_UART8_RX       (pin_P104)
#define MICROPY_HW_UART9_TX         (pin_P602)
#define MICROPY_HW_UART9_RX         (pin_P601)
#define MICROPY_HW_UART9_CTS        (pin_P603)
// #define MICROPY_HW_UART_REPL        HW_UART_0
// #define MICROPY_HW_UART_REPL_BAUD   115200

// I2C
#define MICROPY_HW_I2C0_SCL         (pin_P400)
#define MICROPY_HW_I2C0_SDA         (pin_P401)

// I2C1 вЂ” shares P205/P206 with UART4 and BLE DA14531 (cannot use both at once)
// RA4M2 datasheet Table 19.23: P205=SCL1_B, P206=SDA1_B, PSEL=00111b
#define MICROPY_HW_I2C1_SCL         (pin_P205)
#define MICROPY_HW_I2C1_SDA         (pin_P206)

// SCI2 Simple IIC. Shares SCI2 and these pins with UART2.
#define MICROPY_HW_SCI_I2C2_SCL     (pin_P301)
#define MICROPY_HW_SCI_I2C2_SDA     (pin_P302)

// SCI0 Simple IIC on P100 (SCL) / P101 (SDA) — the I2C header of NANO and FEMTO.
// On RA4M2 these pins have NO RIIC function, so this is their only hardware I2C.
// Its bus number 0 is hidden by RIIC0: it is selected by its pins, with any id:
//   I2C(1, scl=Pin("P100"), sda=Pin("P101"))
#define MICROPY_HW_SCI_I2C0_SCL     (pin_P100)
#define MICROPY_HW_SCI_I2C0_SDA     (pin_P101)

// SCI9 Simple IIC on P110 (SCL = RXD9) / P109 (SDA = TXD9): I2C(9).
// Shares SCI9 with UART9 and SPI3, and the pins with SPI1 (MOSI P109, MISO P110).
// P109 is TDO/SWO and is an output right after reset.
#define MICROPY_HW_SCI_I2C9_SCL     (pin_P110)
#define MICROPY_HW_SCI_I2C9_SDA     (pin_P109)

// I2CTarget: IIC0 and IIC1 interrupt vectors are registered (IRQ 32-39).
#define MICROPY_PY_MACHINE_I2C_TARGET_MAX   (2)

// P100/P101 are NOT RIIC pins on RA4M2 (neither IIC0 nor IIC1): hardware I2C
// there is SCI0 simple IIC, see MICROPY_HW_SCI_I2C0_SCL above.

// SPI
#define MICROPY_HW_SPI0_SSL         (pin_P103)
#define MICROPY_HW_SPI0_RSPCK       (pin_P102)
#define MICROPY_HW_SPI0_MISO        (pin_P100)
#define MICROPY_HW_SPI0_MOSI        (pin_P101)

// SPI1
// Notes:
// - We intentionally use the SPI1 "B" pin set that exists in this board's pins.csv:
//     MOSI=P109, MISO=P110, SCK=P111
// - We avoid P205/P206 here because CTSU uses them as TS01/TS02 touch inputs.
// - CS/SSL must be one of the RA SSL-capable pins (see ports/renesas-ra/ra/ra_spi.c ssl_pins[]).
#define MICROPY_HW_SPI1_SSL         (pin_P108)
#define MICROPY_HW_SPI1_RSPCK       (pin_P111)
#define MICROPY_HW_SPI1_MISO        (pin_P110)
#define MICROPY_HW_SPI1_MOSI        (pin_P109)

// SPI2 via SCI2 simple SPI.
// Notes:
// - This is a separate backend from the dedicated SPI/RSPI peripheral.
// - Current port support is master-only, 8-bit, blocking.
// - SCI2 shares the hardware block with UART(2), so they cannot be used at the same time.
#define MICROPY_HW_SPI2_SCK         (pin_P111)
#define MICROPY_HW_SPI2_MOSI        (pin_P112)
#define MICROPY_HW_SPI2_MISO        (pin_P113)
#define MICROPY_HW_SPI2_SCI_CH      (2)
#define MICROPY_HW_SPI2_SCI_AF      AF_SCI1   // SCI2 PSEL=00100b on these pins

// SPI3 via SCI9 simple SPI (RA4M2 datasheet Table 19.18, PSEL=00101b).
// Notes:
// - Master-only, 8-bit, blocking вЂ” same backend as SPI2.
// - Shares the SCI9 hardware block with UART9 (mutual exclusion via SCI owner).
// - Pins overlap with SPI1 (RSPI1) on P109/P110/P111. Cannot use SPI1 and SPI3
//   simultaneously; deinit one before constructing the other.
#define MICROPY_HW_SPI3_SCK         (pin_P111)  // SCK9
#define MICROPY_HW_SPI3_MOSI        (pin_P109)  // TXD9/MOSI9
#define MICROPY_HW_SPI3_MISO        (pin_P110)  // RXD9/MISO9
#define MICROPY_HW_SPI3_SCI_CH      (9)
#define MICROPY_HW_SPI3_SCI_AF      AF_SCI2    // SCI9 PSEL=00101b

// WS2812 over SCI TX-only.
// Notes:
// - P112 is the default data output for WS2812(...), but any valid SCI TX/MOSI pin can be selected at runtime.
// - This intentionally does not use the external SCK/MISO pins.
// - Channel ownership is enforced, so WS2812 cannot share a given SCI block with UART/SPI at the same time.
#define MICROPY_HW_WS2812_SCI_CH    (2)
#define MICROPY_HW_WS2812_DATA      (pin_P112)

// DAC
// RA4M2 DAC output pins.
// Note: this port exposes DA0 and DA1 when enabled.
#define MICROPY_HW_DAC0             (pin_P014)
#define MICROPY_HW_DAC1             (pin_P015)

// Quadrature Encoder (GPT Phase Counting)
// Uses GPT4: P302=GTIOC4A (encoder A), P301=GTIOC4B (encoder B)
// Board-edge pins. Note: shares pins with UART2 вЂ” do not use both simultaneously.
#define MICROPY_HW_ENCODER_A        (pin_P302) // GTIOC4A
#define MICROPY_HW_ENCODER_B        (pin_P301) // GTIOC4B

// PWM (GPT)
// RA4M2 has GPT0-7 (GPT0-3: 32-bit, GPT4-7: 16-bit).
// Pins and signals follow the RA4M2 User's Manual R01UH0892EJ0150 rev 1.50, Tables 19.6-19.11 (PSEL 00011b).
// P106/P107 (NANO D6/D7) have NO GPT output on RA4M2 (AGTOB0/AGTOA0 only); P409, P410, P411 have no GTIOC.
// One GTIOC output drives one pin at a time: PWM on the second pin (_ALT) fails while the first one runs.
// GPT0: no PWM pin on the boards (GTIOC0A: P213=XTAL, P300=SWCLK, P415; GTIOC0B: P212=EXTAL, P108=SWDIO, P414).
#define MICROPY_HW_PWM_1A           (pin_P105) // GTIOC1A
#define MICROPY_HW_PWM_1B           (pin_P104) // GTIOC1B
#define MICROPY_HW_PWM_1A_ALT       (pin_P109) // GTIOC1A (SPI1 MOSI when SPI(1) is used)
#define MICROPY_HW_PWM_1B_ALT       (pin_P110) // GTIOC1B (SPI1 MISO when SPI(1) is used)
#define MICROPY_HW_PWM_2A           (pin_P103) // GTIOC2A (SPI0 SSL when SPI(0) is used)
#define MICROPY_HW_PWM_2B           (pin_P102) // GTIOC2B (SPI0 RSPCK when SPI(0) is used)
#define MICROPY_HW_PWM_2A_ALT       (pin_P113) // GTIOC2A
#define MICROPY_HW_PWM_2B_ALT       (pin_P114) // GTIOC2B
#define MICROPY_HW_PWM_3A           (pin_P111) // GTIOC3A (SPI1 RSPCK when SPI(1) is used; P403=UART7)
#define MICROPY_HW_PWM_3B           (pin_P112) // GTIOC3B
// GPT4 (P302/P301) is also the quadrature encoder: PWM on GPT4 and machine.Encoder exclude each other.
#define MICROPY_HW_PWM_4A           (pin_P115) // GTIOC4A (P205=UART4/BLE)
#define MICROPY_HW_PWM_4B           (pin_P608) // GTIOC4B
#define MICROPY_HW_PWM_4A_ALT       (pin_P302) // GTIOC4A (encoder A, UART2 TX, I2C(2) SDA)
#define MICROPY_HW_PWM_4B_ALT       (pin_P301) // GTIOC4B (encoder B, UART2 RX, I2C(2) SCL)
#define MICROPY_HW_PWM_5A           (pin_P101) // GTIOC5A (SCI0 I2C SDA when that bus is used)
#define MICROPY_HW_PWM_5B           (pin_P100) // GTIOC5B (SCI0 I2C SCL when that bus is used)
// GPT6A: no conflict-free pin (P400=SW1/I2C0, P407=USB_VBUS, P601=UART9)
#define MICROPY_HW_PWM_6B           (pin_P600) // GTIOC6B (P401=I2C0/UART4 RTS; P408 is GTIOC6B too, not defined here)
#define MICROPY_HW_PWM_7A           (pin_P304) // GTIOC7A (P603=UART9)
#define MICROPY_HW_PWM_7B           (pin_P303) // GTIOC7B (P602=UART9)

// Switch
#define MICROPY_HW_HAS_SWITCH       (1)
#define MICROPY_HW_USRSW_PIN        (pin_P400)
#define MICROPY_HW_USRSW_PULL       (MP_HAL_PIN_PULL_UP)
#define MICROPY_HW_USRSW_EXTI_MODE  (MP_HAL_PIN_TRIGGER_FALLING)
#define MICROPY_HW_USRSW_PRESSED    (0)

// LEDs
#define MICROPY_HW_LED1             (pin_P204)
#define MICROPY_HW_LED_ON(pin)      mp_hal_pin_low(pin)
#define MICROPY_HW_LED_OFF(pin)     mp_hal_pin_high(pin)
#define MICROPY_HW_LED_TOGGLE(pin)  mp_hal_pin_toggle(pin)
