// PembuatBakso.cpp
#include <iostream>
#include <vector>
#include <string>
#include <type_traits>
#include <sstream>

using namespace std;

// Asumsi Supplier.cpp dan Processable.cpp sudah di-include sebelumnya

template <typename T_in, typename T_out>
class PembuatBakso {
    static_assert(is_base_of<Processable, T_in>::value && is_base_of<Processable, T_out>::value,
                  "T_in and T_out must be derived from Processable");

private:
    string nama;
    Supplier<T_in>* supplierBahan; // Asosiasi ke Supplier Bahan Baku
    vector<T_out*> stokBakso;      // Komposisi: Stok produk jadi (Bakso)

public:
    PembuatBakso(const string& n, Supplier<T_in>* s) 
        : nama(n), supplierBahan(s) {}

    ~PembuatBakso() {
        for (T_out* produk : stokBakso) {
            delete produk;
        }
    }
    
    string getNama() const { return nama; }

    /**
     * @brief Memproses bahan baku menjadi produk bakso.
     * @param namaBahan Nama Bahan Baku yang dikonsumsi (T_in).
     * @param namaOutput Nama Bakso yang dihasilkan (T_out).
     * @param jumlahInput Jumlah unit T_in yang dibutuhkan per batch.
     * @param jumlahOutput Jumlah unit T_out yang dihasilkan per batch.
     */
    void proses(const string& namaBahan, const string& namaOutput, int jumlahInput, int jumlahOutput, double hargaJualOutput) {
        T_in* bahan = supplierBahan->cariBarang(namaBahan);

        if (bahan == nullptr) {
            throw LogicError("Bahan baku tidak ditemukan di supplier: " + namaBahan);
        }
        
        // 1. Konsumsi Input (T_in)
        try {
            bahan->kurangiStok(jumlahInput);
        } catch (const LogicError& e) {
            stringstream ss;
            ss << "Gagal Produksi: " << e.what() << " (diperlukan " << jumlahInput << " unit).";
            throw LogicError(ss.str());
        }

        // 2. Produksi Output (T_out)
        T_out* produk = nullptr;
        // Cari apakah produk sudah ada di stok
        for(T_out* b : stokBakso) {
            if(b->getNama() == namaOutput) {
                produk = b;
                break;
            }
        }

        if (produk != nullptr) {
            // Jika sudah ada, tambahkan stok
            produk->stok += jumlahOutput; // Akses melalui friend class (Processable)
        } else {
            // Jika belum ada, buat objek baru
            // Asumsi T_out memiliki constructor yang sesuai (string, int, double)
            T_out* newProduk = new T_out(namaOutput, jumlahOutput, hargaJualOutput);
            stokBakso.push_back(newProduk);
        }

        cout << nama << " berhasil memproduksi " << jumlahOutput << " unit " << namaOutput 
             << " menggunakan " << jumlahInput << " unit " << namaBahan << "." << endl;
    }

    // Ambil produk (untuk Penjual Mandiri atau Penjual yang Bukan Produksi)
    T_out* ambilProduk(const string& namaOutput, int jumlah) {
        T_out* produk = nullptr;

        for (T_out* p : stokBakso) {
            if (p->getNama() == namaOutput) {
                produk = p;
                break;
            }
        }
        
        if (produk == nullptr) {
            throw LogicError("Produk bakso tidak ditemukan di tempat produksi: " + namaOutput);
        }

        // Kurangi stok dari PembuatBakso (Akses melalui friend)
        produk->kurangiStok(jumlah);
        return produk;
    }

    void tampilkanStokProduksi(int indent = 0) const {
        cout << getIndent(indent) << "Tempat Produksi: " << nama << endl;
        cout << getIndent(indent) << "Stok Bahan Baku (via supplier): " << supplierBahan->getNama() << endl;
        cout << getIndent(indent) << "Stok Produk Jadi:" << endl;
        for (const T_out* produk : stokBakso) {
            produk->info(indent + 1);
        }
    }
};
