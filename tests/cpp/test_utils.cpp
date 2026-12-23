#include <cassert>
#include "../../backend/src/KhaiBao.h"
#include "../../backend/src/utils/MergeSort.h"

int main() {
    assert(SoSanhKhongPhanBietHoaThuong(u8"Bảo", u8"Bình") < 0);
    assert(SoSanhKhongPhanBietHoaThuong(u8"Bình", u8"Bảo") > 0);
    assert(SoSanhKhongPhanBietHoaThuong("Ban", u8"Bào") < 0);
    assert(SoSanhKhongPhanBietHoaThuong(u8"Bà", "Ban") < 0);
    assert(SoSanhKhongPhanBietHoaThuong("", "A") < 0);
    assert(SoSanhKhongPhanBietHoaThuong("A", "") > 0);
    assert(SoSanhKhongPhanBietHoaThuong("", "") == 0);
    string bangChu[] = {"a", u8"ă", u8"â", "b", "c", "d", u8"đ",
        "e", u8"ê", "f", "g", "h", "i", "j", "k", "l", "m", "n",
        "o", u8"ô", u8"ơ", "p", "q", "r", "s", "t", "u", u8"ư", "v", "w", "x", "y", "z"};
    for (int i = 0; i < 33; ++i) {
        assert(SoSanhKhongPhanBietHoaThuong(bangChu[i], ChuyenThanhChuHoa(bangChu[i])) == 0);
        for (int j = i + 1; j < 33; ++j)
            assert(SoSanhKhongPhanBietHoaThuong(bangChu[i], bangChu[j]) < 0);
    }
    string dau[] = {"a", u8"à", u8"ả", u8"ã", u8"á", u8"ạ"};
    for (int i = 0; i < 6; ++i) {
        assert(ChuyenThanhChuThuong(ChuyenThanhChuHoa(dau[i])) == dau[i]);
        for (int j = i + 1; j < 6; ++j)
            assert(SoSanhKhongPhanBietHoaThuong(dau[i], dau[j]) < 0);
    }
    assert(SoSanhKhongPhanBietHoaThuong(u8"BA\u0309O", u8"Bảo") == 0);
    assert(SoSanhKhongPhanBietHoaThuong(u8"BI\u0300NH", u8"Bình") == 0);
    assert(SoSanhKhongPhanBietHoaThuong(u8"a\u0323\u0302", u8"ậ") == 0);
    assert(SoSanhKhongPhanBietHoaThuong(u8"a\u0302\u0323", u8"ậ") == 0);
    assert(SoSanhKhongPhanBietHoaThuong(u8"ĐẶNG", u8"đặng") == 0);
    assert(ChuyenThanhChuHoa(u8"đặng bảo bình ươ") == u8"ĐẶNG BẢO BÌNH ƯƠ");
    assert(ChuyenThanhChuThuong(u8"ĐẶNG BẢO BÌNH ƯƠ") == u8"đặng bảo bình ươ");
    assert(ChuanHoaHoTen(u8"  đẶNG   bẢo   BÌNH ") == u8"Đặng Bảo Bình");
    assert(ChuanHoaHoTen(u8"  đA\u0323\u0306NG  ba\u0309o ") == u8"Đặng Bảo");
    assert(PhaiHopLe(u8"NỮ") && PhaiHopLe(u8"nữ"));
    assert(SoSanhKhongPhanBietHoaThuong("SV002", "SV010") < 0);
    const string tiengViet[][6] = {
        {u8"a", u8"à", u8"ả", u8"ã", u8"á", u8"ạ"},
        {u8"ă", u8"ằ", u8"ẳ", u8"ẵ", u8"ắ", u8"ặ"},
        {u8"â", u8"ầ", u8"ẩ", u8"ẫ", u8"ấ", u8"ậ"},
        {u8"e", u8"è", u8"ẻ", u8"ẽ", u8"é", u8"ẹ"},
        {u8"ê", u8"ề", u8"ể", u8"ễ", u8"ế", u8"ệ"},
        {u8"i", u8"ì", u8"ỉ", u8"ĩ", u8"í", u8"ị"},
        {u8"o", u8"ò", u8"ỏ", u8"õ", u8"ó", u8"ọ"},
        {u8"ô", u8"ồ", u8"ổ", u8"ỗ", u8"ố", u8"ộ"},
        {u8"ơ", u8"ờ", u8"ở", u8"ỡ", u8"ớ", u8"ợ"},
        {u8"u", u8"ù", u8"ủ", u8"ũ", u8"ú", u8"ụ"},
        {u8"ư", u8"ừ", u8"ử", u8"ữ", u8"ứ", u8"ự"},
        {u8"y", u8"ỳ", u8"ỷ", u8"ỹ", u8"ý", u8"ỵ"}
    };
    const string nguyenAmTach[] = {u8"a", u8"a\u0306", u8"a\u0302", u8"e", u8"e\u0302", u8"i",
        u8"o", u8"o\u0302", u8"o\u031B", u8"u", u8"u\u031B", u8"y"};
    const string dauTach[] = {"", u8"\u0300", u8"\u0309", u8"\u0303", u8"\u0301", u8"\u0323"};
    for (int chu = 0; chu < 12; ++chu) {
        for (int d = 0; d < 6; ++d) {
            string dangTach = nguyenAmTach[chu] + dauTach[d];
            assert(ChuyenThanhChuThuong(dangTach) == tiengViet[chu][d]);
            string hoa = ChuyenThanhChuHoa(tiengViet[chu][d]);
            assert(ChuyenThanhChuThuong(hoa) == tiengViet[chu][d]);
            assert(SoSanhKhongPhanBietHoaThuong(dangTach, hoa) == 0);
            for (int e = d + 1; e < 6; ++e) {
                assert(SoSanhKhongPhanBietHoaThuong(tiengViet[chu][d], tiengViet[chu][e]) < 0);
            }
        }
    }
    assert(ChuyenThanhChuHoa(u8"BA\u0309O") == u8"BẢO");
    assert(ChuaTuKhoa(u8"BA\u0309O", u8"bảo"));
    assert(ChuyenThanhChuThuong(u8"C++ 汉 🙂") == u8"c++ 汉 🙂");
    assert(ChuyenThanhChuHoa(u8"é + β") == u8"É + β");
    string byteLoi(1, static_cast<char>(0xC3));
    assert(ChuyenThanhChuThuong(byteLoi) == byteLoi);
    assert(SoSanhKhongPhanBietHoaThuong(byteLoi, u8"Ã") != 0);
    assert(XoaKhoangTrangThua(" \t Lap  trinh\t C++ \r\n") == "Lap trinh C++");
    assert(XoaKhoangTrangThua(" \t ") == "");
    string cot[4];
    assert(TachChuoiDemCot("SV01|8|0", '|', cot, 4) == 3);
    assert(cot[0] == "SV01" && cot[1] == "8" && cot[2] == "0");
    assert(TachChuoiDemCot("SV02|8|0|1", '|', cot, 4) == 4 && cot[3] == "1");
    assert(TachChuoiDemCot("SV02|8|0|1|0", '|', cot, 4) == -1);
    assert(TachChuoiDemCot("SV02||0", '|', cot, 4) == 3 && cot[1].empty());
    assert(TachChuoiDemCot("SV02|8|0|", '|', cot, 4) == 4 && cot[3].empty());
    assert(!TachChuoi("SV01|8|0", '|', cot, 4));
    assert(TachChuoi("SV01|8|0", '|', cot, 3));
    assert(!TachChuoi("", '|', cot, -1));
    assert(MaSinhVienHopLe(" sv01 ") && MaSinhVienHopLe("SV01", true));
    assert(!MaSinhVienHopLe("SV@", true));
    assert(MaHopLe(" L-01 ", 15) && MaHopLe("L-01", 15, true));
    assert(SoDienThoaiHopLe(" 0901234567 ") && SoDienThoaiHopLe("0901234567", true));
    assert(PhaiHopLe(u8" NỮ ") && PhaiHopLe(u8"Nữ", true));
    int soSanh = 0;
    auto dungTruoc = [&soSanh](int a, int b) {
        ++soSanh;
        return a < b;
    };
    int tangDan[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    MergeSort(tangDan, 10, dungTruoc);
    assert(soSanh == 9);
    for (int i = 0; i < 10; ++i) assert(tangDan[i] == i + 1);

    int ganDungThuTu[10] = {2, 1, 3, 4, 5, 7, 6, 8, 9, 10};
    soSanh = 0;
    MergeSort(ganDungThuTu, 10, dungTruoc);
    assert(soSanh == 11);
    for (int i = 0; i < 10; ++i) assert(ganDungThuTu[i] == i + 1);

    int giamDan[10] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    MergeSort(giamDan, 10, dungTruoc);
    for (int i = 0; i < 10; ++i) assert(giamDan[i] == i + 1);

    // Equal keys retain their original order across both halves.
    struct Muc { int khoa; int thuTu; };
    Muc trungKhoa[] = {{2, 0}, {1, 1}, {2, 2}, {1, 3}, {2, 4}};
    MergeSort(trungKhoa, 5, [](const Muc& a, const Muc& b) { return a.khoa < b.khoa; });
    const int thuTu[] = {1, 3, 0, 2, 4};
    for (int i = 0; i < 5; ++i) assert(trungKhoa[i].thuTu == thuTu[i]);
    return 0;
}
