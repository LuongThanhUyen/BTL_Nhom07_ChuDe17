// ============================================================================
// Tep: YeuCauBoiThuong.cpp
// Phu trach: Nong Thi Thanh Hien - MSV: 247140210040
// Nhiem vu: Cai dat kiem tra hieu luc, loai su kien va tinh tien boi thuong
// ============================================================================
#include "YeuCauBoiThuong.h"
#include <iomanip>
#include <algorithm>
#include <utility>
using namespace std;

YeuCauBoiThuong::YeuCauBoiThuong(string myc, string mhd, string sk, double tien)
    : maYC(move(myc)), maHD(move(mhd)), loaiSuKien(move(sk)),
      soTienYC(tien), soTienChiTra(0), trangThai("Cho duyet"), lyDo("") {}

string YeuCauBoiThuong::getMaYC() const { return maYC; }
string YeuCauBoiThuong::getMaHD() const { return maHD; }
string YeuCauBoiThuong::getTrangThai() const { return trangThai; }
double YeuCauBoiThuong::getSoTienChiTra() const { return soTienChiTra; }

void YeuCauBoiThuong::xetDuyet(const HopDongBaoHiem& hd) {
    if (!hd.isConHieuLuc()) {
        trangThai = "Tu choi";
        lyDo = "Hop dong da het hieu luc.";
        soTienChiTra = 0;
        return;
    }
    if (!hd.kiemTraDieuKien(loaiSuKien)) {
        trangThai = "Tu choi";
        lyDo = "Su kien '" + loaiSuKien + "' khong thuoc pham vi bao hiem.";
        soTienChiTra = 0;
        return;
    }
    double hanMuc = hd.mucBoiThuongToiDa();
    soTienChiTra = min(soTienYC, hanMuc);
    trangThai = "Chap nhan";
    lyDo = (soTienYC > hanMuc) ? "Chi tra toi da theo han muc hop dong." : "Du dieu kien chi tra toan bo.";
}

ostream& operator<<(ostream& os, const YeuCauBoiThuong& yc) {
    os << fixed << setprecision(0)
       << "Ma YC: " << yc.maYC << " | Ma HD: " << yc.maHD
       << " | Su kien: " << yc.loaiSuKien << " | Tien YC: " << yc.soTienYC
       << " VND | Trang thai: " << yc.trangThai;
    if (yc.trangThai != "Cho duyet") {
        os << " | Chi tra: " << yc.soTienChiTra << " VND | Ly do: " << yc.lyDo;
    }
    os << "\n";
    return os;
}
