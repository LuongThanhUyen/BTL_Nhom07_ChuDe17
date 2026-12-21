# NHẬT KÝ SỬ DỤNG CÔNG CỤ AI (AI_LOG.md)

* **Học phần:** Lập trình hướng đối tượng (INF211)
* **Đề tài:** Chủ đề 17 – Bảo hiểm (mô phỏng): Tính phí và bồi thường
* **Nhóm thực hiện:** Nhóm 07

> **Tuyên bố minh bạch & Cam kết học thuật của Nhóm 07:** 
> Trong quá trình thực hiện bài tập lớn, Nhóm 07 đã sử dụng công cụ **Gemini** và **Tính năng AI của Google** để hỗ trợ sinh khung mã nguồn (skeleton code) ban đầu cho các lớp dựa trên thiết kế của nhóm, giải thích cú pháp C++17 và hỗ trợ rà soát cấu trúc báo cáo. 
> Nhóm **không sử dụng thụ động** mà đã đọc hiểu toàn bộ mã nguồn, tự tay chỉnh sửa lại tên lớp/phương thức cho đúng yêu cầu đề bài, tự xử lý các lỗi biên dịch khi tích hợp các tệp `.h/.cpp`, tự xây dựng bộ dữ liệu giả định và trực tiếp kiểm thử toàn bộ 20 ca kiểm thử. Tất cả 05 thành viên đều nắm rõ luồng chạy và chịu trách nhiệm hoàn toàn về phần mã nguồn được phân công.

---

## 1. Bảng tóm tắt quá trình sử dụng và chỉnh sửa kết quả từ AI

| STT | Module / Công việc | Công cụ AI | Nội dung nhóm đã dùng từ AI | Phần nhóm tự chỉnh sửa, bác bỏ và lý do |
| :-: | :--- | :--- | :--- | :--- |
| 1 | Khung lớp hợp đồng & Mẫu Factory (`HopDong.h/.cpp`) | Gemini | Sinh khung khai báo lớp cơ sở trừu tượng `HopDongBaoHiem`, 4 lớp con và lớp `HopDongFactory` dùng `std::unique_ptr`. | **Chỉnh sửa:** AI ban đầu đặt tên hàm bằng tiếng Anh và thiếu kế thừa 4 mức theo đề (`NhanTho` -> `SucKhoe` -> `SucKhoeCaoCap`). Nhóm đã sửa lại đúng tên lớp/hàm tiếng Việt không dấu theo đề bài và tự thiết lập hệ số hạn mức (`20x`, `30x`, `40x`, `50x`). |
| 2 | Khung lớp tính phí & Mẫu Strategy (`CongThucPhi.h/.cpp`) | Gemini | Sinh cấu trúc giao diện `CongThucPhi` và 3 lớp chiến lược tính phí dùng `std::shared_ptr`. | **Chỉnh sửa & Bác bỏ:** Bác bỏ gợi ý tính phí theo công thức phức tạp nhiều biến của AI; nhóm tự viết lại 3 công thức tính theo tuổi, mức rủi ro nghề nghiệp và chiết khấu thời hạn với các ngưỡng giả định riêng. |
| 3 | Xử lý nhập liệu an toàn (`InputHelper.h/.cpp`) | Tính năng AI của Google | Tham khảo mã mẫu dùng `std::getline` kết hợp `std::stoi(line, &pos)` để chặn nhập chữ và chuỗi lẫn số. | **Chỉnh sửa:** Bổ sung vòng lặp `while (true)`, kiểm tra chuỗi rỗng, bắt ngoại lệ `std::out_of_range` và tham số `[minVal, maxVal]` để dùng chung cho mọi lựa chọn menu. |
| 4 | Nghiệp vụ bồi thường & Điều phối (`YeuCauBoiThuong`, `CongTyBaoHiem`) | Gemini | Sinh khung các hàm điều phối chức năng (lập hợp đồng, nộp yêu cầu, xét duyệt, tra cứu, thống kê). | **Sửa lỗi tích hợp:** Khi ghép các tệp `.h` và `.cpp` lại với nhau bị lệch tham số truyền vào và thiếu thư viện (`<algorithm>`, `<memory>`). Nhóm tự rà soát, sửa lỗi biên dịch, bổ sung danh mục sự kiện hợp lệ và định dạng lại giao diện in trên Console. |
| 5 | Kiểm thử & Hoàn thiện báo cáo A3 | Gemini | Gợi ý phân loại ca kiểm thử (bình thường, biên, lỗi) và đối chiếu các mục còn thiếu so với Đề cương A3. | **Tự thực hiện:** Nhóm tự xây dựng 20 kịch bản kiểm thử (`KT01`–`KT20`), trực tiếp chạy chương trình lấy ảnh minh chứng, vẽ sơ đồ lớp UML và hoàn thiện báo cáo Word. |

---

## 2. Chi tiết các phiên trao đổi và quá trình hiệu chỉnh mã nguồn

### Phiên 1: Sinh khung cây kế thừa và mẫu thiết kế Factory, Strategy
* **Thành viên thực hiện:** Lương Thanh Uyên, Sỹ Bảo Châu, Đào Hương Ly
* **Công cụ sử dụng:** Gemini
* **Câu hỏi (Prompt):** *"Viết khung chương trình C++17 quản lý hợp đồng bảo hiểm gồm 4 loại (nhân thọ, sức khỏe, sức khỏe cao cấp, xe cơ giới) áp dụng Factory Pattern và 3 cách tính phí (theo tuổi, nghề nghiệp, thời hạn) áp dụng Strategy Pattern."*
* **Phần đã dùng từ AI:** Cấu trúc tách tệp `.h/.cpp`, cách khai báo hàm ảo thuần túy (`= 0`), hàm hủy ảo (`virtual ~HopDongBaoHiem() = default`) và cách dùng con trỏ thông minh `unique_ptr`, `shared_ptr`.
* **Phần nhóm tự chỉnh sửa / bác bỏ & lý do:** 
  * AI sinh mã gộp chung nhiều lớp vào một file và để các lớp hợp đồng kế thừa ngang hàng nhau. Nhóm đã tách riêng từng cặp tệp (`KhachHang`, `CongThucPhi`, `HopDong`) và sửa lại quan hệ kế thừa dọc theo đúng yêu cầu đề bài: `HopDongBaoHiem` $\rightarrow$ `BaoHiemNhanTho` $\rightarrow$ `BaoHiemSucKhoe` $\rightarrow$ `BaoHiemSucKhoeCaoCap`.
  * Nhóm tự định nghĩa lại các hệ số tính phí (ví dụ: dưới 30 tuổi hệ số `1.0`, 30–50 tuổi hệ số `1.3`, trên 50 tuổi hệ số `1.6`) và ghi chú rõ trong báo cáo.

### Phiên 2: Xây dựng bộ kiểm tra dữ liệu đầu vào (`InputHelper`)
* **Thành viên thực hiện:** Ngô Thu Hương
* **Công cụ sử dụng:** Tính năng AI của Google
* **Câu hỏi (Prompt):** *"Cách kiểm tra nhập số nguyên an toàn trong C++17 bằng getline và stoi, từ chối chuỗi rỗng và chuỗi lẫn chữ như 12abc"*
* **Phần đã dùng từ AI:** Kỹ thuật truyền biến vị trí `size_t pos` vào `std::stoi(line, &pos)` và kiểm tra điều kiện `pos != line.size()`.
* **Phần nhóm tự chỉnh sửa / bác bỏ & lý do:** Đoạn mẫu tham khảo chỉ kiểm tra một lần và thoát nếu lỗi. Nhóm đã viết lại thành hàm hoàn chỉnh `nhapSoNguyen` và `nhapSoThuc` đặt trong vòng lặp `while (true)`, tự bổ sung thông báo lỗi tiếng Việt không dấu rõ ràng và ép người dùng nhập lại cho đến khi hợp lệ.

### Phiên 3: Sinh khung lớp quản lý trung tâm và quy trình xét duyệt bồi thường
* **Thành viên thực hiện:** Nông Thị Thanh Hiền & Lương Thanh Uyên
* **Công cụ sử dụng:** Gemini
* **Câu hỏi (Prompt):** *"Xây dựng lớp YeuCauBoiThuong và lớp quản lý CongTyBaoHiem có menu lặp 6 chức năng: lập hợp đồng, đổi công thức phí, nộp yêu cầu bồi thường, xét duyệt, tra cứu và thống kê."*
* **Phần đã dùng từ AI:** Khung cấu trúc các phương thức chức năng của lớp `CongTyBaoHiem` và logic so sánh `std::min(soTienYC, hanMuc)` khi tính tiền chi trả bồi thường.
* **Phần nhóm tự chỉnh sửa / bác bỏ & lý do:** 
  * Khi tích hợp với module `HopDong` và `InputHelper` của các thành viên khác, mã nguồn phát sinh lỗi không khớp tên phương thức (`getConHieuLuc` vs `isConHieuLuc`) và lỗi trôi lệnh nhập liệu. Nhóm đã tự rà soát từng dòng, đồng bộ giao diện hàm giữa các module và bổ sung chức năng gợi ý danh sách sự kiện (`tu_vong`, `nam_vien`, `nha_khoa`, `va_cham`...) trên màn hình để người dùng dễ nhập đúng.

### Phiên 4: Rà soát báo cáo đối chiếu theo Đề cương A3
* **Thành viên thực hiện:** Cả nhóm
* **Công cụ sử dụng:** Gemini
* **Câu hỏi (Prompt):** *"Đối chiếu bản thảo báo cáo BTL của nhóm với Đề cương báo cáo A3 học phần INF211 xem còn thiếu mục nào hoặc sai quy định định dạng nào không?"*
* **Phần đã dùng từ AI:** Danh sách kiểm tra các mục còn thiếu so với đề cương (danh mục hình/bảng, số commit thực tế khớp GitHub, tách bảng đặc tả từng lớp ở Chương 2, đánh số riêng cho từng ảnh minh chứng ở Chương 4).
* **Phần nhóm tự chỉnh sửa / bác bỏ & lý do:** Nhóm tự viết bổ sung toàn bộ nội dung phân tích lớp, cây kế thừa, bảng đặc tả và tự định dạng tệp Word theo đúng quy chuẩn của Viện CNTT.
