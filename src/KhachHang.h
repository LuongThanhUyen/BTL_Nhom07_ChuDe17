

// ============================================================================
// Tep: KhachHang.h
// Phu trach: Dao Huong Ly - MSV: 257140210065
// Nhiem vu: Khai bao lop KhachHang (dong goi du lieu, nap chong operator<<)
// ============================================================================
#pragma once
#include <string>
#include <iostream>

class KhachHang {
private:
    std::string maKH;
    std::string hoTen;
    int tuoi;
    int mucRuiRoNghe; // 1: Thap, 2: Trung binh, 3: Cao

public:
    KhachHang(std::string ma = "", std::string ten = "", int t = 18, int ruiRo = 1);
    std::string getMaKH() const;
    std::string getHoTen() const;
    int getTuoi() const;
    int getMucRuiRoNghe() const;
    std::string getTenMucRuiRo() const;

    friend std::ostream& operator<<(std::ostream& os, const KhachHang& kh);
};

