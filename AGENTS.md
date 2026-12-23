# Lưu ý khi phát triển project QuanLyLopTC

## 1. Kiểm tra ảnh hưởng giữa các chức năng

- Trước khi thêm, sửa hoặc xóa một chức năng, đọc luồng xử lý hiện tại và xác định các chức năng, cấu trúc dữ liệu, manager, tệp dữ liệu và giao diện có liên quan.
- Kiểm tra sự đồng bộ của dữ liệu, biến đếm, mảng tra cứu, con trỏ và bộ nhớ sau khi thay đổi.
- Sau khi sửa, kiểm thử chức năng vừa thay đổi cùng các chức năng chịu ảnh hưởng để bảo đảm chúng hoạt động đúng.

## 2. Tận dụng các tối ưu đã thực hiện

- Trước khi tối ưu chức năng tiếp theo, rà soát các thuật toán, mảng tra cứu, biến đếm và cơ chế lưu kết quả trên RAM đã có trong project.
- Tái sử dụng những phần có thể phục vụ chức năng mới mà vẫn bảo đảm tính đúng đắn. Tránh tạo thêm cấu trúc dữ liệu, thuật toán hoặc luồng xử lý trùng lặp.
- Thiết kế các thay đổi đồng bộ với cấu trúc hiện tại. Xử lý nghiệp vụ và thuật toán ở backend C++; Qt gọi backend và hiển thị kết quả.

## 3. Dọn code dư thừa

- Trước và sau khi thêm, sửa hoặc xóa chức năng, kiểm tra các hàm, biến, struct và đoạn xử lý không còn được sử dụng hoặc có chức năng trùng lặp.
- Kiểm tra các nơi gọi và những phụ thuộc liên quan trước khi xóa để bảo toàn các chức năng đang hoạt động.
- Nếu xác định code thực sự dư thừa, xóa phần triển khai và các khai báo, lời gọi hoặc kiểm thử đã lỗi thời tương ứng. Kiểm thử lại sau khi dọn code.
