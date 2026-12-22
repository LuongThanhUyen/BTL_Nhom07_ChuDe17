
// ============================================================================
// Tep: HopDong.h
// Phu trach: Luong Thanh Uyen (Nhom truong) - MSV: 257140210122
// Nhiem vu: Thiet ke lop co so truu tuong HopDongBaoHiem va HopDongFactory
// ============================================================================
#pragma once
#include <string>
#include <memory>
#include <iostream>
#include "KhachHang.h"
#include "CongThucPhi.h"

class HopDongBaoHiem {
protected:
    std::string maHD;
    KhachHang khachHang;
    double phiCoBan;
    int thoiHan;
    bool conHieuLuc;
    std::shared_ptr<CongThucPhi> congThucPhi;

public:
    HopDongBaoHiem(std::string ma, KhachHang kh, double phi, int nam,
                   std::shared_ptr<CongThucPhi> ct, bool hieuLuc = true);
    virtual ~HopDongBaoHiem() = default;

    std::string getMaHD() const;
    bool isConHieuLuc() const;
    void setConHieuLuc(bool tt);
    void setCongThucPhi(std::shared_ptr<CongThucPhi> ct);
    std::string getTenCongThuc() const;

    virtual std::string getLoaiBaoHiem() const = 0;
    virtual double tinhPhi() const;
    virtual double mucBoiThuongToiDa() const = 0;
    virtual bool kiemTraDieuKien(const std::string& loaiSuKien) const = 0;
    virtual void hienThi(std::ostream& os = std::cout) const;

    bool operator<(const HopDongBaoHiem& other) const;
    friend std::ostream& operator<<(std::ostream& os, const HopDongBaoHiem& hd);
};

class BaoHiemNhanTho : public HopDongBaoHiem {
public:
    using HopDongBaoHiem::HopDongBaoHiem;
    std::string getLoaiBaoHiem() const override;
    double mucBoiThuongToiDa() const override;
    bool kiemTraDieuKien(const std::string& loaiSuKien) const override;
};

class BaoHiemSucKhoe : public BaoHiemNhanTho {
public:
    using BaoHiemNhanTho::BaoHiemNhanTho;
    std::string getLoaiBaoHiem() const override;
    double mucBoiThuongToiDa() const override;
    bool kiemTraDieuKien(const std::string& loaiSuKien) const override;
};

class BaoHiemSucKhoeCaoCap : public BaoHiemSucKhoe {
public:
    using BaoHiemSucKhoe::BaoHiemSucKhoe;
    std::string getLoaiBaoHiem() const override;
    double mucBoiThuongToiDa() const override;
    bool kiemTraDieuKien(const std::string& loaiSuKien) const override;
};

class BaoHiemXeCoGioi : public HopDongBaoHiem {
private:
    std::string bienSo;
public:
    BaoHiemXeCoGioi(std::string ma, KhachHang kh, double phi, int nam,
                    std::shared_ptr<CongThucPhi> ct, std::string bs = "29A-999.99");
    std::string getLoaiBaoHiem() const override;
    double mucBoiThuongToiDa() const override;
    bool kiemTraDieuKien(const std::string& loaiSuKien) const override;
    void hienThi(std::ostream& os = std::cout) const override;
};

class HopDongFactory {
public:
    static std::unique_ptr<HopDongBaoHiem> taoHopDong(
        int loai, const std::string& maHD, const KhachHang& kh, double phiCoBan,
        int thoiHan, std::shared_ptr<CongThucPhi> ct, const std::string& bienSo = "");
};

