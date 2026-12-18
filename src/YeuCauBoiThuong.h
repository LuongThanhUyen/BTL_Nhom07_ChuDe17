// ============================================================================
// Tep: YeuCauBoiThuong.h
// Phu trach: Nong Thi Thanh Hien - MSV: 247140210040
// Nhiem vu: Khai bao lop YeuCauBoiThuong va quy trinh xet duyet boi thuong
// ============================================================================
#pragma once
#include <string>
#include <iostream>
#include "HopDong.h"

class YeuCauBoiThuong {
private:
    std::string maYC;
    std::string maHD;
    std::string loaiSuKien;
    double soTienYC;
    double soTienChiTra;
    std::string trangThai;
    std::string lyDo;
public:
    YeuCauBoiThuong(std::string myc, std::string mhd, std::string sk, double tien);
    std::string getMaYC() const;
    std::string getMaHD() const;
    std::string getTrangThai() const;
    double getSoTienChiTra() const;
    void xetDuyet(const HopDongBaoHiem& hd);
    friend std::ostream& operator<<(std::ostream& os, const YeuCauBoiThuong& yc);
};
