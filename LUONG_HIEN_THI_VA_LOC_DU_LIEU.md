# Tổng hợp luồng hiển thị dữ liệu – QuanLyLopTC

Tài liệu ôn tập báo cáo project quản lý điểm sinh viên hệ tín chỉ bằng C++ và Qt6.

Mỗi mục mô tả dữ liệu đầu vào, hàm backend, cách duyệt hoặc sắp xếp, mảng được sử dụng và kết quả Qt hiển thị. Đọc theo chiều mũi tên để hiểu thứ tự chạy của chương trình.

## Mục lục

1. [Dữ liệu gốc và mảng tra cứu](#1-dữ-liệu-gốc-và-mảng-tra-cứu)
2. [Trang chủ](#2-trang-chủ--dashboard)
3. [Trang môn học](#3-trang-môn-học)
4. [Trang lớp hành chính và sinh viên](#4-trang-lớp-hành-chính-và-sinh-viên)
5. [Trang lớp tín chỉ](#5-trang-lớp-tín-chỉ)
6. [Trang đăng ký học](#6-trang-đăng-ký-học)
7. [Trang nhập điểm](#7-trang-nhập-điểm)
8. [Trang báo cáo điểm](#8-trang-báo-cáo-điểm)
9. [Các combobox](#9-các-combobox)
10. [Phân trang và cập nhật bảng](#10-phân-trang-và-cập-nhật-bảng)
11. [Tóm tắt các cách lấy dữ liệu](#11-tóm-tắt-các-cách-lấy-dữ-liệu)

## 1. Dữ liệu gốc và mảng tra cứu

Các cấu trúc chính được khai báo tại [KhaiBao.h](backend/src/KhaiBao.h).

| Cấu trúc | Dữ liệu chứa bên trong |
|---|---|
| `DS_MON_HOC` | Cây nhị phân tìm kiếm theo mã môn học, số lượng môn và mảng con trỏ sắp theo tên |
| `DS_LOP` | Mảng lớp hành chính, số lượng lớp, mảng tra cứu sinh viên toàn trường và mảng sinh viên sắp theo mã của lớp đang xem |
| `Lop.dssv` | Danh sách liên kết đơn sinh viên của lớp, luôn tăng dần theo tên |
| `DS_LTC.nodes` | Mảng con trỏ đến các lớp tín chỉ, tăng dần theo mã lớp tín chỉ |
| `Loptinchi.dssvdk` | Danh sách liên kết đơn các đăng ký của một lớp tín chỉ |
| `DS_LTC.dsTraCuu` | Mảng tra cứu đăng ký, tăng dần theo mã sinh viên rồi theo mã lớp tín chỉ |

### Khi mở chương trình

~~~text
main.cpp
→ Khai báo DS_MON_HOC, DS_LOP, DS_LTC
→ NapDanhSachMonHoc()       → Đọc monhoc.txt
→ NapDanhSachLopSinhVien()  → Đọc lopsinhvien.txt
→ NapDanhSachLopTinChi()    → Đọc loptinchi.txt
→ Dữ liệu gốc và các mảng tra cứu nằm trong RAM
→ Tạo MainWindow → Qt hiển thị
~~~

Mảng tra cứu sinh viên được tạo sau khi đọc danh sách lớp và sinh viên. Mảng tra cứu đăng ký được chuẩn bị khi đọc danh sách lớp tín chỉ.

**Mảng tra cứu sinh viên toàn trường**

~~~text
DS_LOP.nodes → Duyệt danh sách liên kết của từng lớp
→ TaoMangTraCuuSinhVien()
→ Mảng TraCuuSinhVien (node, viTriLop)
→ Merge Sort theo MASV
→ DS_LOP.dsTraCuu
→ Dùng tìm kiếm nhị phân theo MASV
~~~

**Mảng tra cứu đăng ký**

~~~text
DS_LTC.nodes → Duyệt danh sách đăng ký từng lớp tín chỉ
→ ChuanBiMangTraCuuDangKy()
→ Mảng TraCuuDangKy (node, lopTinChi, viTriLopTinChi)
→ Merge Sort theo MASV, rồi theo MALOPTC
→ DS_LTC.dsTraCuu
→ Dùng tìm kiếm nhị phân các đăng ký của sinh viên
~~~

Hai mảng tra cứu lưu địa chỉ của node hoặc đối tượng gốc. Khi thêm hoặc xóa dữ liệu, backend cập nhật mảng và các biến đếm liên quan.

Mã nguồn [main.cpp](frontend/qt/main.cpp#L23), [XuLyTep.cpp](backend/src/file/XuLyTep.cpp), [HamSinhVien.cpp](backend/src/functions/HamSinhVien.cpp#L79), [HamDangKy.cpp](backend/src/functions/HamDangKy.cpp#L14).

## 2. Trang chủ – Dashboard

### 2.1. Hiển thị số lượng thống kê

~~~text
dsLop.soLuongTraCuu → Tổng số sinh viên
dsLop.n            → Tổng số lớp hành chính
dsMonHoc.soMonHoc  → Tổng số môn học
dsLTC.n            → Tổng số lớp tín chỉ
→ Qt hiển thị 4 ô thống kê
~~~

Các số lượng đã được duy trì khi cập nhật dữ liệu.

### 2.2. Hiển thị các lớp tín chỉ đã hủy

~~~text
DS_LTC.nodes
→ LayLopCanChuYTiepTheo()
→ Duyệt từ viTri hiện tại, kiểm tra HUYLOP == true
→ Trả từng con trỏ lớp tín chỉ
→ Qt while
→ Hiển thị từng dòng trên Dashboard
~~~

Hàm trả `nullptr` khi hết lớp. Biến `viTri` được truyền bằng tham chiếu để lần gọi sau duyệt tiếp.

Backend trả từng lớp bằng `const Loptinchi*` và không cấp phát mảng trung gian cho bảng này.

Mã nguồn [HamLopTinChi.cpp](backend/src/functions/HamLopTinChi.cpp#L293), [AcademicPages.cpp](frontend/qt/AcademicPages.cpp#L133).

## 3. Trang môn học

### 3.1. In và lọc danh sách tăng dần theo mã môn

~~~text
Từ khóa + số tín chỉ lý thuyết + số tín chỉ thực hành
→ LocMonHoc()
→ LocMonHocTheoMa()
→ Duyệt cây theo LNR
→ MonHocPhuHopBoLoc()
→ Mảng con trỏ kết quả treeMH*
→ Qt phân trang và hiển thị
~~~

Cây môn học được tổ chức theo `MAMH`. Duyệt LNR (trái → gốc → phải) đưa ra thứ tự mã tăng dần. Trong lúc duyệt, backend chỉ giữ địa chỉ của môn thỏa điều kiện lọc.

### 3.2. In và lọc theo tên môn tăng dần hoặc giảm dần

~~~text
Cây nhị phân tìm kiếm
→ LayDanhSachMonHoc()
→ ChepMonHocTheoMa() → Duyệt LNR
→ Mảng con trỏ treeMH*
→ SapXepConTroMonHocTheoTen()
→ Merge Sort theo TENMH, nếu trùng tên thì so MAMH
→ Giữ mảng trong dsMonHoc.theoTen
→ LocMonHoc()
→ Duyệt xuôi hoặc ngược + kiểm tra điều kiện lọc
→ Mảng con trỏ kết quả
→ Qt phân trang và hiển thị
~~~

`dsMonHoc.theoTen` được tạo khi lần đầu cần sắp theo tên. Lần sau có thể dùng lại nếu mảng còn hợp lệ. Tăng dần đọc từ đầu mảng, giảm dần đọc từ cuối mảng.

Hai trường hợp tìm theo mã hoặc tên đều được thực hiện ở backend. Bộ lọc tín chỉ lý thuyết và thực hành kết hợp với từ khóa khi bấm Lọc.

Mã nguồn [HamMonHoc.cpp](backend/src/functions/HamMonHoc.cpp#L250), [CatalogPages.cpp](frontend/qt/CatalogPages.cpp#L390).

## 4. Trang lớp hành chính và sinh viên

### 4.1. In và tìm kiếm danh sách lớp hành chính

~~~text
DS_LOP.nodes
→ LocLop()
→ Duyệt tuyến tính
→ Kiểm tra từ khóa theo MALOP hoặc TENLOP
→ Mảng kết quả Lop*
→ Qt phân trang và hiển thị
~~~

Mỗi ô kết quả chứa mã lớp, tên lớp và số sinh viên. Con trỏ `dssv` của bản sao kết quả được đặt `nullptr`.

### 4.2. In và tìm kiếm sinh viên theo tên

~~~text
Click đúp vào lớp
→ Truyền mã lớp và từ khóa
→ LocSinhVien()
→ TimLop()
→ Danh sách liên kết đơn đã tăng dần theo tên
→ Duyệt trực tiếp từng node
→ Kiểm tra từ khóa theo MASV hoặc họ tên
→ Mảng con trỏ kết quả PTRSV*
→ Qt phân trang và hiển thị
~~~

Danh sách gốc duy trì thứ tự tên bằng thuật toán chèn có thứ tự. Vì vậy, ở lần in theo tên, chỉ cần duyệt danh sách liên kết và lọc.

### 4.3. In sinh viên tăng dần hoặc giảm dần theo mã

~~~text
Mã lớp
→ LaySinhVienTheoMa()
→ Nếu chưa có mảng phù hợp - gọi LayDanhSachSinhVien()
→ Duyệt danh sách liên kết
→ Mảng con trỏ PTRSV*
→ SapXepConTroSinhVienTheoMa()
→ Merge Sort theo MASV
→ Giữ mảng trong dsLop.dsTheoMa
→ LocSinhVien()
→ Duyệt xuôi hoặc ngược + kiểm tra từ khóa
→ Mảng con trỏ kết quả
→ Qt phân trang và hiển thị
~~~

`dsLop.dsTheoMa` giữ thứ tự mã của một lớp đang xem. Khi đổi chiều sắp xếp, chương trình tận dụng lại mảng. Node sinh viên gốc vẫn được nối theo thứ tự tên.

Mã nguồn [HamLop.cpp](backend/src/functions/HamLop.cpp#L141), [HamSinhVien.cpp](backend/src/functions/HamSinhVien.cpp#L317), [CatalogPages.cpp](frontend/qt/CatalogPages.cpp#L390).

## 5. Trang lớp tín chỉ

### 5.1. In và lọc danh sách lớp tín chỉ

~~~text
DS_LTC.nodes + niên khóa + học kỳ + nhóm + từ khóa
→ LocLopTinChi()
→ Duyệt tuyến tính các lớp tín chỉ
→ Kiểm tra niên khóa, học kỳ, nhóm
→ Kiểm tra mã lớp, mã môn hoặc tên môn
→ Mảng con trỏ kết quả Loptinchi**
→ LayTenMonHoc() (lấy tên môn của dòng cần hiển thị)
→ Qt phân trang và hiển thị
~~~

`LayTenMonHoc()` tìm môn trong cây nhị phân tìm kiếm theo mã.

### 5.2. In sinh viên đã đăng ký một lớp tín chỉ

~~~text
Click đúp vào lớp tín chỉ → Lấy MALOPTC
→ BatDauDanhSachDangKy()
→ TimLopTinChiTheoMa()
→ Lấy con trỏ đầu danh sách đăng ký dssvdk
→ LayDongDangKyTiepTheo()
→ Lấy MASV của node đăng ký
→ TimSinhVienTheoMa() → Tìm nhị phân trên mảng tra cứu sinh viên
→ Lấy họ tên
→ Kiểm tra từ khóa (mã sinh viên hoặc họ tên)
→ Xác định trạng thái đăng ký
→ Qt while → Hiển thị từng sinh viên
~~~

Các trạng thái gồm Đang đăng ký, Đã hủy và Lớp đã hủy. Backend trả về từng dòng thông qua các tham số tham chiếu. Khi hết danh sách, hàm trả `false` để Qt dừng vòng lặp.

### 5.3. Hiển thị lớp thiếu sĩ số trước khi hủy

~~~text
Niên khóa + học kỳ
→ LayLopThieuSiSo()
→ Duyệt DS_LTC và xét các lớp chưa hủy trong kỳ
→ Kiểm tra soDangKyHieuLuc < SOSVMIN
→ Mảng con trỏ Loptinchi**
→ Tra tên môn học → Qt hiển thị bảng xem trước
→ Người dùng xác nhận
→ HuyVaLuuLopThieuSiSo()
→ HuyLopThieuSiSo() → Gán HUYLOP = true
→ GhiDanhSachLopTinChi()
→ Giải phóng mảng xem trước và làm mới giao diện
~~~

Mảng kết quả bảo toàn danh sách lớp đã được xem trước để khi người dùng xác nhận, backend thao tác đúng các lớp đó. Khi lớp bị hủy, lịch sử đăng ký trong lớp vẫn còn.

Mã nguồn [HamLopTinChi.cpp](backend/src/functions/HamLopTinChi.cpp#L197), [HamDangKy.cpp](backend/src/functions/HamDangKy.cpp#L240), [CatalogPages.cpp](frontend/qt/CatalogPages.cpp#L456).

## 6. Trang đăng ký học

### 6.1. Tìm và hiển thị thông tin sinh viên

~~~text
Nhập MASV
→ TimThongTinSinhVien()
→ TimSinhVienToanTruong()
→ TimViTriTraCuuSinhVien()
→ Tìm nhị phân trên DS_LOP.dsTraCuu
→ Lấy node sinh viên và viTriLop
→ Lấy thông tin sinh viên và mã lớp hành chính
→ Qt hiển thị
~~~

### 6.2. Hiển thị hai bảng đăng ký

~~~text
MASV + niên khóa + học kỳ
→ BatDauDuyetLopDangKy()
→ Tìm nhị phân vị trí đăng ký đầu tiên của sinh viên
→ LayDongLopDangKyTiepTheo()
→ Duyệt DS_LTC theo viTriLop
→ Lọc lớp đang mở trong đúng kỳ
→ Đối chiếu DS_LTC.dsTraCuu theo viTriDangKy
→ Trả từng lớp + cờ daDangKy
→ LayTenMonHoc() + TinhSoChoTrong()
→ Qt while
    ├── Bảng trái: các lớp đang mở
    └── Bảng phải: các lớp đã đăng ký còn hiệu lực
~~~

Ví dụ sinh viên SV01 đã đăng ký lớp 102, có ba lớp đang mở:

~~~text
Lớp 101 → daDangKy = false → Bảng trái
Lớp 102 → daDangKy = true  → Cả hai bảng
Lớp 103 → daDangKy = false → Bảng trái
Hết lớp → nullptr         → Qt dừng while
~~~

Backend tìm vị trí đăng ký đầu tiên một lần, rồi tiếp tục duyệt hai danh sách theo mã lớp tín chỉ. Mỗi lần gọi trả một lớp phù hợp. Hai bảng được dựng trong cùng một lượt duyệt, dùng lại mảng tra cứu hiện có.

`TinhSoChoTrong()` tính số chỗ còn trống từ sĩ số tối đa và số đăng ký còn hiệu lực.

Mã nguồn [HamSinhVien.cpp](backend/src/functions/HamSinhVien.cpp#L308), [HamDangKy.cpp](backend/src/functions/HamDangKy.cpp#L200), [AcademicPages.cpp](frontend/qt/AcademicPages.cpp#L841).

## 7. Trang nhập điểm

### 7.1. Hiển thị bảng nhập điểm

~~~text
Niên khóa + học kỳ + mã môn + nhóm
→ BatDauNhapDiem()
→ TimLopTinChi()
→ Cấp phát ba mảng trong BanNhapDiem
→ LayDongNhapDiemTiepTheo() (lặp đến hết danh sách)
    → Bỏ qua đăng ký đã hủy
    → Lưu con trỏ node và điểm vào bản nháp, tăng soDong
    → LayHoTenBangDiem() → Tìm nhị phân MASV
    → Trả vị trí dòng và thông tin sinh viên
    → Qt hiển thị một dòng và ô nhập điểm
~~~

Bản nháp chứa ba mảng:

| Mảng | Công dụng |
|---|---|
| `bangDiem` | Mảng `PTRDK*` chứa địa chỉ các node đăng ký gốc |
| `diemDangNhap` | Mảng chuỗi chứa điểm người dùng đang nhập |
| `dsDongDaSua` | Mảng số nguyên chứa chỉ số các dòng có điểm thay đổi |

Bản nháp cho phép hiển thị và chỉnh sửa điểm trước khi lưu. Những sinh viên đăng ký còn hiệu lực nhưng chưa có điểm vẫn xuất hiện trong bảng nhập.

**Khi người dùng nhập điểm và bấm Lưu**

~~~text
Hoàn tất nhập 1 ô điểm
→ SuaBanNhapDiem()
→ Cập nhật diemDangNhap và dsDongDaSua
→ Người dùng bấm Lưu điểm
→ LuuDiem()
→ Duyệt các dòng đã sửa
→ GhiDanhSachLopTinChi() với điểm mới
→ Gán điểm mới vào node đăng ký gốc
→ Cập nhật phiên bản điểm và đặt soDongDaSua = 0
~~~

### 7.2. In bảng điểm môn học

~~~text
Niên khóa + học kỳ + mã môn + nhóm
→ BatDauBangDiemIn()
→ TimLopTinChi()
→ Lấy con trỏ đầu danh sách đăng ký
→ LayDongDiemInTiepTheo()
→ Bỏ qua đăng ký đã hủy, giữ sinh viên có điểm hợp lệ hoặc chưa có điểm (-1)
→ LayHoTenBangDiem() → Tìm nhị phân MASV
→ Trả mã sinh viên, họ, tên, điểm
→ Qt while → Hiển thị từng dòng
~~~

Bảng in hiển thị các đăng ký còn hiệu lực. Sinh viên có điểm -1 được hiển thị với nội dung “Chưa có điểm”. Khi in, chương trình xử lý bản nháp chưa lưu thông qua hộp thoại xác nhận.

Mã nguồn [HamDiem.cpp](backend/src/functions/HamDiem.cpp#L85), [AcademicPages.cpp](frontend/qt/AcademicPages.cpp#L422).

## 8. Trang báo cáo điểm

### 8.1. Luồng gom điểm dùng chung

~~~text
Chọn mã lớp hành chính
→ LapBaoCaoDiem()
→ LaySinhVienTheoMa()
→ Dùng mảng con trỏ sinh viên tăng dần theo MASV
→ GomDiem()
→ Duyệt từng sinh viên trong lớp
→ TimViTriDangKyDauTien() tìm nhị phân
→ Duyệt liên tiếp các đăng ký của sinh viên trong mảng tra cứu
→ Bỏ lớp đã hủy, đăng ký đã hủy và điểm chưa hợp lệ
→ Xác định môn học và cột tương ứng
→ Gom điểm cao nhất của từng môn
→ Lập BaoCaoDiemLop
~~~

Trong quá trình gom, mảng `cotTheoLop` ghi nhớ vị trí cột cho mỗi lớp tín chỉ đã gặp. Nếu nhiều lớp tín chỉ cùng môn học, chúng sử dụng chung cột môn.

Kết quả `BaoCaoDiemLop` có các thành phần:

| Thành phần | Công dụng |
|---|---|
| `sinhVien` | Mảng các dòng, mỗi dòng có con trỏ đến node sinh viên và điểm trung bình |
| `cotDiem` | Mảng các cột môn học, mỗi cột chứa mã môn, số tín chỉ và mảng điểm theo dòng sinh viên |
| `soSinhVien`, `soCot` | Số dòng và số cột môn học thực tế |

### 8.2. In bảng điểm trung bình khóa học

~~~text
GomDiem()
→ Mỗi sinh viên, mỗi môn lấy điểm cao nhất
→ Cộng điểm × số tín chỉ của môn
→ Cộng số tín chỉ mỗi môn một lần
→ Tính diemTrungBinh
→ Lưu vào BaoCaoDiemLop.sinhVien
→ Qt hiển thị, định dạng một chữ số thập phân
~~~

Công thức:

~~~text
Điểm trung bình = Tổng (điểm cao nhất môn × số tín chỉ)
                  / Tổng số tín chỉ của các môn được tính
~~~

Ví dụ sinh viên có điểm Java 9 (3 tín chỉ) và SQL 8 (2 tín chỉ).

~~~text
Điểm trung bình = (9 × 3 + 8 × 2) / (3 + 2)
                = 43 / 5
                = 8.6
~~~

Nếu sinh viên học cải thiện từ điểm 7 lên 9 ở môn 3 tín chỉ, backend chỉ cộng phần chênh lệch `(9 - 7) × 3` vào tổng điểm có trọng số. Số tín chỉ môn đó vẫn được tính một lần.

### 8.3. In bảng điểm tổng kết

~~~text
GomDiem()
→ Xác định dòng sinh viên
→ Dùng cotTheoLop để tìm cột môn
→ So sánh điểm đang gặp với điểm cao nhất trong ô
→ Ghi điểm cao hơn vào cotDiem[cot].diem[dong]
→ Qt hiển thị từng dòng sinh viên và từng cột môn
~~~

Ví dụ:

| Mã SV | Họ tên | JAVA | SQL |
|---|---|---:|---:|
| SV01 | Nguyễn Văn An | 9 | 8 |
| SV02 | Trần Văn Bình | 7 | — |

Mỗi môn chỉ có một cột, điểm được giữ là điểm cao nhất hợp lệ. Môn chưa có điểm của sinh viên được hiển thị bằng dấu —.

### 8.4. Chuyển giữa hai bảng báo cáo

~~~text
Người dùng mở bảng trung bình hoặc tổng kết
→ LapBaoCaoDiem() + GomDiem() khi cần
→ Giữ BaoCaoDiemLop trong RAM
→ Chuyển sang bảng khác của cùng lớp
→ Đọc lại kết quả đã gom
→ Qt hiển thị
~~~

Kết quả được dùng chung cho hai bảng khi lớp đang chọn và các phiên bản dữ liệu liên quan còn phù hợp. Khi đổi lớp hoặc dữ liệu liên quan thay đổi, Qt yêu cầu backend lập lại báo cáo.

Mã nguồn [HamDiem.cpp](backend/src/functions/HamDiem.cpp#L241), [AcademicPages.cpp](frontend/qt/AcademicPages.cpp#L226).

## 9. Các combobox

### 9.1. Niên khóa

~~~text
DS_LTC.nodes
→ LayNienKhoa()
→ Lấy NIENKHOA
→ Mảng string
→ SapXepVaLoaiTrung()
→ Merge Sort giảm dần và loại trùng
→ Qt hiển thị Combobox
~~~

Trang lớp tín chỉ và Đăng ký học lấy các niên khóa có trong danh sách. Trang Nhập điểm chỉ lấy niên khóa có lớp chưa bị hủy.

### 9.2. Học kỳ

~~~text
Giá trị hợp lệ 1, 2, 3
→ Qt thêm vào Combobox
~~~

Mọi học kỳ hợp lệ đều được hiển thị. Trang lọc lớp tín chỉ có thêm lựa chọn Tất cả.

### 9.3. Nhóm lớp tín chỉ

~~~text
DS_LTC.nodes
→ LayNhom()
→ Lấy NHOM
→ Mảng int
→ Merge Sort tăng dần + loại trùng
→ Qt hiển thị Combobox
~~~

### 9.4. Môn học đang mở trong trang Nhập điểm

~~~text
DS_LTC.nodes
→ LayMaMonDangMo()
→ Lọc theo niên khóa, học kỳ và lớp chưa bị hủy
→ Mảng mã môn string*
→ Merge Sort tăng dần + loại trùng
→ Qt duyệt từng mã môn
→ LayTenMonHoc() → Tìm tên trong cây môn học
→ Qt hiển thị mã môn và tên môn
→ Gọi backend giải phóng mảng mã môn
~~~

Chỉ sử dụng một mảng mã môn. Tên môn được lấy từ cây môn học ngay lúc hiển thị.

### 9.5. Nhóm đang mở của một môn trong trang Nhập điểm

~~~text
Niên khóa + học kỳ + mã môn
→ LayNhomDangMo()
→ Duyệt DS_LTC, lọc đúng kỳ, đúng môn và lớp chưa bị hủy
→ Mảng int chứa nhóm
→ Merge Sort tăng dần
→ Qt hiển thị Combobox
~~~

### 9.6. Chọn lớp hành chính trong trang Báo cáo

~~~text
DS_LOP.nodes
→ LayLopTiepTheo()
→ Trả từng địa chỉ lớp gốc bằng const Lop*
→ Qt while → Thêm mã lớp và tên lớp vào Combobox
~~~

Đã bỏ mảng bản sao `Lop*` trung gian dùng cho combobox này.

### 9.7. Chọn môn học khi mở lớp tín chỉ

~~~text
Cây môn học
→ LocMonHoc() (thứ tự mặc định theo mã)
→ LocMonHocTheoMa() → Duyệt LNR
→ Mảng con trỏ kết quả treeMH*
→ Qt hiển thị mã và tên môn trong Combobox
→ Gọi backend giải phóng mảng
~~~

### 9.8. Chọn tín chỉ lý thuyết và thực hành khi lọc môn học

~~~text
Tập giá trị từ 0 đến 10 và lựa chọn Tất cả
→ Qt hiển thị hai Combobox
→ Khi bấm Lọc, truyền giá trị đã chọn vào LocMonHoc()
~~~

Mã nguồn [HamLopTinChi.cpp](backend/src/functions/HamLopTinChi.cpp#L335), [HamLop.cpp](backend/src/functions/HamLop.cpp#L136), [AcademicPages.cpp](frontend/qt/AcademicPages.cpp#L371), [CatalogPages.cpp](frontend/qt/CatalogPages.cpp#L145).

## 10. Phân trang và cập nhật bảng

### 10.1. Lọc và phân trang các bảng quản lý

~~~text
Người dùng mở bảng hoặc áp dụng tìm kiếm/bộ lọc
→ CatalogPage::rebuild()
→ Gọi LocLop(), LocSinhVien(), LocMonHoc() hoặc LocLopTinChi()
→ Backend trả mảng kết quả và số lượng
→ Qt giữ mảng kết quả
→ CatalogPage::render()
→ Tính vị trí đầu và cuối trang
→ Qt for → Hiển thị các dòng của trang hiện tại
~~~

| Bảng | Số dòng tối đa trên một trang |
|---|---:|
| Lớp hành chính và sinh viên | 15 |
| Môn học và lớp tín chỉ | 12 |

### 10.2. Khi chuyển trang của cùng bảng

~~~text
Mảng kết quả đang giữ trong RAM
→ Kiểm tra phiên bản dữ liệu
    ├── Còn hợp lệ → render()
    └── Có thay đổi → refresh() và lấy kết quả mới
→ Tính chỉ số đầu và cuối trang mới
→ Qt hiển thị
~~~

Khi mảng còn hợp lệ, thao tác chuyển trang dùng lại mảng đó. Khi gọi hàm lọc lại, Qt gọi backend giải phóng mảng cũ trước khi nhận mảng mới.

Ví dụ 35 sinh viên, mỗi trang 15 dòng:

~~~text
Trang 1 → mảng[0..14]
Trang 2 → mảng[15..29]
Trang 3 → mảng[30..34]
~~~

### 10.3. Khi chuyển giữa các trang và dữ liệu được cập nhật

~~~text
PhienBanDuLieu
→ Page::needsRefresh()
→ So sánh phiên bản hiện tại với phiên bản đã hiển thị
    ├── Đã thay đổi → Gọi backend lấy dữ liệu lại
    └── Còn hợp lệ  → Tái sử dụng kết quả đang giữ
→ Page::markRefreshed() sau khi nạp lại
~~~

Các phiên bản gồm `monHoc`, `danhSachLop`, `lopSinhVien`, `lopTinChi`, `dangKy` và `diem`. Mỗi trang theo dõi các phần dữ liệu mà nó phụ thuộc. Danh sách lớp và danh sách sinh viên có phiên bản riêng, nên khi sửa số điện thoại sinh viên, bảng lớp có thể tiếp tục dùng kết quả cũ.

### 10.4. Nút Tìm kiếm và Lọc

~~~text
Tìm kiếm → Lấy từ khóa → Gọi hàm lọc theo từ khóa
Lọc      → Lấy từ khóa + các điều kiện đã chọn → Gọi hàm lọc
Đổi thứ tự sắp xếp → Gọi hàm lấy danh sách theo thứ tự mới
→ Qt hiển thị lại từ trang đầu
~~~

Trang môn học và lớp tín chỉ chỉ áp dụng bộ lọc khi bấm nút Lọc. Trang lớp/sinh viên còn hỗ trợ tìm bằng Enter, và việc xóa từ khóa ở các ô tìm kiếm tương ứng có thể khôi phục danh sách đầy đủ.

Mã nguồn [CatalogPages.cpp](frontend/qt/CatalogPages.cpp#L390), [Widgets.cpp](frontend/qt/Widgets.cpp#L453).

## 11. Tóm tắt các cách lấy dữ liệu

### Dùng vòng while, backend trả từng dòng

~~~text
Dữ liệu gốc → Hàm backend lấy dòng tiếp theo
→ Trả kết quả và cập nhật vị trí
→ Qt while → Hiển thị
~~~

| Chức năng | Hàm lấy từng dòng |
|---|---|
| Dashboard – lớp tín chỉ đã hủy | `LayLopCanChuYTiepTheo()` |
| Danh sách sinh viên đăng ký lớp tín chỉ | `LayDongDangKyTiepTheo()` |
| Hai bảng đăng ký học | `LayDongLopDangKyTiepTheo()` |
| In bảng điểm môn học | `LayDongDiemInTiepTheo()` |
| Combobox chọn lớp báo cáo | `LayLopTiepTheo()` |

Những chức năng này hiển thị theo thứ tự duyệt của dữ liệu gốc, tiết kiệm việc cấp phát mảng kết quả rồi duyệt lại.

### Dùng mảng kết quả để phân trang, sắp xếp hoặc xử lý tiếp

~~~text
Dữ liệu gốc → Backend lọc hoặc sắp xếp
→ Mảng động + số lượng
→ Qt duyệt hoặc phân trang
→ Gọi backend giải phóng khi hết dùng
~~~

| Chức năng | Kiểu mảng |
|---|---|
| Lọc lớp hành chính | `Lop*` |
| Lọc sinh viên | `PTRSV*` |
| Lọc môn học | `treeMH*` |
| Lọc lớp tín chỉ | `Loptinchi**` |
| Xem trước lớp thiếu sĩ số | `Loptinchi**` |
| Nhập điểm | `PTRDK*` trong bản nháp |
| Combobox niên khóa và mã môn đang mở | `string*` |
| Combobox nhóm | `int*` |
| Báo cáo điểm | `BaoCaoDiemLop` với mảng dòng, cột và điểm |

### Nhớ cách đọc kiểu con trỏ khi báo cáo

~~~cpp
typedef nodeSV* PTRSV;

PTRSV* ketQua = new PTRSV[40];
~~~

`PTRSV` tương đương `nodeSV*`. Vì vậy, `PTRSV*` tương đương `nodeSV**`.

~~~text
ketQua → Đầu mảng 40 ô
           [0] → Node sinh viên gốc
           [1] → Node sinh viên gốc
           ...
          [39] → Node sinh viên gốc
~~~

Cấp phát mảng chứa địa chỉ giúp tiết kiệm việc sao chép toàn bộ thông tin. Khi giải phóng mảng con trỏ bằng `delete[]`, các ô mảng được giải phóng. Các node gốc vẫn thuộc danh sách và có vòng đời do backend quản lý.

### Cách trình bày một chức năng khi thầy hỏi

Đi theo 5 ý:

1. Dữ liệu đầu vào là gì?
2. Backend gọi hàm tìm kiếm hoặc duyệt nào?
3. Kết quả được trả từng dòng hay giữ bằng mảng động?
4. Qt dùng vòng lặp nào để hiển thị?
5. Vì sao cách đó phù hợp với chức năng?

Các hàm nghiệp vụ, tìm kiếm nhị phân, lọc, Merge Sort, gom điểm và quản lý mảng đều nằm trong backend C++. Qt lấy thông tin người dùng nhập, gọi các hàm backend và dựng giao diện.
