#ifndef YEUCABOITHUONG_H
#define YEUCABOITHUONG_H

#include <string>
#include <iostream>
#include "HopDongBaoHiem.h"

class YeuCauBoiThuong {
private:
    std::string maYeuCau;
    std::string maHopDong;
    std::string ngaySuCo;
    std::string lyDoTonThat;
    double thietHaiYeuCau;
    double soTienDuocDuyet;
    bool duocChapNhan;
    std::string lyDoTuChoi;

public:
    YeuCauBoiThuong(std::string maYC, std::string maHD, std::string ngay,
                    std::string lyDo, double thietHai);

    void thamDinhVaTinhToan(const HopDongBaoHiem* hd);

    std::string getMaYeuCau() const { return maYeuCau; }
    std::string getMaHopDong() const { return maHopDong; }
    double getSoTienDuocDuyet() const { return soTienDuocDuyet; }
    bool isDuocChapNhan() const { return duocChapNhan; }

    void hienThiBienBan() const;
};

#endif

