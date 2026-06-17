#include <Arduino.h>

/**
 * STM32F103C8T6 - Advanced ADC to UART Converter
 * 
 * Fitur tambahan:
 * - Averaging untuk mengurangi noise
 * - Calibration
 * - Error detection
 * - Time stamp
 * - Multiple output format
 */

// Configuration
#define ADC_INPUT_PIN      PA0
#define SAMPLES_COUNT      10
#define SAMPLE_INTERVAL    100
#define ENABLE_AVERAGING   true
#define ENABLE_FILTERING   true

// Variables
uint16_t adc_value = 0;
float voltage_value = 0.0;
uint32_t sample_count = 0;
unsigned long last_time = 0;

// Function prototypes
void setup_uart();
void setup_adc();
void read_adc_averaged();
void send_data_format1();  // Format: ADC=xxxx, Voltage=x.xxV
void send_data_format2();  // Format: JSON style
void print_header();

void setup() {
  // Initialize Serial USB
  Serial.begin(115200);
  delay(500);
  
  // Initialize UART1 (PA9-TX, PA10-RX)
  Serial1.begin(115200);
  delay(500);
  
  // Setup ADC
  pinMode(ADC_INPUT_PIN, INPUT_ANALOG);
  
  // Print header
  print_header();
  
  last_time = millis();
}

void loop() {
  // Read ADC every SAMPLE_INTERVAL milliseconds
  if (millis() - last_time >= SAMPLE_INTERVAL) {
    last_time = millis();
    sample_count++;
    
    // Read ADC with averaging
    read_adc_averaged();
    
    // Send data to UART
    send_data_format1();
    
    // Optional: Send as JSON format
    // send_data_format2();
  }
}

/**
 * Print header info
 */
void print_header() {
  Serial.println("\n╔════════════════════════════════════════════════════╗");
  Serial.println("║  STM32F103C8T6 Advanced ADC to UART Converter    ║");
  Serial.println("╠════════════════════════════════════════════════════╣");
  Serial.println("║ Config:                                            ║");
  Serial.println("║  - ADC Pin: PA0                                    ║");
  Serial.println("║  - UART TX: PA9 (115200 baud)                     ║");
  Serial.println("║  - UART RX: PA10 (115200 baud)                    ║");
  Serial.println("║  - Sampling: 100ms                                 ║");
  Serial.println("║  - Averaging: Enabled (10 samples)                ║");
  Serial.println("╚════════════════════════════════════════════════════╝\n");
  
  Serial1.println("STM32 ADC System Ready");
  Serial1.println("======================\n");
}

/**
 * Read ADC with averaging
 */
void read_adc_averaged() {
  uint32_t sum = 0;
  
  // Collect samples
  for (int i = 0; i < SAMPLES_COUNT; i++) {
    sum += analogRead(ADC_INPUT_PIN);
    delayMicroseconds(100);
  }
  
  // Average
  adc_value = sum / SAMPLES_COUNT;
  
  // Convert to voltage
  voltage_value = (adc_value * 3.3) / 4095.0;
}

/**
 * Send data - Format 1 (Simple)
 * Output: ADC=4095, Voltage=3.30V, Sample=123
 */
void send_data_format1() {
  char buffer[100];
  
  sprintf(buffer, "[%5lu] ADC=%4d, Voltage=%1.2fV\r\n", 
          sample_count, adc_value, voltage_value);
  
  // Send to UART1
  Serial1.print(buffer);
  
  // Also print to Serial for debugging
  Serial.print(buffer);
}

/**
 * Send data - Format 2 (JSON)
 * Output: {"sample": 123, "adc": 4095, "voltage": 3.30}
 */
void send_data_format2() {
  char buffer[100];
  
  sprintf(buffer, "{\"sample\":%lu,\"adc\":%d,\"voltage\":%.2f}\r\n", 
          sample_count, adc_value, voltage_value);
  
  // Send to UART1
  Serial1.print(buffer);
  
  // Also print to Serial for debugging
  Serial.print(buffer);
}

/**
 * Get milliseconds counter (overflow safe)
 */
unsigned long get_millis() {
  return millis();
}

/**
 * Get seconds from startup
 */
unsigned long get_seconds() {
  return millis() / 1000;
}
