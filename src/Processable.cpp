// Processable.cpp
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>

using namespace std;

// Forward declarations of template classes needed for friend declaration
template <typename T> class Supplier;
template <typename T> class Penjual;
template <typename T_in, typename T_out> class PembuatBakso;

class Processable {
// Deklarasi friend classes untuk akses ke anggota protected
template <typename T>
friend class Supplier;
template <typename T>
friend class Penjual;
template <typename T_in, typename T_out>
friend class PembuatBakso;

protected:
    string nama;
    int stok;
    double harga; 
    
    Processable(const string& n, int s, double h) : nama(n), stok(s), harga(h) {}

public:
    virtual ~Processable() = default;

    // Getters
    string getNama() const { return nama; }
    int getStok() const { return stok; }
    double getHarga() const { return harga; }

    // Pure virtual function
    virtual void info(int indent = 0) const = 0;

    // Method untuk mengurangi stok dengan validasi (Throws LogicError)
    void kurangiStok(int jumlah) {
        if (jumlah < 0) {
            throw LogicError("Jumlah tidak boleh negatif.");
        }
        if (stok < jumlah) {
            stringstream ss;
            ss << "Stok tidak cukup untuk " << nama << ". Stok tersedia: " << stok;
            throw LogicError(ss.str());
        }
        stok -= jumlah;
    }
};
