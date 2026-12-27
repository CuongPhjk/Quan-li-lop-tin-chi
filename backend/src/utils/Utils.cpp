#include "../KhaiBao.h"

#include <ctime>
#include <sstream>
#include <string>

namespace {

// ==========================================
// BẢNG TRA VÀ HÀM BỔ TRỢ XỬ LÝ TIẾNG VIỆT
// ==========================================

const int SO_CHU = 33;
const int SO_DAU = 6;

constexpr char32_t CHU_THUONG[SO_CHU][SO_DAU] = {
    {U'a', U'à', U'ả', U'ã', U'á', U'ạ'}, {U'ă', U'ằ', U'ẳ', U'ẵ', U'ắ', U'ặ'},
    {U'â', U'ầ', U'ẩ', U'ẫ', U'ấ', U'ậ'}, {U'b'}, {U'c'}, {U'd'}, {U'đ'},
    {U'e', U'è', U'ẻ', U'ẽ', U'é', U'ẹ'}, {U'ê', U'ề', U'ể', U'ễ', U'ế', U'ệ'},
    {U'f'}, {U'g'}, {U'h'},
    {U'i', U'ì', U'ỉ', U'ĩ', U'í', U'ị'},
    {U'j'}, {U'k'}, {U'l'}, {U'm'}, {U'n'},
    {U'o', U'ò', U'ỏ', U'õ', U'ó', U'ọ'}, {U'ô', U'ồ', U'ổ', U'ỗ', U'ố', U'ộ'},
    {U'ơ', U'ờ', U'ở', U'ỡ', U'ớ', U'ợ'},
    {U'p'}, {U'q'}, {U'r'}, {U's'}, {U't'},
    {U'u', U'ù', U'ủ', U'ũ', U'ú', U'ụ'}, {U'ư', U'ừ', U'ử', U'ữ', U'ứ', U'ự'},
    {U'v'}, {U'w'}, {U'x'},
    {U'y', U'ỳ', U'ỷ', U'ỹ', U'ý', U'ỵ'}, {U'z'}};

constexpr char32_t CHU_HOA[SO_CHU][SO_DAU] = {
    {U'A', U'À', U'Ả', U'Ã', U'Á', U'Ạ'}, {U'Ă', U'Ằ', U'Ẳ', U'Ẵ', U'Ắ', U'Ặ'},
    {U'Â', U'Ầ', U'Ẩ', U'Ẫ', U'Ấ', U'Ậ'}, {U'B'}, {U'C'}, {U'D'}, {U'Đ'},
    {U'E', U'È', U'Ẻ', U'Ẽ', U'É', U'Ẹ'}, {U'Ê', U'Ề', U'Ể', U'Ễ', U'Ế', U'Ệ'},
    {U'F'}, {U'G'}, {U'H'},
    {U'I', U'Ì', U'Ỉ', U'Ĩ', U'Í', U'Ị'},
    {U'J'}, {U'K'}, {U'L'}, {U'M'}, {U'N'},
    {U'O', U'Ò', U'Ỏ', U'Õ', U'Ó', U'Ọ'}, {U'Ô', U'Ồ', U'Ổ', U'Ỗ', U'Ố', U'Ộ'},
    {U'Ơ', U'Ờ', U'Ở', U'Ỡ', U'Ớ', U'Ợ'},
    {U'P'}, {U'Q'}, {U'R'}, {U'S'}, {U'T'},
    {U'U', U'Ù', U'Ủ', U'Ũ', U'Ú', U'Ụ'}, {U'Ư', U'Ừ', U'Ử', U'Ữ', U'Ứ', U'Ự'},
    {U'V'}, {U'W'}, {U'X'},
    {U'Y', U'Ỳ', U'Ỷ', U'Ỹ', U'Ý', U'Ỵ'}, {U'Z'}};

// Mỗi mã Unicode trỏ tới (chỉ số chữ * SO_DAU + chỉ số dấu + 1).
// Giá trị 0 nghĩa là ký tự không thuộc bảng chữ cái đang sử dụng.
constexpr int SO_MA_CHU_CAI = 0x1EFA;

struct BangTraChuCai {
    unsigned char viTri[SO_MA_CHU_CAI]{};
};

constexpr BangTraChuCai TaoBangTraChuCai() {
    BangTraChuCai bang{};
    for (int chu = 0; chu < SO_CHU; ++chu) {
        for (int dau = 0; dau < SO_DAU; ++dau) {
            if (CHU_THUONG[chu][dau] == 0) continue;
            int viTri = chu * SO_DAU + dau + 1;
            bang.viTri[CHU_THUONG[chu][dau]] = static_cast<unsigned char>(viTri);
            bang.viTri[CHU_HOA[chu][dau]] = static_cast<unsigned char>(viTri);
        }
    }
    return bang;
}

constexpr BangTraChuCai BANG_TRA_CHU_CAI = TaoBangTraChuCai();

// Read one UTF-8 code point; consume invalid bytes separately for deterministic fallback.
unsigned int DocMaUtf8(const string& chuoi, size_t& viTri) {
    unsigned char dau = static_cast<unsigned char>(chuoi[viTri++]);
    if (dau < 0x80) return dau;
    int them = 0;
    unsigned int ma = 0;
    if (dau >= 0xC2 && dau <= 0xDF) { them = 1; ma = dau & 0x1F; }
    else if (dau >= 0xE0 && dau <= 0xEF) { them = 2; ma = dau & 0x0F; }
    else if (dau >= 0xF0 && dau <= 0xF4) { them = 3; ma = dau & 0x07; }
    else return dau;
    if (viTri + them > chuoi.size()) return dau;
    for (int i = 0; i < them; ++i) {
        unsigned char byte = static_cast<unsigned char>(chuoi[viTri + i]);
        if ((byte & 0xC0) != 0x80) return dau;
        ma = (ma << 6) | (byte & 0x3F);
    }
    if ((them == 2 && ma < 0x800) || (them == 3 && ma < 0x10000)
        || ma > 0x10FFFF || (ma >= 0xD800 && ma <= 0xDFFF)) {
        return dau;
    }
    viTri += them;
    return ma;
}

// Đọc một chữ cái cùng các dấu kết hợp của tiếng Việt nếu có.
// viTri luôn tiến qua ký tự đã đọc, kể cả khi không có trong bảng tra.
bool DocChuCai(const string& tu, size_t& viTri, int& chu, int& dau, unsigned int& ma) {
    size_t batDau = viTri;
    ma = DocMaUtf8(tu, viTri);
    if (ma >= SO_MA_CHU_CAI || (ma >= 0x80 && viTri - batDau == 1)) return false;

    int muc = BANG_TRA_CHU_CAI.viTri[ma];
    if (muc == 0) return false;
    chu = (muc - 1) / SO_DAU;
    dau = (muc - 1) % SO_DAU;

    // Các dấu Unicode kết hợp được hỗ trợ đều bắt đầu bằng byte 0xCC.
    while (viTri < tu.size() && static_cast<unsigned char>(tu[viTri]) == 0xCC) {
        size_t tiep = viTri;
        unsigned int maDau = DocMaUtf8(tu, tiep);
        bool laNguyenAm = chu == 0 || chu == 1 || chu == 2 || chu == 7
            || chu == 8 || chu == 12 || chu == 18 || chu == 19 || chu == 20
            || chu == 26 || chu == 27 || chu == 31;
        if (laNguyenAm && maDau == 0x300) dau = 1;
        else if (laNguyenAm && maDau == 0x309) dau = 2;
        else if (laNguyenAm && maDau == 0x303) dau = 3;
        else if (laNguyenAm && maDau == 0x301) dau = 4;
        else if (laNguyenAm && maDau == 0x323) dau = 5;
        else if (maDau == 0x306 && chu == 0) chu = 1;
        else if (maDau == 0x302 && chu == 0) chu = 2;
        else if (maDau == 0x302 && chu == 7) chu = 8;
        else if (maDau == 0x302 && chu == 18) chu = 19;
        else if (maDau == 0x31B && chu == 18) chu = 20;
        else if (maDau == 0x31B && chu == 26) chu = 27;
        else break;
        viTri = tiep;
    }
    return true;
}

unsigned int DocTrongSoChu(const string& chuoi, size_t& viTri, int& dau) {
    int chu;
    unsigned int ma;
    dau = 0;
    if (DocChuCai(chuoi, viTri, chu, dau, ma)) {
        return 0x100 + chu;
    }
    return ma < 0x80 ? ma : 0x10000 + ma;
}

// Chữ cái trong hai bảng đều thuộc phạm vi UTF-8 dài từ 1 đến 3 byte.
void ThemChuCaiUtf8(string& ketQua, char32_t ma) {
    if (ma < 0x80) {
        ketQua.push_back(static_cast<char>(ma));
    } else if (ma < 0x800) {
        ketQua.push_back(static_cast<char>(0xC0 | (ma >> 6)));
        ketQua.push_back(static_cast<char>(0x80 | (ma & 0x3F)));
    } else {
        ketQua.push_back(static_cast<char>(0xE0 | (ma >> 12)));
        ketQua.push_back(static_cast<char>(0x80 | ((ma >> 6) & 0x3F)));
        ketQua.push_back(static_cast<char>(0x80 | (ma & 0x3F)));
    }
}

string ChuyenKieuChu(const string& chuoi, bool hoa) {
    string ketQua;
    ketQua.reserve(chuoi.size());
    for (size_t i = 0; i < chuoi.size();) {
        size_t batDau = i;
        int chu, dau;
        unsigned int ma;
        if (DocChuCai(chuoi, i, chu, dau, ma)) {
            ThemChuCaiUtf8(ketQua, hoa ? CHU_HOA[chu][dau] : CHU_THUONG[chu][dau]);
        } else {
            ketQua.append(chuoi, batDau, i - batDau);
        }
    }
    return ketQua;
}

// ==========================================
// HỖ TRỢ XỬ LÝ KHOẢNG TRẮNG
// ==========================================

bool LaKhoangTrangAscii(unsigned char kyTu) {
    return kyTu == ' '
        || kyTu == '\t'
        || kyTu == '\n'
        || kyTu == '\r'
        || kyTu == '\f'
        || kyTu == '\v';
}

// ==========================================
// HỖ TRỢ XỬ LÝ NIÊN KHÓA
// ==========================================

constexpr int THANG_BAT_DAU_NIEN_KHOA = 8;

bool TachNienKhoa(
    const string& nienKhoa,
    int& namBatDau,
    int& namKetThuc
) {
    if (nienKhoa.size() != 9 || nienKhoa[4] != '-') {
        return false;
    }

    namBatDau = 0;
    namKetThuc = 0;
    for (int i = 0; i < 4; ++i) {
        char kyTuNamDau = nienKhoa[i];
        char kyTuNamCuoi = nienKhoa[i + 5];
        if (kyTuNamDau < '0' || kyTuNamDau > '9'
            || kyTuNamCuoi < '0' || kyTuNamCuoi > '9') {
            return false;
        }
        namBatDau = namBatDau * 10 + (kyTuNamDau - '0');
        namKetThuc = namKetThuc * 10 + (kyTuNamCuoi - '0');
    }
    return true;
}

int LayNamBatDauNienKhoaHienTai() {
    std::time_t bayGio = std::time(nullptr);
    std::tm thoiGianDiaPhuong{};
#ifdef _WIN32
    localtime_s(&thoiGianDiaPhuong, &bayGio);
#else
    localtime_r(&bayGio, &thoiGianDiaPhuong);
#endif
    int namHienTai = thoiGianDiaPhuong.tm_year + 1900;
    int thangHienTai = thoiGianDiaPhuong.tm_mon + 1;
    return thangHienTai >= THANG_BAT_DAU_NIEN_KHOA
        ? namHienTai : namHienTai - 1;
}

}  // namespace

// ==========================================
// CHUẨN HÓA, SO SÁNH VÀ TÌM KIẾM CHUỖI
// ==========================================

string XoaKhoangTrangDauCuoi(const string& chuoi) {
    size_t batDau = 0;
    while (batDau < chuoi.size()
           && LaKhoangTrangAscii(
               static_cast<unsigned char>(chuoi[batDau])
           )) {
        ++batDau;
    }

    size_t ketThuc = chuoi.size();
    while (ketThuc > batDau
           && LaKhoangTrangAscii(
               static_cast<unsigned char>(chuoi[ketThuc - 1])
           )) {
        --ketThuc;
    }
    return chuoi.substr(batDau, ketThuc - batDau);
}

string XoaKhoangTrangThua(const string& chuoi) {
    string ketQua;
    ketQua.reserve(chuoi.size());
    bool coKhoangTrang = false;
    for (size_t i = 0; i < chuoi.size(); ++i) {
        char kyTu = chuoi[i];
        if (LaKhoangTrangAscii(static_cast<unsigned char>(kyTu))) {
            coKhoangTrang = !ketQua.empty();
        } else {
            if (coKhoangTrang) ketQua.push_back(' ');
            ketQua.push_back(kyTu);
            coKhoangTrang = false;
        }
    }
    return ketQua;
}

string ChuyenThanhChuHoa(const string& chuoi) {
    return ChuyenKieuChu(chuoi, true);
}

string ChuyenThanhChuThuong(const string& chuoi) {
    return ChuyenKieuChu(chuoi, false);
}

string ChuanHoaMa(const string& ma) {
    return ChuyenThanhChuHoa(XoaKhoangTrangDauCuoi(ma));
}

string ChuanHoaHoTen(const string& hoTen) {
    string daCat = XoaKhoangTrangThua(hoTen);
    string ketQua;
    ketQua.reserve(daCat.size());
    bool dauTu = true;
    for (size_t i = 0; i < daCat.size();) {
        size_t batDau = i;
        int chu, dau;
        unsigned int ma;
        if (DocChuCai(daCat, i, chu, dau, ma)) {
            ThemChuCaiUtf8(ketQua, dauTu ? CHU_HOA[chu][dau] : CHU_THUONG[chu][dau]);
            dauTu = false;
        } else {
            ketQua.append(daCat, batDau, i - batDau);
            dauTu = ma == ' ';
        }
    }
    return ketQua;
}

int SoSanhKhongPhanBietHoaThuong(const string& chuoi1, const string& chuoi2) {
    size_t i = 0, j = 0;
    int soSanhDau = 0;
    while (i < chuoi1.size() && j < chuoi2.size()) {
        int dau1, dau2;
        unsigned int chu1 = DocTrongSoChu(chuoi1, i, dau1);
        unsigned int chu2 = DocTrongSoChu(chuoi2, j, dau2);
        if (chu1 != chu2) return chu1 < chu2 ? -1 : 1;
        if (soSanhDau == 0 && dau1 != dau2) soSanhDau = dau1 < dau2 ? -1 : 1;
    }
    if (i < chuoi1.size()) return 1;
    if (j < chuoi2.size()) return -1;
    return soSanhDau;
}

bool ChuaTuKhoa(const string& noiDung, const string& tuKhoa) {
    return tuKhoa.empty() || ChuyenThanhChuThuong(noiDung).find(tuKhoa) != string::npos;
}

// ==========================================
// KIỂM TRA VÀ ĐẾM KÝ TỰ UTF-8
// ==========================================

bool LaChuoiUtf8HopLe(const string& chuoi) {
    const unsigned char* duLieu = reinterpret_cast<const unsigned char*>(chuoi.data());
    size_t viTri = 0;

    while (viTri < chuoi.size()) {
        unsigned char byteDau = duLieu[viTri];
        if (byteDau <= 0x7F) {
            ++viTri;
            continue;
        }

        size_t soByte = 0;
        unsigned char byteHaiNhoNhat = 0x80;
        unsigned char byteHaiLonNhat = 0xBF;
        if (byteDau >= 0xC2 && byteDau <= 0xDF) {
            soByte = 2;
        } else if (byteDau == 0xE0) {
            soByte = 3;
            byteHaiNhoNhat = 0xA0;
        } else if (byteDau >= 0xE1 && byteDau <= 0xEC) {
            soByte = 3;
        } else if (byteDau == 0xED) {
            soByte = 3;
            byteHaiLonNhat = 0x9F;
        } else if (byteDau >= 0xEE && byteDau <= 0xEF) {
            soByte = 3;
        } else if (byteDau == 0xF0) {
            soByte = 4;
            byteHaiNhoNhat = 0x90;
        } else if (byteDau >= 0xF1 && byteDau <= 0xF3) {
            soByte = 4;
        } else if (byteDau == 0xF4) {
            soByte = 4;
            byteHaiLonNhat = 0x8F;
        } else {
            return false;
        }

        if (viTri + soByte > chuoi.size()
            || duLieu[viTri + 1] < byteHaiNhoNhat
            || duLieu[viTri + 1] > byteHaiLonNhat) {
            return false;
        }
        for (size_t i = 2; i < soByte; ++i) {
            if (duLieu[viTri + i] < 0x80 || duLieu[viTri + i] > 0xBF) {
                return false;
            }
        }
        viTri += soByte;
    }
    return true;
}

std::size_t DemSoKyTuUtf8(const string& chuoi) {
    std::size_t soKyTu = 0;
    for (size_t i = 0; i < chuoi.size(); ++i) {
        unsigned char byte = static_cast<unsigned char>(chuoi[i]);
        if ((byte & 0xC0) != 0x80) {
            ++soKyTu;
        }
    }
    return soKyTu;
}

// ==========================================
// CHUYỂN ĐỔI VÀ TÁCH DỮ LIỆU
// ==========================================

bool ChuyenSangSoNguyen(const string& chuoi, int& ketQua) {
    istringstream duLieu(chuoi);
    int so;
    char kyTuDu;
    if (!(duLieu >> so) || (duLieu >> kyTuDu)) return false;
    ketQua = so;
    return true;
}

int TachChuoiDemCot(
    const string& chuoi, char kyTuPhanCach, string dsKetQua[], int sucChua
) {
    if (dsKetQua == nullptr || sucChua <= 0) return -1;

    int soCot = 0;
    size_t viTriBatDau = 0;
    for (size_t i = 0; i <= chuoi.size(); ++i) {
        if (i < chuoi.size() && chuoi[i] != kyTuPhanCach) continue;
        if (soCot >= sucChua) return -1;
        dsKetQua[soCot++].assign(chuoi, viTriBatDau, i - viTriBatDau);
        viTriBatDau = i + 1;
    }
    return soCot;
}

bool TachChuoi(
    const string& chuoi, char kyTuPhanCach, string dsKetQua[], int soPhanTu
) {
    return soPhanTu > 0 && TachChuoiDemCot(chuoi, kyTuPhanCach, dsKetQua, soPhanTu) == soPhanTu;
}

// ==========================================
// KIỂM TRA ĐỊNH DẠNG MÃ, LỚP VÀ SINH VIÊN
// ==========================================

bool MaHopLe(string ma, int doDaiToiDa, bool daChuanHoa) {
    if (!daChuanHoa) ma = XoaKhoangTrangDauCuoi(ma);
    if (ma.empty() || doDaiToiDa <= 0
        || static_cast<int>(ma.size()) > doDaiToiDa) {
        return false;
    }
    for (size_t i = 0; i < ma.size(); ++i) {
        char kyTu = ma[i];
        bool laChu = (kyTu >= 'A' && kyTu <= 'Z')
            || (kyTu >= 'a' && kyTu <= 'z');
        bool laSo = kyTu >= '0' && kyTu <= '9';
        if (!laChu && !laSo && kyTu != '-' && kyTu != '_') {
            return false;
        }
    }
    return true;
}

bool TenLopHopLe(const string& tenLop, string& loi) {
    if (tenLop.empty()
        || DemSoKyTuUtf8(tenLop) > 50
        || tenLop.find('|') != string::npos) {
        loi = "Tên lớp không hợp lệ, tối đa 50 ký tự và không chứa |.";
        return false;
    }
    return true;
}

bool MaSinhVienHopLe(string maSV, bool daChuanHoa) {
    if (!daChuanHoa) maSV = ChuanHoaMa(maSV);
    if (maSV.empty() || maSV.size() > 15) {
        return false;
    }
    for (size_t i = 0; i < maSV.size(); ++i) {
        char kyTu = maSV[i];
        if (!((kyTu >= 'A' && kyTu <= 'Z')
              || (kyTu >= '0' && kyTu <= '9'))) {
            return false;
        }
    }
    return true;
}

bool SoDienThoaiHopLe(string soDienThoai, bool daChuanHoa) {
    if (!daChuanHoa) soDienThoai = XoaKhoangTrangDauCuoi(soDienThoai);
    if (soDienThoai.size() < 9 || soDienThoai.size() > 11 || soDienThoai.front() != '0') {
        return false;
    }
    for (size_t i = 0; i < soDienThoai.size(); ++i) {
        char kyTu = soDienThoai[i];
        if (kyTu < '0' || kyTu > '9') {
            return false;
        }
    }
    return true;
}

bool PhaiHopLe(string phai, bool daChuanHoa) {
    if (!daChuanHoa) phai = ChuanHoaHoTen(phai);
    return phai == "Nam" || phai == u8"Nữ";
}

// ==========================================
// XỬ LÝ NIÊN KHÓA VÀ KIỂM TRA LỚP TÍN CHỈ
// ==========================================

bool NienKhoaHopLe(const string& nienKhoa) {
    int namBatDau = 0;
    int namKetThuc = 0;
    return TachNienKhoa(nienKhoa, namBatDau, namKetThuc)
        && namBatDau > 0 && namKetThuc == namBatDau + 1;
}

string NienKhoaHienTai() {
    int namBatDau = LayNamBatDauNienKhoaHienTai();
    return std::to_string(namBatDau) + "-" + std::to_string(namBatDau + 1);
}

bool HocKyHopLe(int hocKy) {
    return hocKy >= 1 && hocKy <= 3;
}

bool NhomHopLe(int nhom) {
    return nhom > 0;
}

bool SiSoHopLe(int soSVMin, int soSVMax) {
    return soSVMin > 0 && soSVMin <= soSVMax;
}

// ==========================================
// KIỂM TRA ĐIỂM
// ==========================================

bool DiemHopLe(float diem) {
    return diem >= 0.0F && diem <= 10.0F;
}
