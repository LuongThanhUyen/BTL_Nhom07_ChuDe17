# BÀI TẬP LỚN A3: LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG (INF211)
## CHỦ ĐỀ 17: BẢO HIỂM (MÔ PHỎNG) – TÍNH PHÍ VÀ BỒI THƯỜNG

> **Lưu ý học thuật:** Đây là chương trình mô phỏng phục vụ mục đích học tập cho học phần Lập trình hướng đối tượng (INF211), không mang giá trị tư vấn bảo hiểm thực tế. Toàn bộ hệ số rủi ro, đơn giá và hạn mức trong chương trình đều là dữ liệu giả định do nhóm tự xây dựng để minh họa nghiệp vụ.

---

### 1. Thông tin chung
* **Trường:** Đại học Sư phạm Hà Nội 2 – Viện Công nghệ Thông tin
* **Học phần:** Lập trình hướng đối tượng (INF211)
* **Giảng viên hướng dẫn:** ThS. Trần Tuấn Vinh
* **Nhóm thực hiện:** Nhóm 07

#### Danh sách thành viên & Phân công công việc

| STT | Họ và tên | Mã sinh viên | Vai trò & Nhiệm vụ chính |
| :---: | :--- | :---: | :--- |
| 1 | **Lương Thanh Uyên (NT)** | `257140210122` | **Nhóm trưởng:** Điều phối tiến độ; thống nhất kiến trúc; thiết kế `HopDong.h`, mẫu `Factory`, `CongTyBaoHiem.h/.cpp`; tích hợp module; viết Chương 1, 6 & tổng hợp báo cáo. |
| 2 | **Đào Hương Ly** | `257140210065` | Thiết kế và cài đặt `KhachHang.h/.cpp` và các lớp con hợp đồng trong `HopDong.cpp`; viết Chương 2 & mục 3.2, 3.3. |
| 3 | **Sỹ Bảo Châu** | `257140210017` | Thiết kế và cài đặt nhóm lớp tính phí theo mẫu Strategy (`CongThucPhi.h/.cpp`); viết mục 3.4 & thiết kế sơ đồ UML. |
| 4 | **Nông Thị Thanh Hiền** | `247140210040` | Thiết kế và cài đặt nghiệp vụ bồi thường (`YeuCauBoiThuong.h/.cpp`); thực hiện kiểm thử 20 ca & viết Chương 4. |
| 5 | **Ngô Thu Hương** | `257140210046` | Xây dựng bộ kiểm tra nhập liệu an toàn (`InputHelper.h/.cpp`) và luồng menu điều hướng (`main.cpp`); viết mục 3.5 & Chương 5. |

---

### 2. Kiến trúc hệ thống & Điểm nhấn OOP
Chương trình áp dụng đầy đủ các tính chất của Lập trình hướng đối tượng và 02 mẫu thiết kế (Design Patterns) trên chuẩn **C++17**:
* **Tính Đóng gói (Encapsulation):** Che giấu dữ liệu nội bộ (`private`/`protected`), sử dụng danh sách khởi tạo (initializer list), con trỏ thông minh (`std::unique_ptr`, `std::shared_ptr`) và nạp chồng toán tử (`<<`, `<`).
* **Tính Kế thừa (Inheritance):** Cây kế thừa đa mức `HopDongBaoHiem` \(\rightarrow\) `BaoHiemNhanTho` \(\rightarrow\) `BaoHiemSucKhoe` \(\rightarrow\) `BaoHiemSucKhoeCaoCap` cùng nhánh `BaoHiemXeCoGioi`.
* **Tính Đa hình (Polymorphism):** Quản lý thống nhất danh sách hợp đồng qua `std::vector<std::unique_ptr<HopDongBaoHiem>>`, gọi các phương thức ảo thuần túy `tinhPhi()`, `mucBoiThuongToiDa()`, `kiemTraDieuKien()` mà không dùng lệnh rẽ nhánh kiểm tra kiểu thủ công.
* **Mẫu thiết kế Strategy (`CongThucPhi`):** Tách biệt thuật toán tính phí (theo tuổi, theo rủi ro nghề nghiệp, theo thời hạn) để thay đổi linh hoạt tại thời điểm chạy (runtime).
* **Mẫu thiết kế Factory (`HopDongFactory`):** Tập trung hóa việc khởi tạo các đối tượng hợp đồng con.

---

### 3. Cấu trúc thư mục dự án
```text
BTL_Nhom07_ChuDe17/
├── src/
│   ├── InputHelper.h / .cpp        # Kiểm tra và chuẩn hóa dữ liệu đầu vào
│   ├── KhachHang.h / .cpp          # Quản lý thông tin khách hàng
│   ├── CongThucPhi.h / .cpp        # Mẫu Strategy cho các công thức tính phí
│   ├── HopDong.h / .cpp            # Lớp cơ sở trừu tượng, các lớp con & HopDongFactory
│   ├── YeuCauBoiThuong.h / .cpp    # Hồ sơ và quy trình xét duyệt bồi thường
│   ├── CongTyBaoHiem.h / .cpp      # Lớp điều phối trung tâm 6 chức năng
│   └── main.cpp                    # Vòng lặp menu chính
├── README.md                       # Giới thiệu và hướng dẫn biên dịch/chạy
└── AI_LOG.md                       # Nhật ký sử dụng công cụ AI của nhóm
```

---

### 4. Hướng dẫn biên dịch và chạy chương trình

#### Yêu cầu môi trường
* Trình biên dịch hỗ trợ chuẩn **C++17** trở lên (GCC/MinGW `g++`, Visual Studio Code, hoặc Dev-C++ bật cờ `-std=c++17`).

#### Cách 1: Biên dịch bằng dòng lệnh (Terminal / CMD)
Mở terminal tại thư mục gốc của dự án và chạy lệnh sau:
```bash
g++ -std=c++17 src/*.cpp -o BaoHiemApp
./BaoHiemApp
```
*(Trên Windows CMD/PowerShell, chạy lệnh `BaoHiemApp.exe` để khởi động).*

#### Cách 2: Chạy bằng Dev-C++ / Visual Studio Code
1. Tạo một Project Console C++ mới và thêm toàn bộ các tệp trong thư mục `src/` vào dự án.
2. Vào **Project Options** (hoặc **Compiler Options**) $\rightarrow$ bật cờ `-std=c++17`.
3. Nhấn **Compile & Run (F11)** để chạy chương trình.

---

### 5. Các chức năng chính trên Menu
* `1.` Lập hợp đồng bảo hiểm mới (Nhân thọ, Sức khỏe, Sức khỏe cao cấp, Xe cơ giới)
* `2.` Chọn / Thay đổi công thức tính phí cho hợp đồng (Strategy)
* `3.` Nộp yêu cầu bồi thường bảo hiểm
* `4.` Xét duyệt yêu cầu bồi thường (tự động kiểm tra hiệu lực, loại sự kiện và hạn mức)
* `5.` Tra cứu thông tin hợp đồng
* `6.` Thống kê tổng số phí thu và tổng số tiền chi trả bồi thường
* `0.` Thoát chương trình an toàn
