<p align="center">
  <img src="frontend/resources/images/ptit_logo.png" alt="Logo PTIT" width="100">
</p>

# Hệ thống Quản lý Điểm Sinh viên Hệ Tín chỉ

🎓 **Học viện Công nghệ Bưu chính Viễn thông (PTIT)**<br>
📚 **Đồ án môn Cấu trúc dữ liệu và Giải thuật**

**C++17** · **Qt 6 Widgets** · **CMake** · **Tệp UTF-8**

Ứng dụng desktop quản lý từ lúc mở lớp tín chỉ, đăng ký học và nhập điểm đến khi xem bảng điểm cuối khóa. Đồ án tự cài đặt các cấu trúc dữ liệu và thuật toán dùng cho nghiệp vụ. Giao diện Qt gọi trực tiếp các hàm C++ của backend.

## 👥 Thành viên thực hiện

| Họ và tên | MSSV |
| --- | --- |
| Nguyễn Chí Bảo | N24DECE004 |
| Nguyễn Thanh Cường | N24DECE006 |

## 🏗️ Tổng quan kiến trúc

~~~text
main.cpp → Khởi tạo danh sách, đọc dữ liệu và mở cửa sổ Qt
Qt Widgets → Kiểm tra định dạng ô nhập, gọi backend và hiển thị kết quả
Backend C++ → Kiểm tra nghiệp vụ, cập nhật danh sách và lưu dữ liệu
backend/data/ → Ba tệp môn học, lớp và sinh viên, lớp tín chỉ
~~~

| Dữ liệu | Cấu trúc |
| --- | --- |
| **Môn học** | Cây nhị phân tìm kiếm theo mã. Khi đọc tệp, backend dựng cây cân bằng từ mảng môn học đã sắp theo mã. |
| **Lớp hành chính và sinh viên** | Mảng tối đa 10.000 lớp. Mỗi lớp giữ danh sách liên kết đơn sinh viên theo thứ tự tên. |
| **Lớp tín chỉ và đăng ký** | Mảng tối đa 10.000 con trỏ lớp tín chỉ. Mỗi lớp giữ danh sách liên kết đơn các đăng ký. |

Mảng tra cứu sinh viên và đăng ký hỗ trợ tìm nhị phân. Khi tìm hoặc lọc lớp tín chỉ theo niên khóa, học kỳ, môn học và nhóm, backend duyệt mảng lớp tín chỉ theo mã lớp. Khi xem danh sách một lớp theo mã sinh viên, backend dùng Merge Sort trên mảng con trỏ riêng. Danh sách liên kết gốc vẫn giữ thứ tự theo tên.

## Hoàn tác

Nhấn **Hoàn tác** ở góc trên bên phải hoặc **Ctrl+Z** để hoàn tác lần thêm, sửa, xóa gần nhất trên trang môn học, lớp, sinh viên hoặc lớp tín chỉ. Một lần hủy nhiều lớp thiếu sĩ số được tính là một thao tác. Trong ô nhập liệu, **Ctrl+Z** dùng để sửa nội dung đang nhập.

Stack là danh sách liên kết đơn giữ tối đa 20 thao tác trong RAM. Tìm kiếm, lọc, sắp xếp và phân trang giữ nguyên lịch sử. Chuyển trang chức năng, mở hoặc rời danh sách sinh viên của một lớp sẽ xóa lịch sử. Đăng ký và nhập điểm không có Undo.

## ⚡ Bắt đầu nhanh trên Windows

### 1. Chuẩn bị môi trường

- Trình biên dịch hỗ trợ **C++17** như MSVC hoặc MinGW.
- **CMake 3.16+** theo cấu hình project. Ví dụ dùng bộ tạo Visual Studio 2022 bên dưới cần **CMake 3.21+**.
- **Qt 6.6+** với các module **Widgets**, **Svg** và **SvgWidgets**.

> [!IMPORTANT]
> Chọn bộ Qt đúng với trình biên dịch sẽ dùng. Sau khi clone, có thể chạy `code .` trong thư mục gốc để mở project bằng VS Code.

### 2. Build và chạy

**MSVC 64-bit** — mở Developer PowerShell từ Visual Studio 2022. Đổi `$qt` theo thư mục Qt trên máy rồi chạy từ thư mục gốc.

~~~powershell
$qt = 'C:\Qt\6.9.1\msvc2022_64'
cmake -S . -B build/qt -G "Visual Studio 17 2022" -A x64 "-DCMAKE_PREFIX_PATH=$qt"
cmake --build build/qt --config Debug
$env:PATH = "$qt\bin;$env:PATH"
.\build\qt\frontend\qt\Debug\credit_student_management.exe
~~~

<details>
<summary>Build bằng MinGW</summary>

Thêm thư mục `bin` của trình biên dịch MinGW tương ứng vào `PATH` trước khi cấu hình.

~~~powershell
$qt = 'C:\Qt\6.9.1\mingw_64'
$env:PATH = "$qt\bin;$env:PATH"
cmake -S . -B build/qt-mingw -G "MinGW Makefiles" "-DCMAKE_PREFIX_PATH=$qt" -DCMAKE_BUILD_TYPE=Debug
cmake --build build/qt-mingw
.\build\qt-mingw\frontend\qt\credit_student_management.exe
~~~

</details>

Nếu đã có bản Windows đóng gói cùng DLL và plugin Qt, mở `build/qt-native/frontend/qt/credit_student_management.exe`.

### 3. Chọn bộ dữ liệu

Project có sẵn dữ liệu mẫu trong [backend/data](backend/data). Ứng dụng ưu tiên `backend/data` cạnh tệp thực thi nếu thấy `monhoc.txt` tại đó, sau đó mới dùng thư mục dữ liệu của mã nguồn. Để chạy trên bộ dữ liệu riêng, truyền thư mục chứa đủ ba tệp vào `--data-dir`.

~~~powershell
.\build\qt\frontend\qt\Debug\credit_student_management.exe --data-dir "D:\DuLieu\QuanLyLopTC"
~~~

## 🌟 Tính năng chính

### 1. Quản lý danh mục

- **Môn học.** Thêm, sửa, xóa và tìm kiếm theo mã hoặc tên. Quản lý số tín chỉ lý thuyết, thực hành và sắp xếp theo tên môn.
- **Lớp và sinh viên.** Quản lý lớp hành chính và sinh viên từng lớp. Tìm theo mã hoặc họ tên, xem danh sách theo tên hoặc theo mã tăng dần, giảm dần.
- **Trang chủ.** Xem tổng số sinh viên, lớp hành chính, môn học, lớp tín chỉ và danh sách lớp tín chỉ đã hủy.

### 2. Mở lớp tín chỉ và đăng ký học

- Mở, sửa, xóa và lọc lớp tín chỉ theo niên khóa, học kỳ và nhóm. Nhấp đúp một lớp để xem mã sinh viên, họ tên và trạng thái đăng ký.
- Xem trước các lớp thiếu sĩ số trong một niên khóa và học kỳ. Chương trình chỉ hủy sau khi người dùng xác nhận.
- Xác nhận sinh viên bằng mã, xem lớp đang mở và số chỗ còn trống, rồi đăng ký từng lớp. Bảng bên phải hiển thị các đăng ký còn hiệu lực.
- Backend từ chối đăng ký vào lớp đã hủy, lớp đã đủ chỗ hoặc đăng ký hai nhóm cùng môn trong cùng niên khóa và học kỳ.

### 3. Nhập điểm và xem báo cáo

| Chức năng | Kết quả |
| --- | --- |
| **Nhập điểm** | Chọn niên khóa, học kỳ, môn học và nhóm để tải danh sách, nhập điểm trực tiếp và lưu. |
| **Bảng điểm môn học** | Nút **In bảng điểm** mở bảng điểm đã thi của lớp tín chỉ trên màn hình. |
| **Bảng điểm tổng kết** | Mỗi dòng là một sinh viên của lớp hành chính, mỗi cột là một môn. Nếu học nhiều lần, dùng điểm cao nhất của môn đó. |
| **Điểm trung bình khóa học** | Tính trung bình có trọng số theo số tín chỉ lý thuyết và thực hành. Mỗi môn đã có điểm được tính một lần bằng điểm cao nhất. |

> [!NOTE]
> Các điểm đang sửa nằm trong bản nháp. Khi bấm **Lưu**, backend tra các đăng ký của những dòng đã sửa, ghi tệp một lần rồi cập nhật điểm trong RAM nếu ghi thành công. Ứng dụng hỏi xử lý bản nháp khi đổi trang, tải bảng khác, in bảng điểm hoặc thoát.

## 📁 Tệp dữ liệu

| Tệp | Nội dung |
| --- | --- |
| [monhoc.txt](backend/data/monhoc.txt) | Mã môn, tên môn, tín chỉ lý thuyết và tín chỉ thực hành. |
| [lopsinhvien.txt](backend/data/lopsinhvien.txt) | Mỗi khối gồm mã lớp, tên lớp và các dòng sinh viên chứa mã, họ, tên, phái, số điện thoại. |
| [loptinchi.txt](backend/data/loptinchi.txt) | Dòng đầu lưu mã lớp tiếp theo theo dạng `MA_TIEP_THEO\|6`. Các khối tiếp theo gồm thông tin lớp tín chỉ và các dòng đăng ký chứa mã sinh viên, điểm, cờ hủy đăng ký. |

Các trường cách nhau bằng `|`. Khối lớp và lớp tín chỉ kết thúc bằng dòng `#`. Cờ trạng thái nhận `0` hoặc `1`. Điểm `-1` nghĩa là chưa nhập. Điểm `0` là điểm đã nhập. Khi lưu, chương trình ghi trực tiếp vào tệp liên quan.

## 📚 Đọc mã nguồn

| Đường dẫn | Nội dung |
| --- | --- |
| [frontend/qt/main.cpp](frontend/qt/main.cpp) | Khởi tạo dữ liệu, chọn thư mục tệp và chạy ứng dụng Qt. |
| [frontend/qt](frontend/qt) | Các trang nghiệp vụ và thành phần giao diện. |
| [backend/src/KhaiBao.h](backend/src/KhaiBao.h) | Kiểu dữ liệu và khai báo hàm theo nhóm. |
| [backend/src/functions](backend/src/functions) | Thêm, sửa, xóa, tìm kiếm, đăng ký và tính điểm. |
| [backend/src/file/XuLyTep.cpp](backend/src/file/XuLyTep.cpp) | Đọc, kiểm tra và ghi tệp dữ liệu. |
| [backend/src/utils](backend/src/utils) | Chuẩn hóa chuỗi, kiểm tra định dạng và Merge Sort. |
| [frontend/resources](frontend/resources) | Ảnh, biểu tượng và QSS của ứng dụng. |

## 🛠️ Kiểm thử

Bản build mặc định có **9 bài kiểm thử backend** trong [tests/cpp](tests/cpp) và **1 bài kiểm thử Qt** với dữ liệu tạm trong [QtSmokeTest.cpp](frontend/qt/QtSmokeTest.cpp).

Chạy từ thư mục gốc sau khi build Debug bằng MSVC để các lệnh `assert` được thực thi.

~~~powershell
ctest --test-dir build/qt -C Debug --output-on-failure
~~~

Nếu build bằng MinGW theo hướng dẫn trên, dùng thư mục `build/qt-mingw` cho `--test-dir`. Thêm `-DBUILD_QT_APP=OFF` khi cấu hình để build và kiểm thử riêng backend trên máy chưa cài Qt.
