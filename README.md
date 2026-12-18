# Sistem Lampu Lalu Lintas Penyeberangan Jalan Berbasis Arduino dengan Interrupt

Proyek Akhir Mata Kuliah Mikroprosesor dan Mikrokontroler

## 💻 Platform & Spesifikasi Software

* **Board:** Arduino Uno
* **IDE:** Arduino IDE 2.3.11
* **Library yang Digunakan:**
  * `Wire` (library bawaan Arduino)
  * `LiquidCrystal_I2C` versi 1.0.7

---

## 🔌 Dokumentasi Perangkat Keras & Tabel Pin

| Komponen | Pin Komponen | Pin Arduino Uno | Keterangan |
| :--- | :--- | :--- | :--- |
| **LCD 16x2 I2C** | GND / VCC | GND / 5V | Catu daya LCD |
| **LCD 16x2 I2C** | SDA | A4 | Jalur data I2C |
| **LCD 16x2 I2C** | SCL | A5 | Jalur clock I2C |
| **Push Button** (`TOMBOL`) | Kaki 1 / Kaki 2 | D2 (INT0) / GND | Tombol penyeberangan (*Interrupt*) |
| **LED Kendaraan Merah** (`KEND_MERAH`) | Anoda / Katoda | D9 / GND | Lampu merah kendaraan |
| **LED Kendaraan Kuning** (`KEND_KUNING`) | Anoda / Katoda | D10 / GND | Lampu kuning kendaraan |
| **LED Kendaraan Hijau** (`KEND_HIJAU`) | Anoda / Katoda | D11 / GND | Lampu hijau kendaraan |
| **LED Pejalan Kaki Merah** (`PYB_MERAH`) | Anoda / Katoda | D12 / GND | Lampu merah penyeberangan |
| **LED Pejalan Kaki Hijau** (`PYB_HIJAU`) | Anoda / Katoda | D13 / GND | Lampu hijau penyeberangan |
| **Buzzer** (`BUZZER`) | Positif / Negatif | A0 / GND | Indikator suara |

## ⏱️ Parameter Durasi Sistem

* **Tunggu Hijau Kendaraan (`DURASI_HIJAU_HITUNG`):** 3 detik setelah tombol ditekan.
* **Kuning Kendaraan (`DURASI_KUNING`):** 3 detik hitung mundur sebelum merah.
* **Merah Kendaraan / Waktu Menyeberang (`DURASI_MERAH`):** 10 detik hitung mundur penyeberangan.

---
