// Bakso.cpp
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Asumsi Processable.cpp sudah di-include sebelumnya

class Bakso : public Processable {
public:
    Bakso(const string& n, int s, double h) : Processable(n, s, h) {}

    void info(int indent = 0) const override {
        cout << getIndent(indent) << "Bakso: " << nama << endl;
        cout << getIndent(indent) << "Stok: " << stok << endl;
        cout << getIndent(indent) << "Harga Jual: Rp" << fixed << setprecision(2) << harga << endl;
    }
};
