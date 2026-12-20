#include "CongThucPhi.h"

using namespace std;

double TinhPhiTheoTuoi::tinh(double phiCoBan, const KhachHang& kh, int /*thoiHan*/) const {
    if (phiCoBan < 0.0) phiCoBan = 0.0;
    double heSo = 1.0;
    if (kh.getTuoi() >= 30 && kh.getTuoi() <= 50) heSo = 1.3;
    else if (kh.getTuoi() > 50) heSo = 1.6;
    return phiCoBan * heSo;
}

string TinhPhiTheoTuoi::getTenCongThuc() const {
    return "Theo tuoi";
}

double TinhPhiTheoNgheNghiep::tinh(double phiCoBan, const KhachHang& kh, int /*thoiHan*/) const {
    if (phiCoBan < 0.0) phiCoBan = 0.0;
    double heSo = 1.0;
    if (kh.getMucRuiRoNghe() == 2) heSo = 1.25;
    else if (kh.getMucRuiRoNghe() == 3) heSo = 1.5;
    return phiCoBan * heSo;
}

string TinhPhiTheoNgheNghiep::getTenCongThuc() const {
    return "Theo muc rui ro nghe nghiep";
}

double TinhPhiTheoThoiHan::tinh(double phiCoBan, const KhachHang& /*kh*/, int thoiHan) const {
    if (phiCoBan < 0.0) phiCoBan = 0.0;
    if (thoiHan < 1) thoiHan = 1;
    double chietKhau = 1.0;
    if (thoiHan >= 2 && thoiHan <= 4) chietKhau = 0.95;
    else if (thoiHan >= 5) chietKhau = 0.90;
    return phiCoBan * thoiHan * chietKhau;
}

string TinhPhiTheoThoiHan::getTenCongThuc() const {
    return "Theo thoi han hop dong";
}
