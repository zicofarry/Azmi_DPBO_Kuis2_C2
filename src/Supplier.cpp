// Supplier.cpp
#include <iostream>
#include <vector>
#include <string>
#include <type_traits> 

using namespace std;

// Asumsi Processable.cpp dan turunannya sudah di-include sebelumnya

template <typename T>
class Supplier {
    static_assert(is_base_of<Processable, T>::value, "T must be derived from Processable");

private:
    string nama;
    vector<T*> stokBarang; 

public:
    Supplier(const string& n) : nama(n) {}
    ~Supplier() {
        for (T* barang : stokBarang) {
            delete barang;
        }
    }

    string getNama() const { return nama; }

    void tambahBarang(T* barang) {
        stokBarang.push_back(barang);
    }

    T* cariBarang(const string& namaBarang) {
        for (T* barang : stokBarang) {
            if (barang->getNama() == namaBarang) {
                return barang;
            }
        }
        return nullptr;
    }

    void tampilkanStok(int indent = 0) const {
        cout << getIndent(indent) << "Supplier: " << nama << endl;
        cout << getIndent(indent) << "Barang yang tersedia:" << endl;
        for (const T* barang : stokBarang) {
            barang->info(indent + 1);
        }
    }
};
