//Xay dung luong menu dieu huong chuong trinh chinh
// ============================================================================
#include <iostream>
#include "CongTyBaoHiem.h"
#include "InputHelper.h"

using namespace std;

void hienThiMenu() {
    cout << "\n======================================================\n"
         << "      HE THONG QUAN LY CONG TY BAO HIEM (OOP)         \n"
         << "======================================================\n"
         << "  1. Lap hop dong bao hiem moi\n"
         << "  2. Doi cong thuc tinh phi cho hop dong\n"
         << "  3. Nop yeu cau boi thuong\n"
         << "  4. Xet duyet cac yeu cau boi thuong\n"
         << "  5. Tra cuu thong tin hop dong\n"
         << "  6. Thong ke tong phi thu & tien chi boi thuong\n"
         << "  0. Thoat chuong trinh\n"
         << "======================================================\n";
}

int main() {
    CongTyBaoHiem congTy;
    int luaChon;

    do {
        hienThiMenu();
        luaChon = nhapSoNguyen("Nhap lua chon cua ban (0-6): ", 0, 6);

        switch (luaChon) {
            case 1:
                congTy.chucNangLapHopDong();
                break;
            case 2:
                congTy.chucNangChonCongThucPhi();
                break;
            case 3:
                congTy.chucNangNopYeuCauBoiThuong();
                break;
            case 4:
                congTy.chucNangXetDuyet();
                break;
            case 5:
                congTy.chucNangTraCuuHopDong();
                break;
            case 6:
                congTy.chucNangThongKe();
                break;
            case 0:
                cout << "\nCam on ban da su dung he thong. Tam biet!\n";
                break;
        }
    } while (luaChon != 0);

    return 0;
}
