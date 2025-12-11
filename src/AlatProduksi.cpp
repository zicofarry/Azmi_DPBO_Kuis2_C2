// AlatProduksi.cpp
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Asumsi Processable.cpp sudah di-include sebelumnya

class AlatProduksi : public Processable {
public:
    AlatProduksi(const string& n, int s, double h) : Processable(n, s, h) {}

    void info(int indent = 0) const override {
        cout << getIndent(indent) << "AlatProduksi: " << nama << endl;
        cout << getIndent(indent) << "Stok: " << stok << endl;
        cout << getIndent(indent) << "Harga Mesin: Rp" << fixed << setprecision(2) << harga << endl;
    }
};
