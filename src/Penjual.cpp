// Penjual.cpp
#include <iostream>
#include <vector>
#include <string>
#include <type_traits>
#include <sstream>

using namespace std;

// Asumsi Supplier.cpp dan Processable.cpp sudah di-include sebelumnya

template <typename T>
class Penjual {
    static_assert(is_base_of<Processable, T>::value, "T must be derived from Processable");

private:
    string nama;
    Supplier<T>* supplier; // Asosiasi (opsional)
    vector<T*> daftarBarang; // Komposisi (stok mandiri)

public:
    // Constructor untuk penjual dengan supplier/sumber
    Penjual(const string& n, Supplier<T>* s) : nama(n), supplier(s) {}

    // Constructor untuk penjual mandiri (tanpa supplier)
    Penjual(const string& n) : nama(n), supplier(nullptr) {}

    ~Penjual() {
        // Hanya hapus barang jika penjual mengelola stok mandiri
        if (supplier == nullptr) {
            for (T* barang : daftarBarang) {
                delete barang;
            }
        }
    }

    // Tambah barang (hanya bisa jika mandiri)
    void tambahBarang(T* barang) {
        if (supplier != nullptr) {
            throw LogicError("Penjual ini terasosiasi dengan supplier, tidak bisa menambah stok mandiri.");
        }
        daftarBarang.push_back(barang);
        // Mengubah output agar sesuai gaya kode lama
        cout << "✔SIMULASI PENAMBAHAN BARANG KE PEDAGANG YANG TIDAK MEMILIKI SUPPLIER:" << endl;
        cout << "Barang berhasil ditambahkan" << endl;
    }

    // Method jual
    void jual(const string& namaBarang, int jumlah) {
        T* barangDijual = nullptr;

        string sumber_info; // Tambahkan variabel untuk mencatat sumber
        if (supplier != nullptr) {
            barangDijual = supplier->cariBarang(namaBarang);
            sumber_info = " (via supplier " + supplier->getNama() + ")";
        } else {
            for (T* barang : daftarBarang) {
                if (barang->getNama() == namaBarang) {
                    barangDijual = barang;
                    break;
                }
            }
            sumber_info = " (dari stok mandiri)";
        }

        if (barangDijual == nullptr) {
            stringstream ss;
            ss << "Barang tidak ditemukan: " << namaBarang;
            throw LogicError(ss.str());
        }

        try {
            barangDijual->kurangiStok(jumlah);
            // OUTPUT TRANSAKSI LEBIH LENGKAP
            cout << nama << " berhasil menjual " << jumlah << " unit " << namaBarang << endl;
        } catch (const LogicError& e) {
            // MELEMPAR ULANG PESAN ERROR DENGAN SUMBER
            stringstream ss;
            ss << e.what() << sumber_info;
            throw LogicError(ss.str());
        }
    }

    // Revisi method tampilkanBarang
    void tampilkanBarang(int indent = 0) const {
        cout << getIndent(indent) << "Penjual: " << nama << endl;
        if (supplier != nullptr) {
            cout << getIndent(indent) << "(Sumber dari supplier)" << endl;
            // Jika ada supplier, tampilkan suppliernya
            supplier->tampilkanStok(indent + 1); 
        } else {
            // Tampilan lebih ringkas untuk mandiri, seperti contoh lama
            cout << getIndent(indent) << "Barang yang dijual:" << endl;
            for (const T* barang : daftarBarang) {
                barang->info(indent + 1);
            }
        }
    }
};
