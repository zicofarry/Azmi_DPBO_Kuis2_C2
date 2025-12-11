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

![Dokum1](Dokumentasi/Screenshot%202025-11-18%20113101.png)
![Dokum2](Dokumentasi/Screenshot%202025-11-18%20113134.png)
![Dokum3](Dokumentasi/Screenshot%202025-11-18%20113318.png)
