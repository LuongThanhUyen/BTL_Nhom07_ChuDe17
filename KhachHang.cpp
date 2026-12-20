// ============================================================================
// Tep: KhachHang.cpp
// Phu trach: Dao Huong Ly - MSV: 257140210065
// Nhiem vu: Cai dat cac phuong thuc cua lop KhachHang
// ============================================================================
#include "KhachHang.h"
#include <utility>

using namespace std;

KhachHang::KhachHang(string ma, string ten, int t, int ruiRo)
    : maKH(move(ma)), hoTen(move(ten)), tuoi(t), mucRuiRoNghe(ruiRo) {}

string KhachHang::getMaKH() const { return maKH; }
string KhachHang::getHoTen() const { return hoTen; }
int KhachHang::getTuoi() const { return tuoi; }
int KhachHang::getMucRuiRoNghe() const { return mucRuiRoNghe; }

string KhachHang::getTenMucRuiRo() const {
    if (mucRuiRoNghe == 1) return "Thap";
    if (mucRuiRoNghe == 2) return "Trung binh";
    return "Cao";
}

ostream& operator<<(ostream& os, const KhachHang& kh) {
    os << kh.hoTen << " (Ma KH: " << kh.maKH << ", Tuoi: " << kh.tuoi
       << ", Rui ro nghe: " << kh.getTenMucRuiRo() << ")";
    return os;
}
