// Khai bao bo ham kiem tra nhap lieu an toan 
// ============================================================================
#ifndef INPUTHELPER_H
#define INPUTHELPER_H

#include <string>

int nhapSoNguyen(const std::string& thongBao, int minVal, int maxVal);
double nhapSoThuc(const std::string& thongBao, double minVal);
std::string nhapChuoi(const std::string& thongBao);

#endif
