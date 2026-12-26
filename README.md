# Simulasi Motor Listrik dengan Dua Arduino Nano

**Dibuat oleh:** Mohamad Zulfa Zakariya

Simulasi panel motor listrik berbasis dua Arduino Nano dengan komunikasi I2C: speedometer LED, indikator baterai, mode isi daya, lampu rem, lampu sein, dan klakson. **Master** membaca semua input, **slave** menjalankan tampilan dan keluaran.

![Papan simulasi motor listrik](docs/papan.png)

## Cara kerja

| Kondisi | Yang terjadi |
|---|---|
| Kontak dinyalakan | LCD menampilkan `ENGINE ON`, lalu kecepatan dan persentase baterai |
| Gas diputar | Kecepatan naik 0–250 km/j dan LED speedometer menyala bertahap |
| Kecepatan 0 | Lampu rem (D3) menyala |
| Tombol sein ditahan | Lampu sein kiri atau kanan berkedip |
| Tombol klakson ditahan | Buzzer berbunyi putus-putus |
| Mode isi daya | Kecepatan menjadi 0, semua LED dan klakson mati, baterai naik 8% per detik |
| Baterai habis | Motor berhenti; lampu rem, sein, dan klakson ikut mati sampai baterai diisi |
| Kontak dimatikan | LCD menampilkan `ENGINE OFF`, lampu LCD padam setelah 2 detik |

### Kecepatan dan baterai

| Kecepatan (km/j) | LED speedometer menyala | Baterai berkurang |
|---|---|---|
| 1–9 | 0 | 2% per detik |
| 10–50 | 1 | 2% per detik |
| 51–100 | 2 | 5% per detik |
| 101–150 | 3 | 8% per detik |
| 151–200 | 4 | 10% per detik |
| 201–250 | 5 | 15% per detik |

## Komponen

- 2 Arduino Nano
- LCD I2C 16x2
- 8 LED 5 mm dan 1 LED indikator daya, masing-masing dengan resistor 330 Ω
- 1 buzzer dengan transistor BC547 dan resistor 1 kΩ
- 1 potensiometer
- 3 push button dan 1 rocker switch, masing-masing dengan resistor pull-down 1 kΩ
- 1 slide switch
- Modul step-down MP1584EN dan jack DC (input 12 V, output 5 V)

## Skematik

![Skematik rangkaian](docs/skematik.png)

### Pin master

| Komponen | Pin | Fungsi |
|---|---|---|
| Rocker switch | D2 | Kontak |
| Slide switch | D3 | Mode: HIGH = isi daya, LOW = jalan |
| Push button 1 | D4 | Sein kiri |
| Push button 2 | D5 | Klakson |
| Push button 3 | D6 | Sein kanan |
| Potensiometer | A1 | Gas |

Semua sakelar dan tombol aktif HIGH. Label potensiometer di gambar papan tertulis A0, tetapi pada skematik dan program terhubung ke **A1**.

### Pin slave

| Komponen | Pin | Fungsi |
|---|---|---|
| LED 1–5 | D9, D8, D7, D6, D5 | Speedometer |
| LED 6 | D3 | Lampu rem |
| LED 7 | D4 | Sein kiri |
| LED 8 | D2 | Sein kanan |
| Buzzer | D10 | Klakson |
| LCD 16x2 I2C | A4 (SDA), A5 (SCL) | Alamat `0x27` |

A4 (SDA), A5 (SCL), dan GND kedua Nano saling terhubung.

## Cara menjalankan

1. Pasang [Arduino IDE](https://www.arduino.cc/en/software).
2. Lewat Library Manager, pasang **LiquidCrystal I2C** (Frank de Brabander).
3. Buka `master/master.ino`, pilih board **Arduino Nano**, lalu unggah ke Nano master.
4. Buka `slave/slave.ino`, lalu unggah ke Nano slave.
5. Nyalakan papan, tunggu salam pembuka selesai, lalu nyalakan kontak.

Jika LCD kosong, coba ganti alamat `0x27` menjadi `0x3F` di `slave.ino`. Jika unggah gagal, coba pilih **ATmega328P (Old Bootloader)** di menu Processor.

## Data I2C

Master mengirim 7 byte ke alamat `8` setiap kali ada input yang berubah:

| Byte | Isi |
|---|---|
| 0–1 | Kecepatan (high byte, low byte) |
| 2 | Mode isi daya |
| 3 | Kontak |
| 4 | Sein kiri |
| 5 | Klakson |
| 6 | Sein kanan |

## Menjaga LCD tetap stabil

Master, slave, dan LCD berbagi satu jalur I2C. Untuk mengurangi risiko tabrakan data yang bisa memunculkan karakter acak di LCD:

- Slave memakai `millis()` untuk kedipan, baterai, dan tampilan, sehingga `loop()` tidak terhenti.
- Master hanya mengirim data saat ada input yang berubah.
- LCD hanya ditulis ulang saat isinya berubah.

## Struktur folder

```
master/master.ino   Program pembaca input
slave/slave.ino     Program panel motor
docs/               Gambar papan dan skematik
```

## Tentang proyek

Soal, skematik, dan program ini saya buat untuk LKS Kabupaten Tulungagung 2026, bidang lomba Electronics.
