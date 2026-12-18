#include "../include/YeuCauBoiThuong.h"
#include <iomanip>
#include <stdexcept>

YeuCauBoiThuong::YeuCauBoiThuong(std::string maYC, std::string maHD, std::string ngay,
                                 std::string lyDo, double thietHai)
    : maYeuCau(std::move(maYC)), maHopDong(std::move(maHD)), ngaySuCo(std::move(ngay)),
      lyDoTonThat(std::move(lyDo)), thietHaiYeuCau(thietHai),
      soTienDuocDuyet(0.0), duocChapNhan(false), lyDoTuChoi("Chua tham dinh") {
    if (maYeuCau.empty() || maHopDong.empty())
        throw std::invalid_argument("Loi: Ma yeu cau va ma hop dong khong duoc trong!");
}

void YeuCauBoiThuong::thamDinhVaTinhToan(const HopDongBaoHiem* hd) {
    if (hd == nullptr) {
        duocChapNhan = false;
        lyDoTuChoi = "Khong tim thay hop dong trong he thong";
        return;
    }
    if (hd->getTrangThai() != TrangThaiHD::DANG_HIEU_LUC) {
        duocChapNhan = false;
        lyDoTuChoi = "Hop dong da het han hoac da bi huy";
        return;
    }
    if (thietHaiYeuCau <= 0) {
        duocChapNhan = false;
        lyDoTuChoi = "So tien thiet hai phai lon hon 0";
        return;
    }

    double tienTinhToan = hd->tinhTienBoiThuong(thietHaiYeuCau);
    if (tienTinhToan > 0) {
        duocChapNhan = true;
        soTienDuocDuyet = tienTinhToan;
        lyDoTuChoi = "Khong (Duyet chi tra)";
    } else {
        duocChapNhan = false;
        soTienDuocDuyet = 0.0;
        lyDoTuChoi = "Thiet hai nho hon hoac bang muc mien thuong";
    }
}

void YeuCauBoiThuong::hienThiBienBan() const {
    std::cout << std::fixed << std::setprecision(0);
    std::cout << "[" << maYeuCau << "] HD: " << maHopDong
              << " | Ngay: " << ngaySuCo << " | Ly do: " << lyDoTonThat << "\n"
              << "   -> Thiet hai: " << thietHaiYeuCau << " VND"
              << " | Ket qua: " << (duocChapNhan ? "CHAP NHAN" : "TU CHOI")
              << " | Chi tra: " << soTienDuocDuyet << " VND"
              << " | Ghi chu: " << lyDoTuChoi << "\n";
}
