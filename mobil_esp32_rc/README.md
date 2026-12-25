# ESP32 Wi-Fi RC Car (L298N)

Kontroler mobil RC berbasis **ESP32** dan driver motor **L298N** menggunakan web server lokal (Access Point Mode).

## Fitur
- Mode Wi-Fi Access Point (tidak butuh router/internet).
- Kontrol arah via browser HP (`192.168.4.1`).
- Fitur keamanan otomatis berhenti jika tidak ada perintah selama > 500 ms.

## Wiring Pin (ESP32 ke L298N)
| Pin L298N | Pin ESP32 | Keterangan |
| :--- | :--- | :--- |
| IN1 | GPIO 27 | Motor Kiri |
| IN2 | GPIO 26 | Motor Kiri |
| IN3 | GPIO 25 | Motor Kanan |
| IN4 | GPIO 33 | Motor Kanan |
| GND | GND | Wajib terhubung |

> Pastikan *jumper* **ENA** dan **ENB** pada L298N tetap terpasang.

## Cara Penggunaan
1. Buka `mobil_esp32_rc/mobil_esp32_rc.ino` di **Arduino IDE**.
2. Pilih board **ESP32 Dev Module**, lalu *upload*.
3. Sambungkan HP ke Wi-Fi:
   - **SSID:** `ESP32-CAR`
   - **Password:** `12345678`
4. Buka browser dan akses **`192.168.4.1`**.
