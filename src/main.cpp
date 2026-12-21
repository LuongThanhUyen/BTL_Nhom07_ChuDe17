//Xay dung menu lap lai va dieu huong chuc nang he thong
// ============================================================================
#include <iostream>
#include "CongTyBaoHiem.h"
#include "InputHelper.h"

using namespace std;

int main() {
    CongTyBaoHiem congTy;
    while (true) {
        cout << "\n=============================================\n"
             << "  HE THONG BAO HIEM (MO PHONG) - NHOM 07\n"
             << "=============================================\n"
             << "1. Lap hop dong bao hiem\n"
             << "2. Chon / doi cong thuc tinh phi\n"
             << "3. Nop yeu cau boi thuong\n"
             << "4. Xet duyet yeu cau boi thuong\n"
             << "5. Tra cuu hop dong\n"
             << "6. Thong ke phi thu, tien chi\n"
             << "0. Thoat\n"
             << "=============================================\n";

        int chon = nhapSoNguyen("Chon chuc nang (0-6): ", 0, 6);
        switch (chon) {
            case 1: congTy.chucNangLapHopDong(); break;
            case 2: congTy.chucNangChonCongThucPhi(); break;
            case 3: congTy.chucNangNopYeuCauBoiThuong(); break;
            case 4: congTy.chucNangXetDuyet(); break;
            case 5: congTy.chucNangTraCuuHopDong(); break;
            case 6: congTy.chucNangThongKe(); break;
            case 0:
                cout << "Da thoat chuong trinh. Tam biet!\n";
                return 0;
        }
    }
}

