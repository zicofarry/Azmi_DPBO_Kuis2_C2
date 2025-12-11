# Janji

Saya **Muhammad 'Azmi Salam** dengan NIM **2406010** mengerjakan soal **Kuis 2** dalam mata kuliah **Desain Pemrograman Berorientasi Objek** untuk keberkahanNya maka saya tidak melakukan kecurangan seperti yang telah dispesifikasikan.
Aamiin.

# Diagram

![Diagram](Dokumentasi/Diagram.png)

Mahzab desain yang saya gunakan untuk membuat diagramnya adalah:

1.  Inheritance (Extends): Panah kosong, garis padat
2.  Composition: Belah ketupat penuh, garis padat
3.  Aggregation: Belah ketupat kosong, garis padat
4.  Association: Garis padat tanpa kepala
5.  Interface (Implements): Panah Kosong, garis putus-putus

# Penjelasan dan Alasan

### 1\. Kelas Dasar dan Produk

| Kelas | Deskripsi & Tujuan |
| :--- | :--- |
| **Processable (\<\<abstract\>\>)** | Kelas dasar abstrak yang mewakili semua item yang dapat diperdagangkan atau diproses. Kelas ini memaksa turunan mengimplementasikan info() dan menjadi pusat validasi stok melalui kurangiStok(int jumlah). |
| **Bahan Baku** | Turunan dari Processable. Mewakili input produksi (misal: Daging Sapi, Tepung). |
| **Bakso** | Turunan dari Processable. Mewakili produk jadi (output). |
| **AlatProduksi** | Turunan dari Processable. Mewakili barang yang dijual oleh supplier/penjual tetapi tidak diproses (misal: Mesin Cetak Bakso). |

### 2\. Kelas Manajer (Template)

**Supplier\<T\>**
Deskripsi & Relasi: Pemasok barang (bahan atau alat). Mengelola stok menggunakan `vector<T*> stokBarang`. Memiliki hubungan Komposisi (diamond hitam) dengan item yang disuplai, artinya supplier bertanggung jawab atas lifetime objek stok.

| Kelas | Deskripsi & Relasi |
| :--- | :--- |
| **Pembuat Bakso\<T\_in, T\_out\>** | **Inti Produksi.** Menggunakan Multi-Template untuk memodelkan proses konversi secara akurat: `T_in` (Input: BahanBaku) dan `T_out` (Output: Bakso) mengonsumsi input dan menghasilkan output. Memiliki Asosiasi ke `Supplier<T_in>` dan Komposisi terhadap `vector<T_out*> stokBakso` (produk jadinya). |
| **Penjual\<T\>** | **Distributor yang menjual barang T.** Dapat menjual dari stoknya sendiri (Komposisi) atau mengambil dari Supplier (Asosiasi). Memiliki validasi ketat untuk mencegah penambahan stok mandiri jika terhubung ke supplier. |

# Implementasi Konsep Template, STL, Friend, dan Exception

### A. Kelas Template Buatan Sendiri

Program ini menggunakan tiga kelas template dengan fungsi yang berbeda:

1.  `Supplier<T>` & `Penjual<T>`: Menggunakan satu parameter T untuk memberikan fleksibilitas tipe barang yang dikelola (dapat mengelola BahanBaku, Bakso, atau AlatProduksi tanpa mengulang kode).
2.  `PembuatBakso<T_in, T_out>`: Menggunakan dua parameter T\_in dan T\_out untuk secara eksplisit mendefinisikan tipe Input dan Output. Ini adalah cara elegan untuk memodelkan proses transformasi (misal: `PembuatBakso<Bahan Baku, Bakso>`).

### B. STL (Standard Template Library)

STL digunakan secara intensif untuk manajemen data dinamis:

  * `std::vector<T>`: Digunakan oleh Supplier, Penjual, dan PembuatBakso untuk menyimpan dan mengelola koleksi objek Processable secara dinamis (stokBarang, daftarBarang, stokBakso).
  * `std::string` & `std::stringstream`: Digunakan untuk semua nama barang, pesan error (LogicError), dan format output yang rapi.
  * `std::exception`: Digunakan sebagai base class untuk custom exception LogicError.
  * `static_assert(std::is_base_of<Processable, T>::value, "T must be derived from Processable");`: Fitur C++ yang digunakan untuk validasi tipe pada waktu kompilasi. Ini menjamin bahwa setiap tipe T yang digunakan dalam template (Supplier, Penjual, PembuatBakso) harus diturunkan dari Processable, sehingga memastikan keamanan tipe dalam program.

### C. Kelas Friend

Konsep Friend digunakan untuk memberikan hak akses istimewa kepada kelas-kelas manajerial yang harus memodifikasi data protected secara terkontrol:

  * **Deklarasi:** Kelas Processable mendeklarasikan `Supplier<T>`, `Penjual<T>`, dan `PembuatBakso<T_in, T_out>` sebagai friend.
  * **Fungsi:** Hal ini memungkinkan kelas-kelas friend tersebut untuk mengakses dan memodifikasi anggota protected stok pada objek Processable (atau turunannya) saat memanggil `kurangiStok()` atau saat menambahkan stok hasil produksi. Ini menjamin bahwa pengurangan/penambahan stok hanya bisa dipicu oleh entitas yang bertanggung jawab (Manajer/Supplier) dan bukan oleh fungsi luar lainnya.

### D. Exception (Pengecualian)

Program menggunakan custom exception LogicError untuk mengelola kesalahan logika bisnis:

1.  **Validasi Stok Kritis:** Ditangani di `Processable::kurangiStok()`. Jika jumlah yang diminta melebihi stok yang tersedia, LogicError dilempar.
    (Contoh Output: `ERROR: Stok tidak cukup untuk Bakso Urat Premium (Biji). Stok tersedia: 15 (dari stok mandiri)`).
2.  **Validasi Ketersediaan:** Dilempar oleh `jual()` atau `proses()` jika item yang dicari (`cariBarang`) tidak ditemukan.
    (Contoh Output: `ERROR: Barang tidak ditemukan: Bakso Goreng`).
3.  **Validasi Alur Kerja:** Dilempar oleh `Penjual::tambahBarang()` jika Penjual sudah terasosiasi dengan supplier (mencegah double-stocking atau manipulasi data yang salah).
    (Contoh Output: `ERROR: Penjual ini terasosiasi dengan supplier, tidak bisa menambah stok mandiri.`).

# Dokumentasi Hasil Program

```text
SISTEM DISTRIBUSI PRODUKSI BAKSO
Implementasi Template, STL, Friend, Exception

DAFTAR SUPPLIER AWAL =
Supplier: PT. Daging Segar
Barang yang tersedia:
   BahanBaku: Daging Sapi (kg)
   Stok: 500
   Harga Satuan: Rp75.00
   BahanBaku: Tepung Tapioka (kg)
   Stok: 200
   Harga Satuan: Rp15.00
   BahanBaku: Bumbu Halus (kg)
   Stok: 100
   Harga Satuan: Rp30.00
Supplier: PT. Mesin Cepat
Barang yang tersedia:
   AlatProduksi: Mesin Giling Adonan
   Stok: 10
   Harga Mesin: Rp5000.00
   AlatProduksi: Mesin Cetak Bakso Otomatis
   Stok: 5
   Harga Mesin: Rp8500.00

SIMULASI PRODUKSI BAKSO
Pabrik Bakso Jaya berhasil memproduksi 100 unit Bakso Urat Premium (Biji) menggunakan 10 unit Daging Sapi (kg).
Pabrik Bakso Jaya berhasil memproduksi 80 unit Bakso Halus (Biji) menggunakan 5 unit Daging Sapi (kg).
Pabrik Bakso Jaya berhasil memproduksi  unit Bakso Halus (Biji) menggunakan 2 unit Tepung Tapioka (kg).

SIMULASI TRANSAKSI ALAT -
Toko Mesin Budi berhasil menjual 1 unit Mesin Giling Adonan
Toko Mesin Budi berhasil menjual 2 unit Mesin Cetak Bakso Otomatis

SIMULASI PENAMBAHAN BARANG KE PEDAGANG YANG TIDAK MEMILIKI SUPPLIER:
Barang berhasil ditambahkan

SIMULASI PENJUALAN BAKSO KELILING (Mandiri) =
Penjual Bakso Keliling berhasil menjual 5 unit Bakso Urat Premium (Biji)
ERROR TRANSAKSI BAKSO: Stok tidak cukup untuk Bakso Urat Premium (Biji). Stok tersedia: 15 (dari stok mandiri)

STOK AKHIR SISTEM
STOK BAHAN BAKU:
Supplier: PT. Daging Segar
Barang yang tersedia:
   BahanBaku: Daging Sapi (kg)
   Stok: 485
   Harga Satuan: Rp75.00
   BahanBaku: Tepung Tapioka (kg)
   Stok: 198
   Harga Satuan: Rp15.00
   BahanBaku: Bumbu Halus (kg)
   Stok: 100
   Harga Satuan: Rp30.00

STOK PRODUKSI BAKSO (Pabrik Bakso Jaya):
Tempat Produksi: Pabrik Bakso Jaya
Stok Bahan Baku (via supplier): PT. Daging Segar
Stok Produk Jadi:
   Bakso: Bakso Urat Premium (Biji)
   Stok: 80
   Harga Jual: Rp3.50
   Bakso: Bakso Halus (Biji)
   Stok: 80
   Harga Jual: Rp2.50

STOK ALAT PRODUKSI (via Supplier PT. Mesin Cepat):
Penjual: Toko Mesin Budi
(Sumber dari supplier)
Supplier: PT. Mesin Cepat
Barang yang tersedia:
   AlatProduksi: Mesin Giling Adonan
   Stok: 9
   Harga Mesin: Rp5000.00
   AlatProduksi: Mesin Cetak Bakso Otomatis
   Stok: 3
   Harga Mesin: Rp8500.00

STOK PENJUAL BAKSO KELILING (Mandiri):
Penjual: Penjual Bakso Keliling
Barang yang dijual:
   Bakso: Bakso Urat Premium (Biji)
   Stok: 15
   Harga Jual: Rp4.00

SIMULASI ERROR: MENJUAL LEBIH DARI STOK YANG ADA!
(akan menampilkan pesan error)
ERROR: Stok tidak cukup untuk Bakso Urat Premium (Biji). Stok tersedia: 15 (dari stok mandiri)

SIMULASI PENCARIAN BARANG YANG TIDAK ADA:
(akan menampilkan pesan error)
ERROR: Barang tidak ditemukan: Bakso Goreng

SIMULASI PENAMBAHAN BARANG KE PENJUAL YANG SUDAH MEMILIKI SUPPLIER:
(akan menampilkan pesan error)
ERROR: Penjual ini terasosiasi dengan supplier, tidak bisa menambah stok mandiri.

SIMULASI PENAMBAHAN BARANG KE PEDAGANG YANG TIDAK MEMILIKI SUPPLIER:
Penjual: Penjual Bakso Keliling
Barang yang dijual:
   Bakso: Bakso Urat Premium (Biji)
   Stok: 15
   Harga Jual: Rp4.00
   Bakso: Bakso Ikan
   Stok: 30
   Harga Jual: Rp3.00
Program Selesai.
```
