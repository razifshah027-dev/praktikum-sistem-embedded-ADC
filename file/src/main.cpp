#include <Arduino.h>
#include <HardwareSerial.h>

// LED PIN
#define LED_PIN PC13  // Built-in LED on Blue Pill

// UART Configuration
// PA9 = TX, PA10 = RX (Serial1)
// Baud rate = 115200

// ADC Configuration
// PA0 = ADC Channel 0 (ADC input)
// ADC resolution = 12-bit
// ADC sampling rate = setiap 100mS

// Variables
uint16_t adc_value = 0;
float voltage_value = 0.0;
unsigned long last_time = 0;
unsigned long last_led_time = 0;
unsigned long interval = 100; // 100 mili-detik untuk ADC
unsigned long led_interval = 1000; // 1 detik untuk LED blink

// Function prototypes
void setup_led();
void setup_uart();
void setup_adc();
void read_adc();
void send_to_uart();
void blink_led();

void setup() {
  // Initialize Serial untuk debugging (USB, 115200 baud)
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n=====================================");
  Serial.println("STM32F103C8T6 - ADC to UART Converter");
  Serial.println("USB-TTL Mode (PA9-PA10)");
  Serial.println("=====================================");
  
  // Setup LED untuk debugging
  setup_led();
  
  // Setup UART1 (PA9-PA10)
  setup_uart();
  
  // Setup ADC
  setup_adc();
  
  Serial.println("\n=== TROUBLESHOOTING GUIDE ===");
  Serial.println("Wiring:");
  Serial.println("  STM32 PA9  (TX) --> USB-TTL RX");
  Serial.println("  STM32 PA10 (RX) --> USB-TTL TX");
  Serial.println("  STM32 GND  --> USB-TTL GND");
  Serial.println("Baud Rate: 115200");
  Serial.println("==============================\n");
  
  Serial.println("Setup completed!");
  Serial.println("LED blinking every 1 second - program is running");
  Serial.println("Data being sent to USB-TTL on PA9-PA10...\n");
}

void loop() {
  // Blink LED setiap 1 detik
  blink_led();
  
  // Baca ADC setiap interval
  if (millis() - last_time >= interval) {
    last_time = millis();
    
    // Baca nilai ADC
    read_adc();
    
    // Kirim data ke UART1 dan Serial
    send_to_uart();
    
    // Small delay untuk stabilitas transmisi
    delay(1);
  }
}

/**
 * Setup LED
 * PC13 sebagai output untuk LED built-in
 */
void setup_led() {
  pinMode(LED_PIN, OUTPUT);
  // LED aktif LOW (menyala ketika LOW)
  digitalWrite(LED_PIN, HIGH);
  
  Serial.println("LED initialized (PC13)");
}

/**
 * Blink LED setiap 1 detik
 */
void blink_led() {
  if (millis() - last_led_time >= led_interval) {
    last_led_time = millis();
    
    // Toggle LED
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
  }
}

/**
 * Setup UART1 (PA9 = TX, PA10 = RX)
 * Baud rate: 115200
 */
void setup_uart() {
  // Serial1 menggunakan PA9 (TX) dan PA10 (RX)
  Serial1.begin(115200);
  delay(500);
  
  Serial.println("UART1 initialized (PA9-TX, PA10-RX, 115200 baud)");
  
  // Send test message ke UART1
  Serial1.println("=== UART1 CONNECTED ===");
  Serial1.println("STM32F103C8T6 ADC to UART");
  Serial1.println("Data format: ADC=value, Voltage=x.xxV");
  Serial1.println("=======================");
  Serial1.flush();
  delay(100);
}

/**
 * Setup ADC
 * PA0 sebagai input ADC
 * Resolusi 12-bit (0-4095)
 * Referensi voltase 3.3V
 */
void setup_adc() {
  // PA0 sebagai input analog
  pinMode(PA0, INPUT_ANALOG);
  
  Serial.println("ADC initialized (PA0, 12-bit)");
  Serial.println("");
}

/**
 * Baca nilai dari ADC
 */
void read_adc() {
  // Baca analog dari PA0
  adc_value = analogRead(PA0);
  
  // Konversi ke voltage (referensi 3.3V, 12-bit = 4095)
  voltage_value = (adc_value * 3.3) / 4095.0;
}

/**
 * Kirim data ADC ke UART1 (PA9-PA10 via USB-TTL)
 * Format: ADC_VALUE,VOLTAGE_VALUE
 */
void send_to_uart() {
  // Buffer untuk pesan
  char buffer[64];
  
  // Format data sebagai: ADC=4095,Voltage=3.30V
  sprintf(buffer, "ADC=%d, Voltage=%.2fV\r\n", adc_value, voltage_value);
  
  // Kirim ke UART1 (PA9-PA10 via USB-TTL)
  // Pastikan data terkirim dengan benar
  for (size_t i = 0; i < strlen(buffer); i++) {
    Serial1.write(buffer[i]);
  }
  Serial1.flush();  // Tunggu sampai semua data terkirim
  
  // Tampilkan juga di Serial (USB) untuk monitoring
  Serial.print(buffer);
}
