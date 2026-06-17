#ifndef CONFIG_H
#define CONFIG_H

/**
 * Pin Configuration untuk STM32F103C8T6
 */

// UART1 Configuration
#define UART1_TX_PIN  PA9    // Serial TX
#define UART1_RX_PIN  PA10   // Serial RX
#define UART_BAUD_RATE 115200

// ADC Configuration
#define ADC_INPUT_PIN  PA0   // ADC Input Channel
#define ADC_RESOLUTION 12    // 12-bit ADC (0-4095)
#define ADC_REF_VOLTAGE 3.3  // Reference voltage 3.3V

// Sampling Configuration
#define ADC_SAMPLE_INTERVAL 100  // 100 mili-detik
#define ADC_SAMPLES 10           // Jumlah samples untuk averaging

/**
 * Deskripsi Hardware:
 * 
 * STM32F103C8T6 (Blue Pill Board)
 * - 32-bit ARM Cortex-M3
 * - Max frequency: 72 MHz
 * - Flash: 64KB
 * - RAM: 20KB
 * 
 * Pin Mapping:
 * - PA0  : ADC Channel 0 input
 * - PA9  : UART1 TX
 * - PA10 : UART1 RX
 * - GND  : Ground
 * - 3.3V : Power supply 3.3V
 * 
 * Koneksi Eksternal:
 * - Sensor analog → PA0 (0-3.3V)
 * - Serial/UART receiver → PA9 (TX dari STM32)
 * - Serial/UART transmitter → PA10 (RX ke STM32)
 */

#endif
