// Cai dat bo kiem tra nhap lieu an toan
#include "InputHelper.h"
#include <iostream>
#include <limits>

using namespace std;

int nhapSoNguyen(const string& thongBao, int minVal, int maxVal) {
    int giaTri;
    while (true) {
        cout << thongBao;
        if (cin >> giaTri && giaTri >= minVal && giaTri <= maxVal) {
            // Kiem tra xem phia sau so co ky tu rac nao khong (vd: "12abc")
            if (cin.peek() == '\n' || cin.peek() == EOF) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return giaTri;
            }
        }
        cout << "[Loi] Vui long nhap so nguyen hop le tu " << minVal << " den " << maxVal << "!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double nhapSoThuc(const string& thongBao, double minVal) {
    double giaTri;
    while (true) {
        cout << thongBao;
        if (cin >> giaTri && giaTri >= minVal) {
            if (cin.peek() == '\n' || cin.peek() == EOF) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return giaTri;
            }
        }
        cout << "[Loi] Vui long nhap so hop le (>= " << minVal << ")!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string nhapChuoi(const string& thongBao) {
    string chuoi;
    while (true) {
        cout << thongBao;
        getline(cin, chuoi);
        // Cat khoang trang dau va cuoi chuoi
        size_t first = chuoi.find_first_not_of(" \t\r\n");
        if (first != string::npos) {
            size_t last = chuoi.find_last_not_of(" \t\r\n");
            return chuoi.substr(first, (last - first + 1));
        }
        cout << "[Loi] Du lieu khong duoc de trong!\n";
    }
}
