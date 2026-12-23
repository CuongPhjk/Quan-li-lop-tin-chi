# Quản lý tín chỉ sinh viên
Thành viên nhóm: 
- Nguyễn Chí Bảo - MSSV: N24DECE004
- Nguyễn Thanh Cường - MSSV: N24DECE006 

Ứng dụng desktop quản lý môn học, lớp niên chế, sinh viên, lớp tín chỉ, đăng ký học. Giao diện chính dùng **Qt 6 Widgets và C++17**, gọi trực tiếp backend C++. Dữ liệu nằm trong các tệp UTF-8 tại `backend/data/`.

## Chức năng hiện có

| Màn hình | Chức năng |
| --- | --- |
| Trang chủ | Xem số lượng sinh viên, lớp, môn học, lớp tín chỉ; theo dõi lớp tín chỉ thiếu sĩ số hoặc đã hủy; mở nhanh các màn hình nghiệp vụ. |
| Môn học | Tìm kiếm, thêm, sửa, xóa môn học và quản lý tín chỉ lý thuyết/thực hành. |
| Lớp và sinh viên | Tìm kiếm, thêm, sửa, xóa lớp niên chế; xem danh sách và quản lý sinh viên trong từng lớp. |
| Lớp tín chỉ | Mở, tìm kiếm, lọc theo niên khóa/nhóm/học kỳ, sửa và xóa lớp tín chỉ. |
| Đăng ký học | Tra cứu sinh viên, xem lớp đang mở theo niên khóa và học kỳ, đăng ký lớp tín chỉ. |
| Nhập điểm | Nhập, lưu và xem bảng điểm theo lớp tín chỉ. |
| Báo cáo | Xem điểm trung bình khóa học và bảng điểm tổng kết theo lớp hành chính. Hai bảng dùng điểm cao nhất mỗi môn, điểm trung bình tính theo số tín chỉ. |

Giao diện kiểm tra dữ liệu nhập (rỗng, độ dài, ký tự, định dạng và khoảng số) trước khi gọi C++. Backend giữ kiểm tra nghiệp vụ như trùng mã, dữ liệu tồn tại và điều kiện sửa/xóa/đăng ký. Luồng đọc file kiểm tra dữ liệu riêng vì không đi qua form. Các hàm thêm/sửa C++ giả định đầu vào đã được giao diện xác nhận hợp lệ. Một số ràng buộc chính:

- Mã môn học, mã lớp và mã sinh viên phải duy nhất. Lớp tín chỉ có mã số tự sinh và không được trùng tổ hợp môn học, niên khóa, học kỳ, nhóm.
- Niên khóa có dạng `YYYY-YYYY` với hai năm liên tiếp. Khi mở hoặc sửa lớp tín chỉ, niên khóa không được cũ hơn niên khóa hiện tại. Học kỳ từ 1 đến 3, nhóm lớn hơn 0 và sĩ số thỏa `0 < tối thiểu <= tối đa`.
- Sinh viên không thể đăng ký hai nhóm của cùng một môn trong cùng niên khóa và học kỳ, đăng ký vào lớp đã hủy hoặc lớp đã đủ chỗ.
- Không thể xóa môn học đã được dùng bởi lớp tín chỉ, lớp tín chỉ đã có dữ liệu đăng ký, lớp niên chế còn sinh viên, hoặc sinh viên đã có dữ liệu đăng ký.
- Dữ liệu đăng ký vẫn giữ trường điểm: `DIEM = -1` biểu thị chưa nhập điểm; `0` là điểm 0 đã nhập. Trang Nhập điểm giữ bản nháp trong C++ và ghi file khi bấm Lưu.

## Chạy ứng dụng

Nếu đã có bản Windows đóng gói, mở `build/qt-native/frontend/qt/credit_student_management.exe` hoặc chạy lệnh sau từ thư mục gốc.

```powershell
.\build\qt-native\frontend\qt\credit_student_management.exe
```

Các DLL và plugin đi cùng tệp `.exe`. Ứng dụng mặc định đọc dữ liệu tại `backend/data/`. Dùng tham số `--data-dir` để mở bộ dữ liệu khác.

## Build từ mã nguồn

Cần trình biên dịch C++17, CMake 3.16+ và Qt 6.6+ với các module Widgets, Svg và SvgWidgets. Chọn bộ Qt tương ứng với trình biên dịch. Ví dụ sau dùng MSVC trên Windows, chạy trong Developer PowerShell.

```powershell
cmake -S . -B build/qt -DCMAKE_PREFIX_PATH=C:/Qt/6.9.1/msvc2022_64
cmake --build build/qt --config Release
$env:PATH = "C:/Qt/6.9.1/msvc2022_64/bin;$env:PATH"
.\build\qt\frontend\qt\Release\credit_student_management.exe
```

Với MinGW, dùng bộ Qt MinGW tương ứng và thêm `-G "MinGW Makefiles"` khi cấu hình. Tệp thực thi với bộ tạo single-config nằm trực tiếp trong `build/qt/frontend/qt/`. Có thể truyền `--data-dir <đường_dẫn>` để dùng bộ dữ liệu khác. Khi chạy từ thư mục build, mặc định ứng dụng mở ba tệp dữ liệu trong project.

QSS, ảnh và biểu tượng SVG được nhúng qua Qt Resource System. Stylesheet riêng của màn hình và form nằm trong `frontend/qt/PageStyles.h`.

## Dữ liệu

Ứng dụng đọc và ghi ba tệp sau:

| Tệp | Nội dung |
| --- | --- |
| `backend/data/monhoc.txt` | Mỗi dòng: `Mã môn|Tên môn|TC lý thuyết|TC thực hành`. |
| `backend/data/lopsinhvien.txt` | Mỗi khối gồm `Mã lớp|Tên lớp`, các dòng `Mã SV|Họ|Tên|Phái|Số điện thoại`, rồi dòng `#`. |
| `backend/data/loptinchi.txt` | Mỗi khối gồm `Mã LTC|Mã môn|Niên khóa|Học kỳ|Nhóm|SV tối thiểu|SV tối đa|Hủy lớp`, các dòng `Mã SV|Điểm|Hủy đăng ký`, rồi dòng `#`. |

Các cờ trạng thái dùng `0` hoặc `1`. Khối không có bản ghi con vẫn cần dòng `#`. Mỗi lần lưu, backend ghi lại toàn bộ nội dung của tệp liên quan trực tiếp vào tệp chính. Nếu quá trình ghi bị gián đoạn, tệp có thể chỉ còn một phần dữ liệu. **Sao lưu `backend/data/` trước khi nhập hoặc thay dữ liệu thật.**

## Cấu trúc project

```text
CMakeLists.txt      Cấu hình build Qt6, backend và kiểm thử
frontend/qt/        Mã giao diện Qt6 và điểm khởi chạy main.cpp
frontend/resources/ Ảnh, biểu tượng và QSS
backend/src/        Cấu trúc dữ liệu, hàm nghiệp vụ và xử lý tệp
backend/data/       Ba tệp dữ liệu của ứng dụng
tests/cpp/         Kiểm thử backend C++
```

Backend dùng cây nhị phân tìm kiếm cho môn học; mảng cho lớp niên chế và lớp tín chỉ; danh sách liên kết đơn cho sinh viên và đăng ký. Giới hạn trong mã nguồn là 10.000 lớp niên chế và 10.000 lớp tín chỉ.

## Kiểm thử

Sau khi build Qt6, chạy các bài kiểm thử C++ từ thư mục gốc.

```powershell
ctest --test-dir build/qt -C Release --output-on-failure
```

Bài kiểm thử giao diện chạy Qt offscreen và dùng dữ liệu tạm. Trên Windows, giữ thư mục `bin` của Qt trong `PATH` khi chạy kiểm thử.

## Ghi chú

Project hiện chưa có tệp giấy phép trong repository. Giao diện không có chức năng đăng nhập; module backend cũng không cung cấp executable chạy console.

Đúp vào một lớp tín chỉ để xem danh sách đăng ký gồm Mã sinh viên, Họ tên và Trạng thái. Đăng ký mới được nối cuối danh sách; lỗi đăng ký được kiểm tra ở backend. File đăng ký bốn cột cũ vẫn đọc được và được ghi thành ba cột ở lần lưu tiếp theo.

Trang sinh viên hỗ trợ thứ tự tên tăng dần, mã tăng dần và mã giảm dần. Backend dùng Merge Sort tự viết trên mảng con trỏ lấy từ `LayDanhSachSinhVien()`, giữ nguyên liên kết theo tên. `DS_LOP` giữ một mảng mã tăng dần của lớp đang xem; giảm dần đọc ngược mảng đó. Đổi chiều hoặc tạm chuyển trang không sắp xếp lại. Sửa họ tên/phái/điện thoại không làm mất mảng theo mã vì mã và địa chỉ node giữ nguyên.

Backend dùng lại mảng sinh viên theo mã khi sửa thông tin hoặc thêm, xóa sinh viên ở lớp khác. Mảng được tạo lại khi đổi sang sắp theo mã của lớp khác có sinh viên hoặc khi thêm, xóa sinh viên của lớp đang giữ mảng.

Trang Nhập điểm tìm lớp theo niên khóa, học kỳ, mã môn và nhóm. Backend lấy họ tên bằng tìm kiếm nhị phân trên mảng tra cứu mã sinh viên trong DS_LOP. Các bảng điểm dùng chung mảng với chức năng tìm sinh viên.

Điểm đang sửa nằm trong BanNhapDiem. Khi bấm Lưu, backend tìm các đăng ký của những dòng đã sửa theo mã sinh viên và mã lớp tín chỉ, ghi file một lần rồi cập nhật điểm trên RAM nếu ghi thành công. Rời trang, tải bảng khác, in điểm hoặc đóng ứng dụng khi còn bản nháp sẽ hiện hộp thoại Lưu / Không lưu.

Khi mở được tệp môn học, backend giải phóng cây cũ, đọc môn học vào mảng rồi dựng cây cân bằng từ mảng đã sắp theo mã. Nếu dữ liệu đọc bị lỗi, cây về rỗng để có thể đọc lại từ đầu.

Đọc tệp lớp sinh viên và lớp tín chỉ cũng thao tác trực tiếp lên danh sách gốc do main() quản lý: mở tệp thành công mới giải phóng dữ liệu cũ; lỗi trong khi đọc sẽ giải phóng dữ liệu đã đọc về danh sách rỗng.

main() giữ cây môn học, số môn, danh sách lớp, danh sách lớp tín chỉ, đường dẫn file và bản nháp điểm. Qt truyền tham chiếu vào các hàm backend. Backend xử lý nghiệp vụ, cập nhật số lượng và mảng tra cứu, rồi lưu file theo từng thao tác.

Các hàm lọc nhận mảng kết quả qua tham chiếu. Nơi giữ kết quả gọi GiaiPhongMangKetQua khi dùng xong. Mảng sinh viên theo mã dùng lại các địa chỉ node gốc và được DS_LOP quản lý.
