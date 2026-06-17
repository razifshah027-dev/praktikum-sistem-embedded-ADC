# STM32F103C8T6 ADC to UART Converter

Program ini membaca nilai ADC dari pin PA0 dan mengirim data ke UART1 (PA9-PA10) dengan format yang mudah dibaca.

## Fitur Utama

- **ADC Reading**: Membaca nilai analog dari PA0 (0-4095 / 12-bit)
- **Voltage Conversion**: Konversi raw ADC value ke format voltase (0-3.3V)
- **UART Output**: Mengirim data ke UART1 (PA9-TX, PA10-RX)
- **Baud Rate**: 115200 bps
- **Sampling Period**: 100 mili-detik
- **Dual Output**: Data ditampilkan juga di Serial USB untuk monitoring

## Hardware Requirements

### STM32F103C8T6 (Blue Pill)
- 32-bit ARM Cortex-M3 Processor
- 72 MHz Clock Speed
- 64 KB Flash Memory
- 20 KB RAM

### Pin Configuration

| Pin | Function | Type |
|-----|----------|------|
| PA0 | ADC Input | Analog Input |
| PA9 | UART TX | Digital Output |
| PA10 | UART RX | Digital Input |
| GND | Ground | - |
| 3.3V | Power Supply | - |

## Software Requirements

- **PlatformIO** (extension untuk VSCode)
- **STM32 Platform** untuk PlatformIO
- **Arduino Framework** untuk STM32

## Setup & Installation

### 1. Install PlatformIO
- Buka VSCode
- Install extension "PlatformIO IDE"
- Restart VSCode

### 2. Clone/Copy Project
```bash
# Project sudah siap di folder ini
cd "5"
```

### 3. Build Project
```bash
# Di VSCode terminal, jalankan:
pio run
```

### 4. Upload Firmware
```bash
# Hubungkan STM32 ke komputer via ST-Link
pio run --target upload
```

Atau gunakan UI PlatformIO di VSCode (tombol upload di bawah)

### 5. Monitor Serial Output
```bash
# Monitor via Serial USB atau UART
pio device monitor --baud 115200
```

## Cara Kerja Program

### Inisialisasi (Setup)
1. Inisialisasi Serial USB (debugging)
2. Setup UART1 (PA9-PA10)
3. Setup ADC (PA0)

### Main Loop
1. Setiap 100ms:
   - Baca nilai ADC dari PA0
   - Konversi ke voltage (formula: voltage = (ADC_value * 3.3) / 4095)
   - Kirim ke UART1 dalam format: `ADC=xxxx, Voltage=x.xxV`
   - Tampilkan juga di Serial USB

### Output Format
```
ADC=0, Voltage=0.00V
ADC=1024, Voltage=0.82V
ADC=2048, Voltage=1.64V
ADC=3072, Voltage=2.46V
ADC=4095, Voltage=3.30V
```

## Koneksi Eksternal

### Sensor Analog ke STM32
```
┌─────────────┐
│   Sensor    │
│   Analog    │
└──────┬──────┘
       │ (0-3.3V)
       ├──────────→ PA0 (STM32)
```

### UART ke Device Eksternal
```
STM32F103C8T6          Device Eksternal
┌──────────────┐      ┌───────────────┐
│ PA9 (TX)     ├─────→│ RX            │
│ PA10 (RX)    │←─────│ TX            │
│ GND          ├─────→│ GND           │
└──────────────┘      └───────────────┘
```

## Modifikasi & Customization

### Mengubah Sampling Interval
Edit di `src/main.cpp`:
```cpp
unsigned long interval = 100; // Ubah ke nilai yang diinginkan (ms)
```

### Mengubah ADC Input Pin
Edit di `src/main.cpp` dan `include/config.h`:
```cpp
#define ADC_INPUT_PIN PA1  // atau pin ADC lainnya
```

### Mengubah UART Settings
Edit di `src/main.cpp`:
```cpp
Serial1.begin(115200); // Ubah baud rate jika diperlukan
```

### Averaging (Noise Reduction)
Untuk mengurangi noise, bisa menambahkan averaging:
```cpp
void read_adc() {
  uint32_t sum = 0;
  for(int i = 0; i < 10; i++) {
    sum += analogRead(PA0);
    delay(1);
  }
  adc_value = sum / 10;
  voltage_value = (adc_value * 3.3) / 4095.0;
}
```

## Troubleshooting

### Upload Gagal
1. Pastikan ST-Link terhubung dengan benar
2. Install CH340 driver jika menggunakan USB cable
3. Set `upload_protocol = serial` atau `stlink` di platformio.ini

### Data UART Tidak Terkirim
1. Periksa koneksi PA9 dan PA10
2. Pastikan GND terhubung dengan benar
3. Cek baud rate receiver (harus 115200)

### ADC Value Tidak Berubah
1. Pastikan sensor terhubung ke PA0
2. Periksa voltase input (harus 0-3.3V)
3. Jangan langsung hubungkan 5V ke PA0 (GPIO STM32 hanya voltase 3.3V!)

## Pin ADC yang Tersedia

STM32F103C8T6 memiliki ADC yang dapat digunakan pada pin:
- PA0 (ADC0)
- PA1 (ADC1)
- PA2 (ADC2)
- PA3 (ADC3)
- PA4 (ADC4)
- PA5 (ADC5)
- PA6 (ADC6)
- PA7 (ADC7)
- PB0 (ADC8)
- PB1 (ADC9)

## Schematic Reference

```
                STM32F103C8T6
              ┌──────────────┐
          GND │     PA0      │ ← Analog Input
              │     PA9 TX   │ → Serial TX
              │     PA10 RX  │ ← Serial RX
              │     3.3V     │ → Power Supply
          GND │     GND      │
              └──────────────┘
```

## Tips & Best Practices

1. **Decoupling Capacitor**: Tambahkan 100nF capacitor dekat pin 3.3V untuk stabilitas
2. **Pull-up Resistor**: Untuk UART RX, pastikan ada pull-up 4.7k Ω ke 3.3V
3. **Ground**: Hubungkan semua ground dengan benar
4. **Cable Length**: Jika cable UART panjang, gunakan shielded cable
5. **Nyquist Sampling**: Jika signal freqency tinggi, tingkatkan sampling rate

## Code Structure

```
project_root/
├── platformio.ini       # Konfigurasi project
├── src/
│   └── main.cpp        # Program utama
├── include/
│   └── config.h        # File header konfigurasi
├── .pio/               # Generated by PlatformIO
└── .gitignore          # Git ignore file
```

## License

Open Source - Bebas digunakan dan dimodifikasi

## Author

STM32 ADC to UART Converter - 2026
