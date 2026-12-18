#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C *lcd;

// Pin komponen
const byte TOMBOL      = 2;
const byte KEND_MERAH  = 9;
const byte KEND_KUNING = 10;
const byte KEND_HIJAU  = 11;
const byte PYB_MERAH   = 12;
const byte PYB_HIJAU   = 13;
const byte BUZZER      = A0;

// Durasi (detik)
const byte DURASI_HIJAU_HITUNG = 3;   // Tunggu 3 detik di hijau setelah tombol ditekan
const byte DURASI_KUNING       = 3;   // Hitung mundur kuning (3 detik)
const byte DURASI_MERAH        = 10;  // Hitung mundur merah / menyebrang (10 detik)

// Variabel flag untuk Interrupt
volatile bool permintaanMenyeberang = false;
volatile unsigned long waktuInterruptTerakhir = 0;

void tombolISR() {
  unsigned long sekarang = millis();
  if (sekarang - waktuInterruptTerakhir > 250) {
    permintaanMenyeberang = true;
    waktuInterruptTerakhir = sekarang;
  }
}

// Fungsi otomatis mencari alamat I2C LCD (0x27, 0x3F, dll)
byte cariAlamatI2C() {
  for (byte alamat = 1; alamat < 127; alamat++) {
    Wire.beginTransmission(alamat);
    if (Wire.endTransmission() == 0) {
      return alamat;
    }
  }
  return 0x27;
}

void tampilAngkaWaktu(int detik) {
  lcd->clear();
  lcd->setCursor(7, 0);   // Posisi tengah baris atas
  lcd->print(detik);
}

void setKendaraan(bool m, bool k, bool h) {
  digitalWrite(KEND_MERAH,  m);
  digitalWrite(KEND_KUNING, k);
  digitalWrite(KEND_HIJAU,  h);
}

void setPenyebrang(bool m, bool h) {
  digitalWrite(PYB_MERAH, m);
  digitalWrite(PYB_HIJAU, h);
}

void keadaanNormal() {
  setKendaraan(false, false, true);   // Kendaraan hijau
  setPenyebrang(true, false);         // Penyebrang merah
  digitalWrite(BUZZER, LOW);
  lcd->clear();                       // LCD kosong saat hijau
}

void setup() {
  Wire.begin();
  byte alamatLCD = cariAlamatI2C();
  lcd = new LiquidCrystal_I2C(alamatLCD, 16, 2);
  lcd->init();
  lcd->backlight();

  pinMode(KEND_MERAH, OUTPUT);
  pinMode(KEND_KUNING, OUTPUT);
  pinMode(KEND_HIJAU, OUTPUT);
  pinMode(PYB_MERAH, OUTPUT);
  pinMode(PYB_HIJAU, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(TOMBOL, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(TOMBOL), tombolISR, FALLING);

  keadaanNormal();
}

void urutanPenyebrangan() {
  // 1. Hijau tunggu 3 detik (LCD tetap kosong)
  setKendaraan(false, false, true);
  setPenyebrang(true, false);
  lcd->clear();
  delay(DURASI_HIJAU_HITUNG * 1000UL);

  // 2. Kuning ke Merah: 3 detik (LCD tampil angka waktu saja)
  setKendaraan(false, true, false);
  for (int t = DURASI_KUNING; t >= 1; t--) {
    tampilAngkaWaktu(t);
    delay(1000);
  }

  // 3. Merah / Penyebrang Jalan: 10 detik (LCD tampil angka waktu saja + buzzer)
  setKendaraan(true, false, false);
  setPenyebrang(false, true);
  for (int t = DURASI_MERAH; t >= 1; t--) {
    tampilAngkaWaktu(t);
    digitalWrite(BUZZER, HIGH);
    delay(500);
    digitalWrite(BUZZER, LOW);
    delay(500);
  }

  // 4. Kuning ke Hijau: 3 detik (LCD tampil angka waktu saja)
  digitalWrite(BUZZER, LOW);
  setPenyebrang(true, false);
  setKendaraan(false, true, false);
  for (int t = DURASI_KUNING; t >= 1; t--) {
    tampilAngkaWaktu(t);
    delay(1000);
  }

  // 5. Kembali normal (LCD kosong lagi)
  permintaanMenyeberang = false;
  keadaanNormal();
}

void loop() {
  if (permintaanMenyeberang == true) {
  urutanPenyebrangan();
} else {
  keadaanNormal();
}
}