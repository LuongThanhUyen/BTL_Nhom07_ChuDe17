# BÀI TẬP LỚN A3: LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG (INF211)
## CHỦ ĐỀ 17: BẢO HIỂM (MÔ PHỎNG) – TÍNH PHÍ VÀ BỒI THƯỜNG

> **Lưu ý học thuật:** Đây là chương trình mô phỏng phục vụ mục đích học tập cho học phần Lập trình hướng đối tượng (INF211), không mang giá trị tư vấn bảo hiểm thực tế. Toàn bộ hệ số rủi ro, đơn giá và hạn mức trong chương trình đều là dữ liệu giả định do nhóm tự xây dựng để minh họa nghiệp vụ.

---

## 1. Thông tin chung
* **Trường:** Đại học Sư phạm Hà Nội 2 – Viện Công nghệ Thông tin
* **Học phần:** Lập trình hướng đối tượng (INF211)
* **Giảng viên hướng dẫn:** TS. Trần Tuấn Vinh
* **Nhóm thực hiện:** Nhóm 07

### Danh sách thành viên & Phân công công việc

| STT | Họ và tên | Mã sinh viên | Vai trò & Nhiệm vụ chính |
| :---: | :--- | :---: | :--- |
| 1 | **Lương Thanh Uyên** *(Nhóm trưởng)* | `257140210122` | Điều phối tiến độ; thống nhất kiến trúc; thiết kế `HopDong.h`, mẫu Factory, `CongTyBaoHiem.h/.cpp`; tích hợp module; viết Chương 1, 6 & tổng hợp, định dạng báo cáo. |
| 2 | **Sỹ Bảo Châu** | `257140210017` | Phân tích và cài đặt cơ chế tính phí, mẫu Strategy (`CongThucPhi.h/.cpp`); phối hợp kiểm tra kết quả tính phí; viết phần thiết kế lớp/Strategy (Chương 2) & mã nguồn Chương 3. |
| 3 | **Nông Thị Thanh Hiền** | `247140210040` | Xây dựng module yêu cầu bồi thường (`YeuCauBoiThuong.h/.cpp`); kiểm tra điều kiện và tính bồi thường; thực hiện kiểm thử 20 ca, thu thập ảnh minh chứng & viết Chương 4. |
| 4 | **Đào Hương Ly** | `257140210065` | Xây dựng `KhachHang.h/.cpp` và cài đặt các lớp hợp đồng con trong `HopDong.cpp`; viết đặc tả lớp, sơ đồ UML, cây kế thừa (Chương 2) & mã nguồn Chương 3. |
| 5 | **Ngô Thu Hương** | `257140210046` | Xây dựng `InputHelper.h/.cpp`, menu và điều hướng (`main.cpp`); kiểm tra dữ liệu nhập, xử lý lỗi, thống kê; viết Chương 3 (menu, xử lý lỗi) & Chương 5. |

---

## 2. Kiến trúc hệ thống & Điểm nhấn OOP
Chương trình áp dụng đầy đủ các tính chất của Lập trình hướng đối tượng và 02 mẫu thiết kế (Design Patterns) trên chuẩn **C++17**:

* **Tính Đóng gói (Encapsulation):** Che giấu dữ liệu nội bộ (`private`/`protected`), sử dụng danh sách khởi tạo (initializer list), con trỏ thông minh (`std::unique_ptr`, `std::shared_ptr`) và nạp chồng toán tử (`<<`, `<`).
* **Tính Kế thừa (Inheritance):** Cây kế thừa đa mức `HopDongBaoHiem` → `BaoHiemNhanTho` → `BaoHiemSucKhoe` → `BaoHiemSucKhoeCaoCap` cùng nhánh `BaoHiemXeCoGioi`.
* **Tính Đa hình (Polymorphism):** Quản lý thống nhất danh sách hợp đồng qua `std::vector<std::unique_ptr<HopDongBaoHiem>>`, gọi các phương thức ảo thuần túy `tinhPhi()`, `mucBoiThuongToiDa()`, `kiemTraDieuKien()` mà không dùng lệnh rẽ nhánh kiểm tra kiểu thủ công.
* **Mẫu thiết kế Strategy (`CongThucPhi`):** Tách biệt thuật toán tính phí (theo tuổi, theo rủi ro nghề nghiệp, theo thời hạn) để thay đổi linh hoạt tại thời điểm chạy (runtime).
* **Mẫu thiết kế Factory (`HopDongFactory`):** Tập trung hóa việc khởi tạo các đối tượng hợp đồng con.

---

## 3. Cấu trúc thư mục dự án

```text
BTL_Nhom07_ChuDe17/
├── include/                        # Thư mục chứa các tệp khai báo (.h)
│   ├── CongThucPhi.h               # Giao diện & các lớp chiến lược tính phí (Strategy)
│   ├── CongTyBaoHiem.h             # Khai báo lớp điều phối trung tâm
│   ├── HopDong.h                   # Lớp cơ sở trừu tượng, các lớp con & HopDongFactory
│   ├── InputHelper.h               # Khai báo các hàm kiểm tra dữ liệu đầu vào
│   ├── KhachHang.h                 # Khai báo lớp quản lý thông tin khách hàng
│   └── YeuCauBoiThuong.h           # Khai báo lớp hồ sơ & xét duyệt bồi thường
├── src/                            # Thư mục chứa các tệp cài đặt (.cpp)
│   ├── CongThucPhi.cpp
│   ├── CongTyBaoHiem.cpp
│   ├── HopDong.cpp
│   ├── InputHelper.cpp
│   ├── KhachHang.cpp
│   ├── YeuCauBoiThuong.cpp
│   └── main.cpp                    # Vòng lặp menu điều hướng chính
├── README.md                       # Giới thiệu và hướng dẫn biên dịch/chạy
└── AI_LOG.md                       # Nhật ký sử dụng công cụ AI của nhóm
```

---

## 4. Hướng dẫn biên dịch và chạy chương trình

### Yêu cầu môi trường
* Trình biên dịch hỗ trợ chuẩn **C++17** trở lên (GCC/MinGW `g++`, Visual Studio Code, hoặc Dev-C++ bật cờ `-std=c++17`).

### Cách 1: Biên dịch bằng dòng lệnh (Terminal / CMD / PowerShell)
Mở terminal tại thư mục gốc của dự án (`BTL_Nhom07_ChuDe17/`) và chạy lệnh sau:

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o BaoHiemApp
./BaoHiemApp
```
*(Trên Windows CMD/PowerShell, chạy lệnh `.\BaoHiemApp.exe` để khởi động).*

### Cách 2: Chạy bằng Dev-C++ / Visual Studio Code
1. Tạo một **Project Console C++** mới và thêm toàn bộ các tệp trong hai thư mục `include/` và `src/` vào dự án.
2. Vào **Project Options** (hoặc **Compiler Options**) $\rightarrow$ thêm đường dẫn thư mục `include` và bật cờ `-std=c++17`.
3. Nhấn **Compile & Run (F11)** để chạy chương trình.

---

## 5. Các chức năng chính trên Menu
* `1.` Lập hợp đồng bảo hiểm mới *(Nhân thọ, Sức khỏe, Sức khỏe cao cấp, Xe cơ giới)*
* `2.` Chọn / Thay đổi công thức tính phí cho hợp đồng *(Strategy)*
* `3.` Nộp yêu cầu bồi thường bảo hiểm
* `4.` Xét duyệt yêu cầu bồi thường *(tự động kiểm tra hiệu lực, loại sự kiện và hạn mức)*
* `5.` Tra cứu thông tin hợp đồng
* `6.` Thống kê tổng số phí thu và tổng số tiền chi trả bồi thường
* `0.` Thoát chương trình an toàn
