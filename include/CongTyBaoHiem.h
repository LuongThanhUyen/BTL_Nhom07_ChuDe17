
// ============================================================================
// Tep: CongTyBaoHiem.h
// Phu trach: Luong Thanh Uyen (Nhom truong) - MSV: 257140210122
// Nhiem vu: Khai bao lop quan ly trung tam CongTyBaoHiem (tich hop module)
// ============================================================================
#pragma once
#include <vector>
#include <memory>
#include <string>
#include "HopDong.h"
#include "YeuCauBoiThuong.h"

class CongTyBaoHiem {
private:
    std::vector<std::unique_ptr<HopDongBaoHiem>> dsHopDong;
    std::vector<YeuCauBoiThuong> dsYeuCau;
    int demHD = 1;
    int demYC = 1;

    HopDongBaoHiem* timHopDong(const std::string& maHD) const;
    static std::shared_ptr<CongThucPhi> taoCongThuc(int chon);

public:
    void chucNangLapHopDong();
    void chucNangChonCongThucPhi();
    void chucNangNopYeuCauBoiThuong();
    void chucNangXetDuyet();
    void chucNangTraCuuHopDong() const;
    void chucNangThongKe() const;
};

