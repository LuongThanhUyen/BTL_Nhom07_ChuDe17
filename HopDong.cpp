// ============================================================================
// Tep: HopDong.cpp
// Phu trach: Dao Huong Ly (cac lop hop dong cu the) & Luong Thanh Uyen (Factory)
// Nhiem vu: Cai dat chi tiet cay ke thua hop dong va ham khoi tao Factory
// ============================================================================
#include "HopDong.h"
#include <iomanip>
#include <utility>

using namespace std;

HopDongBaoHiem::HopDongBaoHiem(string ma, KhachHang kh, double phi, int nam,
                               shared_ptr<CongThucPhi> ct, bool hieuLuc)
    : maHD(move(ma)), khachHang(move(kh)), phiCoBan(phi),
      thoiHan(nam), conHieuLuc(hieuLuc), congThucPhi(move(ct)) {}

string HopDongBaoHiem::getMaHD() const { return maHD; }
bool HopDongBaoHiem::isConHieuLuc() const { return conHieuLuc; }
void HopDongBaoHiem::setConHieuLuc(bool tt) { conHieuLuc = tt; }
void HopDongBaoHiem::setCongThucPhi(shared_ptr<CongThucPhi> ct) { congThucPhi = move(ct); }
string HopDongBaoHiem::getTenCongThuc() const {
    return congThucPhi ? congThucPhi->getTenCongThuc() : "Chua chon";
}

double HopDongBaoHiem::tinhPhi() const {
    return congThucPhi ? congThucPhi->tinh(phiCoBan, khachHang, thoiHan) : phiCoBan;
}

void HopDongBaoHiem::hienThi(ostream& os) const {
    os << "--------------------------------------------------\n"
       << "Ma HD: " << maHD << " | Loai: " << getLoaiBaoHiem() << "\n"
       << "Khach hang: " << khachHang << "\n"
       << "Thoi han: " << thoiHan << " nam | Trang thai: "
       << (conHieuLuc ? "Con hieu luc" : "Het hieu luc") << "\n"
       << "Cong thuc phi: " << getTenCongThuc() << "\n"
       << fixed << setprecision(0)
       << "Phi co ban: " << phiCoBan << " VND | Phi phai dong: " << tinhPhi() << " VND\n"
       << "Han muc boi thuong toi da: " << mucBoiThuongToiDa() << " VND\n";
}

bool HopDongBaoHiem::operator<(const HopDongBaoHiem& other) const {
    return this->tinhPhi() < other.tinhPhi();
}

ostream& operator<<(ostream& os, const HopDongBaoHiem& hd) {
    hd.hienThi(os);
    return os;
}

// --- BaoHiemNhanTho ---
string BaoHiemNhanTho::getLoaiBaoHiem() const { return "Bao hiem nhan tho"; }
double BaoHiemNhanTho::mucBoiThuongToiDa() const { return phiCoBan * 50; }
bool BaoHiemNhanTho::kiemTraDieuKien(const string& loaiSuKien) const {
    return conHieuLuc && (loaiSuKien == "tu_vong" || loaiSuKien == "thuong_tat");
}

// --- BaoHiemSucKhoe ---
string BaoHiemSucKhoe::getLoaiBaoHiem() const { return "Bao hiem suc khoe"; }
double BaoHiemSucKhoe::mucBoiThuongToiDa() const { return phiCoBan * 20; }
bool BaoHiemSucKhoe::kiemTraDieuKien(const string& loaiSuKien) const {
    return conHieuLuc && (loaiSuKien == "nam_vien" || loaiSuKien == "phau_thuat" || loaiSuKien == "kham_benh");
}

// --- BaoHiemSucKhoeCaoCap ---
string BaoHiemSucKhoeCaoCap::getLoaiBaoHiem() const { return "Bao hiem suc khoe cao cap"; }
double BaoHiemSucKhoeCaoCap::mucBoiThuongToiDa() const { return phiCoBan * 40; }
bool BaoHiemSucKhoeCaoCap::kiemTraDieuKien(const string& loaiSuKien) const {
    return conHieuLuc && (loaiSuKien == "nam_vien" || loaiSuKien == "phau_thuat"
                          || loaiSuKien == "kham_benh" || loaiSuKien == "nha_khoa"
                          || loaiSuKien == "dieu_tri_nuoc_ngoai");
}

// --- BaoHiemXeCoGioi ---
BaoHiemXeCoGioi::BaoHiemXeCoGioi(string ma, KhachHang kh, double phi, int nam,
                                 shared_ptr<CongThucPhi> ct, string bs)
    : HopDongBaoHiem(move(ma), move(kh), phi, nam, move(ct)), bienSo(move(bs)) {}

string BaoHiemXeCoGioi::getLoaiBaoHiem() const { return "Bao hiem xe co gioi"; }
double BaoHiemXeCoGioi::mucBoiThuongToiDa() const { return phiCoBan * 30; }
bool BaoHiemXeCoGioi::kiemTraDieuKien(const string& loaiSuKien) const {
    return conHieuLuc && (loaiSuKien == "va_cham" || loaiSuKien == "chay_no" || loaiSuKien == "mat_cap");
}
void BaoHiemXeCoGioi::hienThi(ostream& os) const {
    HopDongBaoHiem::hienThi(os);
    os << "Bien so xe (gia lap): " << bienSo << "\n";
}

// --- HopDongFactory ---
unique_ptr<HopDongBaoHiem> HopDongFactory::taoHopDong(
    int loai, const string& maHD, const KhachHang& kh, double phiCoBan,
    int thoiHan, shared_ptr<CongThucPhi> ct, const string& bienSo) {
    switch (loai) {
        case 1: return make_unique<BaoHiemNhanTho>(maHD, kh, phiCoBan, thoiHan, ct);
        case 2: return make_unique<BaoHiemSucKhoe>(maHD, kh, phiCoBan, thoiHan, ct);
        case 3: return make_unique<BaoHiemSucKhoeCaoCap>(maHD, kh, phiCoBan, thoiHan, ct);
        case 4: return make_unique<BaoHiemXeCoGioi>(maHD, kh, phiCoBan, thoiHan, ct, bienSo);
        default: return nullptr;
    }
}
