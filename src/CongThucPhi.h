#pragma once
#include <string>
#include "KhachHang.h"

class CongThucPhi {
public:
    virtual ~CongThucPhi() = default;
    virtual double tinh(double phiCoBan, const KhachHang& kh, int thoiHan) const = 0;
    virtual std::string getTenCongThuc() const = 0;
};

class TinhPhiTheoTuoi : public CongThucPhi {
public:
    double tinh(double phiCoBan, const KhachHang& kh, int thoiHan) const override;
    std::string getTenCongThuc() const override;
};

class TinhPhiTheoNgheNghiep : public CongThucPhi {
public:
    double tinh(double phiCoBan, const KhachHang& kh, int thoiHan) const override;
    std::string getTenCongThuc() const override;
};

class TinhPhiTheoThoiHan : public CongThucPhi {
public:
    double tinh(double phiCoBan, const KhachHang& kh, int thoiHan) const override;
    std::string getTenCongThuc() const override;
};
