// main.cpp
#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std;

// MENG-INCLUDE SEMUA KELAS (Urutan Penting)
#include "LogicError.cpp"
#include "Processable.cpp"
#include "BahanBaku.cpp"
#include "Bakso.cpp"
#include "AlatProduksi.cpp"
#include "Supplier.cpp"
#include "PembuatBakso.cpp"
#include "Penjual.cpp"

void printSeparator() {
    cout << "-----------------------------------" << endl;
}

int main() {
    cout.imbue(locale("C"));

    cout << "SISTEM DISTRIBUSI PRODUKSI BAKSO" << endl;
    cout << "Implementasi Template, STL, Friend, Exception" << endl;
    printSeparator();

    // --- 1. INISIALISASI SUPPLIER BAHAN BAKU ---
    Supplier<BahanBaku>* s_bahan = new Supplier<BahanBaku>("PT. Daging Segar");
    s_bahan->tambahBarang(new BahanBaku("Daging Sapi (kg)", 500, 75.00));
    s_bahan->tambahBarang(new BahanBaku("Tepung Tapioka (kg)", 200, 15.00));
    s_bahan->tambahBarang(new BahanBaku("Bumbu Halus (kg)", 100, 30.00));

    // --- 2. INISIALISASI PENCETAK/PEMBUAT BAKSO (Multi-Template) ---
    // T_in = BahanBaku, T_out = Bakso
    PembuatBakso<BahanBaku, Bakso>* pabrik_A = 
        new PembuatBakso<BahanBaku, Bakso>("Pabrik Bakso Jaya", s_bahan);
    
    // --- 3. INISIALISASI PENJUAL (Supplier Alat & Penjual Bakso) ---
    Supplier<AlatProduksi>* s_alat = new Supplier<AlatProduksi>("PT. Mesin Cepat");
    s_alat->tambahBarang(new AlatProduksi("Mesin Giling Adonan", 10, 5000.00));
    s_alat->tambahBarang(new AlatProduksi("Mesin Cetak Bakso Otomatis", 5, 8500.00));

    // Penjual Alat Produksi (Ambil stok dari s_alat)
    Penjual<AlatProduksi>* penjual_mesin = new Penjual<AlatProduksi>("Toko Mesin Budi", s_alat);

    // --- MENAMPILKAN STOK AWAL SUPPLIER ---
    cout << "\nDAFTAR SUPPLIER AWAL ===" << endl;
    s_bahan->tampilkanStok(1);
    s_alat->tampilkanStok(1);
    printSeparator();

    // --- 4. SIMULASI PRODUKSI (Menguji T_in & T_out) ---
    cout << "\nSIMULASI PRODUKSI BAKSO ===" << endl;
    try {
        // Produksi Bakso Urat (Butuh 10 kg Daging Sapi, Hasilkan 100 unit Bakso)
        pabrik_A->proses("Daging Sapi (kg)", "Bakso Urat Premium (Biji)", 10, 100, 3.50);
        // Produksi Bakso Halus (Butuh 5 kg Daging Sapi + 2 kg Tepung, Hasilkan 80 unit)
        pabrik_A->proses("Daging Sapi (kg)", "Bakso Halus (Biji)", 5, 80, 2.50);
        pabrik_A->proses("Tepung Tapioka (kg)", "Bakso Halus (Biji)", 2, 0, 0); // Tambahan bahan, output 0

    } catch (const LogicError& e) {
        cerr << "ERROR PRODUKSI: " << e.what() << endl;
    }

    // --- 5. SIMULASI PENJUALAN ALAT (Menguji Penjual T) ---
    cout << "\nSIMULASI TRANSAKSI ALAT ===" << endl;
    try {
        penjual_mesin->jual("Mesin Giling Adonan", 1);
        penjual_mesin->jual("Mesin Cetak Bakso Otomatis", 2);
    } catch (const LogicError& e) {
        cerr << "ERROR TRANSAKSI ALAT: " << e.what() << endl;
    }
    printSeparator();

    // --- 6. SIMULASI PENJUAL (STOK MANDIRI) ---
    Penjual<Bakso>* penjual_keliling = new Penjual<Bakso>("Penjual Bakso Keliling");
    
    // Ambil stok dari Pabrik (Simulasi Penjual Mandiri Ambil dari Produksi)
    try {
        Bakso* b1 = pabrik_A->ambilProduk("Bakso Urat Premium (Biji)", 20);
        // Buat objek baru untuk stok mandiri (hanya simulasi, harusnya objek dari PembuatBakso)
        // Disini kita buat objek baru agar Penjual Mandiri memiliki Composition/kepemilikan
        penjual_keliling->tambahBarang(new Bakso(b1->getNama(), 20, 4.00)); 

    } catch (const LogicError& e) {
        cerr << "ERROR AMBIL STOK: " << e.what() << endl;
    }

    // Jual Bakso Mandiri
    cout << "\nSIMULASI PENJUALAN BAKSO KELILING (Mandiri) ===" << endl;
    try {
        penjual_keliling->jual("Bakso Urat Premium (Biji)", 5);
        penjual_keliling->jual("Bakso Urat Premium (Biji)", 50); // ERROR: Stok tidak cukup
    } catch (const LogicError& e) {
        cerr << "ERROR TRANSAKSI BAKSO: " << e.what() << endl;
    }
    printSeparator();

    // --- MENAMPILKAN STOK AKHIR ---
    cout << "\nSTOK AKHIR SISTEM ===" << endl;
    cout << "\nSTOK BAHAN BAKU:" << endl;
    s_bahan->tampilkanStok(1);

    cout << "\nSTOK PRODUKSI BAKSO (Pabrik Bakso Jaya):" << endl;
    pabrik_A->tampilkanStokProduksi(1);

    cout << "\nSTOK ALAT PRODUKSI (via Supplier PT. Mesin Cepat):" << endl;
    penjual_mesin->tampilkanBarang(1);

    cout << "\nSTOK PENJUAL BAKSO KELILING (Mandiri):" << endl;
    penjual_keliling->tampilkanBarang(1);

    printSeparator();
    
    // --- SIMULASI ERROR / EXCEPTION TESTING ---
    cout << "\nSIMULASI ERROR: MENJUAL LEBIH DARI STOK YANG ADA!" << endl;
    cout << "(akan menampilkan pesan error)" << endl;
    try {
        penjual_keliling->jual("Bakso Urat Premium (Biji)", 50); // ERROR: Stok sisa 15
    } catch (const LogicError& e) {
        // Output error yang disederhanakan
        cerr << "ERROR: " << e.what() << endl; 
    }

    cout << "\nSIMULASI PENCARIAN BARANG YANG TIDAK ADA:" << endl;
    cout << "(akan menampilkan pesan error)" << endl;
    try {
        penjual_keliling->jual("Bakso Goreng", 1);
    } catch (const LogicError& e) {
        cerr << "ERROR: " << e.what() << endl;
    }

    cout << "\nSIMULASI PENAMBAHAN BARANG KE PENJUAL YANG SUDAH MEMILIKI SUPPLIER:" << endl;
    cout << "(akan menampilkan pesan error)" << endl;
    try {
        // Coba tambah barang ke penjual dengan supplier (penjual_mesin)
        penjual_mesin->tambahBarang(new AlatProduksi("Timbangan", 1, 50.00));
    } catch (const LogicError& e) {
        cerr << "ERROR: " << e.what() << endl;
    }
    
    // Simulasikan kembali penambahan ke Penjual Mandiri (Keliling) untuk menunjukkan berhasil
    Bakso* bakso_ikan = new Bakso("Bakso Ikan", 30, 3.00);
    try {
        penjual_keliling->tambahBarang(bakso_ikan);
    } catch (const LogicError& e) {
        cerr << "ERROR: " << e.what() << endl;
        delete bakso_ikan; 
    }
    
    // Tampilkan stok Penjual Keliling setelah penambahan berhasil
    penjual_keliling->tampilkanBarang(1);


    // --- CLEAN UP MEMORY ---
    delete s_bahan;
    delete s_alat;
    delete pabrik_A;
    delete penjual_mesin;
    delete penjual_keliling; 

    cout << "\nProgram Selesai." << endl;
    return 0;
}
