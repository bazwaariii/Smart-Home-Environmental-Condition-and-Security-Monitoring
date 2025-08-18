Smart Home Environmental & Security Monitoring (ESP32)
Proyek ini merupakan sistem Smart Home berbasis ESP32 yang digunakan untuk monitoring kondisi lingkungan dan keamanan rumah secara real-time. Sistem dilengkapi dengan berbagai sensor untuk mendeteksi kualitas udara, suhu, kelembaban, intensitas cahaya, dan pergerakan, serta memberikan respon melalui LED indikator dan buzzer.

🚀 Fitur Utama

1. Kualitas Udara (MQ-135):
- Mendeteksi tingkat polusi udara (CO₂ dan gas berbahaya).
- Indikasi menggunakan LED dan buzzer.
2. Deteksi Suhu & Kelembaban (DHT11):
- Membaca kondisi suhu (°C) dan kelembaban (%).
- Ditampilkan melalui Serial Monitor.
3. Sensor Cahaya (LDR):
- Mengatur nyala/mati LED berdasarkan intensitas cahaya.
4. Sensor Gerak (PIR HC-SR501):
- Mendeteksi pergerakan di sekitar rumah.
- Mengaktifkan LED dan buzzer sebagai alarm.
5. Buzzer Alarm:
- Memberikan peringatan bunyi untuk kondisi bahaya (udara buruk & gerakan).

🛠️ Hardware yang Dibutuhkan

- ESP32 Dev Board
- Sensor MQ-135 (Gas & kualitas udara)
- Sensor PIR HC-SR501 (Gerakan)
- Sensor DHT11 (Suhu & kelembaban)
- Sensor LDR (Intensitas cahaya)
- Buzzer
- LED indikator (7 unit)
- Resistor, Breadboard, dan Kabel Jumper
