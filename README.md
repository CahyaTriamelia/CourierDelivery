**Replikasi Mekanik Courier Delivery DOTA 2 (C++)**

Program simulasi pengiriman item (courier delivery) berbasis CLI di C++ menggunakan Code::Blocks.



**Dibuat oleh kelompok 6:**

Cahya Triamelia (103042500075)

Vicky Adi Firmansyah (103042500053)



**Deskripsi Proyek**

Aplikasi ini mensimulasikan alur kerja courier delivery dalam permainan DOTA 2, permintaan item dari hero masuk ke antrean FIFO, lalu diproses satu per satu dengan menghitung jalur tercepat dari `Fountain` ke lokasi tujuan berdasarkan bobot waktu (detik).



**Fitur-fitur**

1. Tambah Permintaan Pengiriman
2. Proses Pengiriman Terdepan - mengambil antrean terdepan, mengecek lokasi tujuan di peta, dan menghitung jalur tercepat dari `Fountain`.
3. Lihat Antrean Pengiriman - menampilkan seluruh permintaan aktif dari `front` ke `rear`.
4. Cari Permintaan Berdasarkan ID - mencari detail permintaan tertentu di antrean.
5. Batalkan Permintaan Berdasarkan ID - menghapus permintaan dari antrean (awal, tengah, atau akhir) dan membebaskan memorinya.
6. Lihat Peta Lokasi \& Jalur - menampilkan \*adjacency list\* lokasi beserta bobot waktu tempuh.
7. Tambah Jalur Baru Pada Peta - menambah sisi baru atau memperbarui bobot jalur antar lokasi.
8. Cari Jalur Tercepat Antar Lokasi - menghitung rute terpendek dan total waktu tempuh antara dua lokasi.



**Struktur Data**

* Queue
* Graph



**Cara Menjalankan Program:**

1. Pastikan Anda sudah menginstall Code::Blocks beserta compilernya MinGW/GCC
2. Download atau clone repositori ini
3. Lalu buka Code::Blocks
4. Klik open an existing project, masuk ke folder yang sudah diunduh sebelumnya
5. Klik file yang memiliki ekstensi .cbp dalam folder ini "Courier Delivery.cbp"
6. Klik Build \& Run atau tekan F9

