// ============================================================================
// Tep: CongTyBaoHiem.cpp
// Phu trach: Luong Thanh Uyen (Nhom truong) - MSV: 257140210122
// Nhiem vu: Tich hop cac module Hop dong, Tinh phi, Boi thuong va Thong ke
// ============================================================================
#include "CongTyBaoHiem.h"
#include "InputHelper.h"
#include <iostream>
#include <iomanip>

using namespace std;

HopDongBaoHiem* CongTyBaoHiem::timHopDong(const string& maHD) const {
    for (const auto& hd : dsHopDong) {
        if (hd->getMaHD() == maHD) return hd.get();
    }
    return nullptr;
}

shared_ptr<CongThucPhi> CongTyBaoHiem::taoCongThuc(int chon) {
    if (chon == 1) return make_shared<TinhPhiTheoTuoi>();
    if (chon == 2) return make_shared<TinhPhiTheoNgheNghiep>();
    return make_shared<TinhPhiTheoThoiHan>();
}

void CongTyBaoHiem::chucNangLapHopDong() {
    cout << "\n=== LAP HOP DONG BAO HIEM MOI ===\n"
         << "1. Bao hiem nhan tho\n2. Bao hiem suc khoe\n"
         << "3. Bao hiem suc khoe cao cap\n4. Bao hiem xe co gioi\n";
    int loai = nhapSoNguyen("Chon loai hop dong (1-4): ", 1, 4);

    string maKH = nhapChuoi("Nhap ma khach hang: ");
    string hoTen = nhapChuoi("Nhap ho ten khach hang: ");
    int tuoi = nhapSoNguyen("Nhap tuoi (1-100): ", 1, 100);
    int ruiRo = nhapSoNguyen("Muc rui ro nghe (1-Thap, 2-Trung binh, 3-Cao): ", 1, 3);
    double phiCB = nhapSoThuc("Nhap phi co ban (VND, >= 1): ", 1);
    int thoiHan = nhapSoNguyen("Nhap thoi han (so nam, 1-50): ", 1, 50);

    cout << "Chon cong thuc tinh phi:\n1. Theo tuoi | 2. Theo nghe nghiep | 3. Theo thoi han\n";
    int ctChon = nhapSoNguyen("Chon (1-3): ", 1, 3);

    string bienSo = (loai == 4) ? nhapChuoi("Nhap bien so xe (gia lap): ") : "";
    string maHD = "HD" + to_string(demHD++);
    KhachHang kh(maKH, hoTen, tuoi, ruiRo);

    auto hd = HopDongFactory::taoHopDong(loai, maHD, kh, phiCB, thoiHan, taoCongThuc(ctChon), bienSo);
    cout << "\n=> Lap hop dong thanh cong!\n" << *hd;
    dsHopDong.push_back(move(hd));
}

void CongTyBaoHiem::chucNangChonCongThucPhi() {
    cout << "\n=== DOI CONG THUC TINH PHI ===\n";
    if (dsHopDong.empty()) {
        cout << "[Thong bao] Chua co hop dong nao trong he thong.\n";
        return;
    }
    string maHD = nhapChuoi("Nhap ma hop dong (vd: HD1): ");
    HopDongBaoHiem* hd = timHopDong(maHD);
    if (!hd) {
        cout << "[Loi] Khong tim thay hop dong ma " << maHD << ".\n";
        return;
    }
    cout << "1. Theo tuoi\n2. Theo muc rui ro nghe nghiep\n3. Theo thoi han hop dong\n";
    int chon = nhapSoNguyen("Chon cong thuc moi (1-3): ", 1, 3);
    hd->setCongThucPhi(taoCongThuc(chon));
    cout << "=> Da cap nhat cong thuc tinh phi thanh cong!\n" << *hd;
}

void CongTyBaoHiem::chucNangNopYeuCauBoiThuong() {
    cout << "\n=== NOP YEU CAU BOI THUONG ===\n";
    if (dsHopDong.empty()) {
        cout << "[Thong bao] Chua co hop dong nao.\n";
        return;
    }
    string maHD = nhapChuoi("Nhap ma hop dong: ");
    if (!timHopDong(maHD)) {
        cout << "[Loi] Ma hop dong khong ton tai!\n";
        return;
    }
    cout << "Goi y loai su kien:\n"
         << "- Nhan tho: tu_vong, thuong_tat\n"
         << "- Suc khoe: nam_vien, phau_thuat, kham_benh\n"
         << "- SK Cao cap: them nha_khoa, dieu_tri_nuoc_ngoai\n"
         << "- Xe co gioi: va_cham, chay_no, mat_cap\n";
    string suKien = nhapChuoi("Nhap loai su kien: ");
    double soTien = nhapSoThuc("Nhap so tien yeu cau boi thuong (VND): ", 1);

    string maYC = "YC" + to_string(demYC++);
    dsYeuCau.emplace_back(maYC, maHD, suKien, soTien);
    cout << "=> Da ghi nhan yeu cau boi thuong ma: " << maYC << " (Cho duyet)\n";
}

void CongTyBaoHiem::chucNangXetDuyet() {
    cout << "\n=== XET DUYET YEU CAU BOI THUONG ===\n";
    if (dsYeuCau.empty()) {
        cout << "[Thong bao] Chua co yeu cau boi thuong nao.\n";
        return;
    }
    for (auto& yc : dsYeuCau) {
        if (yc.getTrangThai() == "Cho duyet") {
            HopDongBaoHiem* hd = timHopDong(yc.getMaHD());
            if (hd) yc.xetDuyet(*hd);
        }
        cout << yc;
    }
}

void CongTyBaoHiem::chucNangTraCuuHopDong() const {
    cout << "\n=== TRA CUU HOP DONG ===\n";
    if (dsHopDong.empty()) {
        cout << "[Thong bao] Danh sach hop dong dang trong.\n";
        return;
    }
    string maHD = nhapChuoi("Nhap ma hop dong can tra cuu (hoac 'all' de xem tat ca): ");
    if (maHD == "all") {
        for (const auto& hd : dsHopDong) cout << *hd;
        return;
    }
    HopDongBaoHiem* hd = timHopDong(maHD);
    if (!hd) cout << "[Loi] Khong tim thay hop dong ma " << maHD << ".\n";
    else cout << *hd;
}

void CongTyBaoHiem::chucNangThongKe() const {
    cout << "\n=== THONG KE PHI THU & TIEN CHI ===\n";
    double tongThu = 0, tongChi = 0;
    for (const auto& hd : dsHopDong) tongThu += hd->tinhPhi();
    for (const auto& yc : dsYeuCau) {
        if (yc.getTrangThai() == "Chap nhan") tongChi += yc.getSoTienChiTra();
    }
    cout << fixed << setprecision(0)
         << "Tong so hop dong   : " << dsHopDong.size() << "\n"
         << "Tong so yeu cau BT : " << dsYeuCau.size() << "\n"
         << "Tong phi da thu    : " << tongThu << " VND\n"
         << "Tong tien da chi   : " << tongChi << " VND\n"
         << "Chenh lech (Thu-Chi): " << (tongThu - tongChi) << " VND\n";
}
