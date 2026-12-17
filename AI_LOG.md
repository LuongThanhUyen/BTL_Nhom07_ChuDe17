# NHẬT KÝ SỬ DỤNG CÔNG CỤ AI (AI_LOG.md)

* **Học phần:** Lập trình hướng đối tượng (INF211)
* **Đề tài:** Chủ đề 17 – Bảo hiểm (mô phỏng): Tính phí và bồi thường
* **Nhóm thực hiện:** Nhóm 07

---

### 1. Nguyên tắc sử dụng AI của nhóm
Nhóm 07 sử dụng công cụ Trí tuệ nhân tạo (AI) với vai trò là **trợ lý tham khảo kỹ thuật và rà soát tài liệu**. Toàn bộ mã nguồn C++, sơ đồ thiết kế và nội dung báo cáo đều do các thành viên trong nhóm trực tiếp thảo luận, tự cài đặt, kiểm thử độc lập và chịu trách nhiệm hoàn toàn về mặt học thuật.

---

### 2. Bảng ghi nhận chi tiết quá trình sử dụng

| STT | Công cụ AI | Giai đoạn & Mục đích hỏi | Phần nội dung đã tham khảo | Phần đã chỉnh sửa / bác bỏ & Lý do | Thành viên thực hiện |
| :---: | :--- | :--- | :--- | :--- | :--- |
| 1 | Gemini | **Giai đoạn phân tích:** Hỏi gợi ý cách tổ chức cây kế thừa và áp dụng mẫu Strategy, Factory cho bài toán bảo hiểm. | Tham khảo cách dùng con trỏ thông minh `std::unique_ptr` và `std::shared_ptr` để quản lý bộ nhớ an toàn trong C++17 thay cho con trỏ thô. | **Chỉnh sửa:** AI gợi ý thêm thuộc tính ngày hết hạn bằng thư viện `<chrono>` khá phức tạp. Nhóm đã **bác bỏ** và đơn giản hóa bằng biến trạng thái `bool conHieuLuc` cùng `int thoiHan` (năm) để bám sát đúng mô tả đề bài. | Lương Thanh Uyên |
| 2 | Gemini | **Giai đoạn thiết kế:** Xin cú pháp PlantUML để vẽ sơ đồ lớp tổng quát từ danh sách lớp của nhóm. | Dùng bộ khung mã nguồn PlantUML để xuất ảnh sơ đồ lớp chuẩn ký hiệu UML (phạm vi truy cập `+`, `-`, `#`, lớp trừu tượng in nghiêng, quan hệ kế thừa và thành phần). | **Chỉnh sửa:** Rà soát và sửa lại các chiều mũi tên quan hệ `Composition` (`*--`) và `Aggregation` (`o--`) cho khớp 100% với khai báo con trỏ trong tệp `.h` thực tế của nhóm. | Sỹ Bảo Châu |
| 3 | ChatGPT | **Giai đoạn lập trình:** Tra cứu cách bắt lỗi nhập liệu an toàn trên Console C++ khi người dùng nhập chữ hoặc nhấn Enter rỗng. | Tham khảo kỹ thuật đọc cả dòng bằng `std::getline` kết hợp `std::stoi` / `std::stod` trong khối `try-catch`. | **Chỉnh sửa:** AI chỉ kiểm tra lỗi ngoại lệ cơ bản, chưa chặn trường hợp nhập chuỗi lẫn số (ví dụ `"12abc"`). Nhóm đã tự bổ sung biến `size_t pos` để kiểm tra `pos != line.size()` nhằm loại bỏ triệt để dữ liệu rác. | Ngô Thu Hương |
| 4 | ChatGPT | **Giai đoạn lập trình & kiểm thử:** Nhờ gợi ý các tình huống kiểm thử biên (Boundary Cases) và lỗi nghiệp vụ. | Tham khảo danh sách các mốc giá trị biên (tuổi 30, thời hạn 1 năm và 5 năm, số tiền yêu cầu bồi thường vượt hạn mức tối đa). | **Chỉnh sửa:** Tự viết lại toàn bộ bảng 20 ca kiểm thử bám sát 6 chức năng trên menu thực tế và tự chạy chương trình để điền kết quả thực tế. | Nông Thị Thanh Hiền |
| 5 | Gemini | **Giai đoạn viết báo cáo:** Nhờ rà soát bố cục báo cáo và quy chuẩn định dạng theo đề cương học phần. | Tham khảo cách trình bày bảng đặc tả lớp, cách tạo mục lục/danh mục hình bảng tự động trong Word và chuẩn hóa quy ước commit GitHub. | **Chỉnh sửa:** Toàn bộ đoạn mã trích dẫn và lời giải thích chi tiết trong Chương 3 đều được nhóm trích trực tiếp từ kho mã nguồn trên GitHub của nhóm và tự biên tập lại. | Đào Hương Ly |

---

### 3. Cam kết của nhóm
Nhóm 07 cam kết tất cả 05 thành viên đều nắm vững kiến trúc thiết kế, hiểu rõ từng dòng lệnh trong mã nguồn và sẵn sàng giải trình, trực tiếp sửa đổi code theo yêu cầu của giảng viên trong buổi bảo vệ bài tập lớn.
