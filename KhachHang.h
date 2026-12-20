// ============================================================================
// Tep: KhachHang.cpp
// Phu trach: Dao Huong Ly - MSV: 247140210065
// Nhiem vu: khai bao lop KhachHang
// ============================================================================

#include <string>
#include <iostream>
#ifndef KHACHHANG_H
#define KHACHHANG_H

class KhachHang {
private:
  std::string maKH;
  std::string hoTen;
  int tuoi;
  int mucRuiRoNghe;

public:
  KhachHang(const std::string& ma = "", const std::string& ten = "", int t = 18, int ruiRo = 1);
  std::string getMaKH() const;
  std::string getHoTen() const;
  int getTuoi() const;
  int getMucRuiRoNghe() const;
  std::string getTenMucRuiRo() const;
  friend std::ostream& operator<<(std::ostream& os, const KhachHang& kh);
};
#endif
