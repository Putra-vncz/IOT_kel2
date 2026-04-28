
# ESP32 Light Monitor: LDR, OLED, Buzzer, LED

## Deskripsi Proyek
Proyek ini memonitor intensitas cahaya menggunakan sensor LDR pada ESP32. Jika cahaya sangat terang (nilai LDR rendah), maka LED kuning dan buzzer akan aktif. Jika cahaya redup (nilai LDR tinggi), LED dan buzzer akan mati. Nilai cahaya dan status ditampilkan di OLED.

## Komponen
- ESP32 Dev Board
- LDR (Light Dependent Resistor)
- Resistor 10kΩ (untuk voltage divider LDR)
- OLED 0.96" I2C SSD1306
- Buzzer aktif (2 pin)
- LED kuning
- Resistor 220–330Ω (untuk LED)
- Breadboard & kabel jumper

## Jalur Pin ESP32
| Komponen | Pin ESP32 | Jalur |
|----------|-----------|-------|
| LDR      | GPIO 15   | Salah satu kaki LDR ke 3.3V, kaki lain ke GPIO 15, lalu dari kaki yang sama ke GND lewat resistor 10kΩ |
| OLED SDA | GPIO 21   | |
| OLED SCL | GPIO 22   | |
| Buzzer   | GPIO 4    | Kaki (+) buzzer ke 3.3V, kaki (–) ke GPIO 4 |
| LED      | GPIO 14   | Anoda (+) LED ke 3.3V, katoda (–) ke GPIO 14 lewat resistor 220–330Ω |

## Cara Kerja
- LDR membaca intensitas cahaya, semakin terang nilai ADC semakin kecil.
- Jika nilai LDR < 2000 (disorot cahaya terang):
  - LED kuning menyala
  - Buzzer aktif
- Jika nilai LDR >= 2000 (cahaya redup):
  - LED dan buzzer mati
- OLED menampilkan nilai cahaya dan status buzzer.

## Langkah Pengujian
1. Upload kode di `src/main.cpp` ke ESP32.
2. Hubungkan semua komponen sesuai tabel pin di atas.
3. Nyalakan ESP32, amati OLED, LED, dan buzzer.
4. Sorot LDR dengan cahaya terang (misal senter), LED dan buzzer akan ON.
5. Tutupi LDR, LED dan buzzer akan OFF.

## Troubleshooting
- LED redup: pastikan resistor 220–330Ω, wiring benar, dan gunakan anoda ke 3.3V, katoda ke GPIO 14.
- Buzzer pelan: ini batasan arus GPIO ESP32, suara maksimal butuh transistor driver.
- OLED tidak tampil: cek wiring SDA/SCL dan alamat I2C (0x3C/0x3D).

## Catatan Penting
- Jangan sambungkan 5V langsung ke pin GPIO ESP32.
- Untuk suara buzzer/terang LED maksimal, gunakan transistor driver jika tersedia.

## Kode Lengkap
Lihat file `src/main.cpp` untuk kode terbaru.