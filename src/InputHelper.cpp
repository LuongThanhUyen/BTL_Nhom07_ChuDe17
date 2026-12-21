//Cai dat kiem tra nhap so nguyen, so thuc, chuoi rong bang getline
// ============================================================================
#include "InputHelper.h"
#include <iostream>

using namespace std;

int nhapSoNguyen(const string& thongBao, int minVal, int maxVal) {
    while (true) {
        cout << thongBao;
        string line;
        if (!getline(cin, line)) return minVal;
        if (line.empty()) {
            cout << "  [Loi] Khong duoc de trong! Vui long nhap lai.\n";
            continue;
        }
        try {
            size_t pos = 0;
            int x = stoi(line, &pos);
            if (pos != line.size()) {
                cout << "  [Loi] Vui long chi nhap so nguyen!\n";
                continue;
            }
            if (x < minVal || x > maxVal) {
                cout << "  [Loi] Gia tri phai trong khoang [" << minVal << " - " << maxVal << "]!\n";
                continue;
            }
            return x;
        } catch (...) {
            cout << "  [Loi] Du lieu khong hop le! Vui long nhap so.\n";
        }
    }
}

double nhapSoThuc(const string& thongBao, double minVal) {
    while (true) {
        cout << thongBao;
        string line;
        if (!getline(cin, line)) return minVal;
        if (line.empty()) {
            cout << "  [Loi] Khong duoc de trong! Vui long nhap lai.\n";
            continue;
        }
        try {
            size_t pos = 0;
            double x = stod(line, &pos);
            if (pos != line.size() || x < minVal) {
                cout << "  [Loi] Vui long nhap so >= " << minVal << "!\n";
                continue;
            }
            return x;
        } catch (...) {
            cout << "  [Loi] Du lieu khong hop le! Vui long nhap so.\n";
        }
    }
}

string nhapChuoi(const string& thongBao) {
    while (true) {
        cout << thongBao;
        string s;
        getline(cin, s);
        if (!s.empty()) return s;
        cout << "  [Loi] Khong duoc de trong!\n";
    }
}

