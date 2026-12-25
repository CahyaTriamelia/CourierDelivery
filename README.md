# Replikasi Mekanik Courier Delivery DOTA 2 (C++)

Program simulasi pengiriman item (*courier delivery*) berbasis CLI di C++ menggunakan Code::Blocks.

## Kelompok 6

- Cahya Triamelia (103042500075)
- Vicky Adi Firmansyah (103042500053)

## Deskripsi Proyek

Aplikasi ini mensimulasikan alur kerja *courier delivery* dalam permainan DOTA 2: permintaan item dari hero masuk ke antrean FIFO, lalu diproses satu per satu dengan menghitung jalur tercepat dari `Fountain` ke lokasi tujuan berdasarkan bobot waktu (detik).

## Fitur-fitur

- **Tambah Permintaan Pengiriman**: menambahkan permintaan baru ke antrean.
- **Proses Pengiriman Terdepan**: mengambil antrean terdepan, mengecek lokasi tujuan di peta, dan menghitung jalur tercepat dari `Fountain`.
- **Lihat Antrean Pengiriman**: menampilkan seluruh permintaan aktif dari `front` ke `rear`.
- **Cari Permintaan Berdasarkan ID**: mencari detail permintaan tertentu di antrean.
- **Batalkan Permintaan Berdasarkan ID**: menghapus permintaan dari antrean (awal, tengah, atau akhir) dan membebaskan memorinya.
- **Lihat Peta Lokasi & Jalur**: menampilkan *adjacency list* lokasi beserta bobot waktu tempuh.
- **Tambah Jalur Baru Pada Peta**: menambah sisi baru atau memperbarui bobot jalur antar lokasi.
- **Cari Jalur Tercepat Antar Lokasi**: menghitung rute terpendek dan total waktu tempuh antara dua lokasi.

## Struktur Data

- Queue
- Graph

## Cara Menjalankan Program

1. Pastikan Anda sudah menginstal Code::Blocks beserta *compiler* MinGW/GCC.
2. *Download* atau *clone* repositori ini.
3. Buka Code::Blocks.
4. Klik **Open an existing project**, lalu masuk ke folder proyek yang sudah diunduh.
5. Pilih file `Courier Delivery.cbp`.
6. Klik **Build and run** atau tekan `F9`.