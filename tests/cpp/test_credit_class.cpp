#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <string>

namespace {

std::string NienKhoaTheoDoLech(int doLech) {
    int namBatDau = std::stoi(NienKhoaHienTai().substr(0, 4)) + doLech;
    return std::to_string(namBatDau) + "-" + std::to_string(namBatDau + 1);
}

}  // namespace

int main() {
    StackUndo undoStack;
    DuLieuKiemThu duLieu;
    std::string loi;
    bool daThayDoi;
    std::string nienKhoaHienTai = NienKhoaTheoDoLech(0);
    std::string nienKhoaTuongLai = NienKhoaTheoDoLech(1);

    assert(ThemMonHoc(duLieu.dsMonHoc.root, duLieu.dsMonHoc.soMonHoc, duLieu.dsLopTinChi,
        Monhoc{"INT100", "Mang may tinh", 3, 0},
        loi
    ));
    assert(ThemMonHoc(duLieu.dsMonHoc.root, duLieu.dsMonHoc.soMonHoc, duLieu.dsLopTinChi,
        Monhoc{"INT104", "Co so du lieu", 3, 1},
        loi
    ));

    Loptinchi lopNhomMot{
        999, " int100 ", " " + nienKhoaHienTai + " ",
        1, 1, 10, 50, true, nullptr
    };
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root, lopNhomMot, loi
    ));
    assert(duLieu.dsLopTinChi.n == 1);
    assert(duLieu.dsLopTinChi.nodes[0]->MALOPTC == 1);
    assert(duLieu.dsLopTinChi.nodes[0]->MAMH == "INT100");
    assert(duLieu.dsLopTinChi.nodes[0]->NIENKHOA == nienKhoaHienTai);
    assert(!duLieu.dsLopTinChi.nodes[0]->HUYLOP);
    assert(duLieu.dsLopTinChi.nodes[0]->dssvdk == nullptr);
    assert(duLieu.dsLopTinChi.nodes[0]->soDangKyHieuLuc == 0);
    assert(duLieu.dsLopTinChi.nodes[0]->soDangKy == 0);
    assert(duLieu.dsLopTinChi.maTiepTheo == 2);

    assert(!ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root, lopNhomMot, loi
    ));
    assert(!loi.empty());

    Loptinchi lopNhomHai{
        0, "INT100", nienKhoaHienTai, 1, 2, 10, 40, false, nullptr
    };
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root, lopNhomHai, loi
    ));
    assert(duLieu.dsLopTinChi.nodes[1]->MALOPTC == 2);
    assert(duLieu.dsLopTinChi.maTiepTheo == 3);
    assert(TimMonHoc(duLieu.dsMonHoc.root, "INT100")->mh.soLopTinChi == 2);

    Loptinchi duLieuSua{
        123, "INT104", nienKhoaHienTai, 2, 1, 5, 30, true, nullptr
    };
    assert(HieuChinhLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root, 1, duLieuSua, daThayDoi, loi
    ));
    Loptinchi* lopDaSua = duLieu.dsLopTinChi.nodes[0];
    assert(lopDaSua->MALOPTC == 1);
    assert(lopDaSua->MAMH == "INT104");
    assert(TimMonHoc(duLieu.dsMonHoc.root, "INT100")->mh.soLopTinChi == 1);
    assert(TimMonHoc(duLieu.dsMonHoc.root, "INT104")->mh.soLopTinChi == 1);
    assert(lopDaSua->HOCKY == 2);
    assert(!lopDaSua->HUYLOP);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaHienTai, 1, "INT100", 1) == nullptr);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaHienTai, 2, "INT104", 1) == lopDaSua);
    assert(duLieu.dsLopTinChi.nodes[0] == lopDaSua);
    assert(duLieu.dsLopTinChi.nodes[1]->MALOPTC == 2);
    assert(!HieuChinhLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root,
                                1, lopNhomHai, daThayDoi, loi));
    assert(!daThayDoi && lopDaSua->MAMH == "INT104");
    assert(HieuChinhLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root, 1, lopNhomMot, daThayDoi, loi));
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaHienTai, 1, "INT100", 1) == lopDaSua);
    assert(HieuChinhLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root, 1, duLieuSua, daThayDoi, loi));

    lopDaSua->dssvdk = new nodeDK{{"SV001", 0.0F, false}, nullptr};
    lopDaSua->dssvdk->next = new nodeDK{{"SV002", 0.0F, false}, nullptr};
    lopDaSua->soDangKyHieuLuc = 2;
    lopDaSua->soDangKy = 2;
    assert(TinhSoChoTrong(*lopDaSua) == 28);

    Loptinchi suaSiSo = *lopDaSua;
    suaSiSo.SOSVMIN = 1;
    suaSiSo.SOSVMAX = 1;
    assert(!HieuChinhLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root, 1, suaSiSo, daThayDoi, loi
    ));

    Loptinchi doiMonHoc = *lopDaSua;
    doiMonHoc.MAMH = "INT100";
    assert(!HieuChinhLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root, 1, doiMonHoc, daThayDoi, loi
    ));
    assert(!XoaLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root, 1, loi));

    assert(XoaLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root, 2, loi));
    assert(duLieu.dsLopTinChi.n == 1);
    assert(duLieu.dsLopTinChi.nodes[0]->MALOPTC == 1);
    assert(duLieu.dsLopTinChi.nodes[1] == nullptr);
    assert(TimMonHoc(duLieu.dsMonHoc.root, "INT100")->mh.soLopTinChi == 0);
    assert(TimMonHoc(duLieu.dsMonHoc.root, "INT104")->mh.soLopTinChi == 1);

    Loptinchi lopSauKhiXoa{
        0, "INT100", nienKhoaTuongLai, 1, 1, 5, 35, false, nullptr
    };
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root, lopSauKhiXoa, loi
    ));
    assert(duLieu.dsLopTinChi.nodes[1]->MALOPTC == 3);
    assert(duLieu.dsLopTinChi.maTiepTheo == 4);

    std::filesystem::path fileLopTinChi =
        std::filesystem::current_path() / "loptinchi_test.txt";
    assert(GhiDanhSachLopTinChi(
        fileLopTinChi.string(), duLieu.dsLopTinChi, loi
    ));

    // Không ghi khi dữ liệu giữ nguyên. Khi ghi thất bại, khôi phục cả dữ liệu và chỉ số tra cứu.
    duLieu.tenFileLopTinChi = (fileLopTinChi / "khongtheghi.txt").string();
    assert(CapNhatVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root, duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, 3, lopSauKhiXoa, daThayDoi, undoStack, loi));
    assert(!daThayDoi);
    Loptinchi thayDoi = lopSauKhiXoa;
    thayDoi.HOCKY = 3;
    assert(!CapNhatVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root, duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, 3, thayDoi, daThayDoi, undoStack, loi));
    assert(!daThayDoi);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaTuongLai, 3, "INT100", 1) == nullptr);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaTuongLai, 1, "INT100", 1)
           == TimLopTinChiTheoMa(duLieu.dsLopTinChi, 3));
    assert(!XoaVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root, duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, 3, undoStack, loi));
    assert(TimLopTinChiTheoMa(duLieu.dsLopTinChi, 3) != nullptr);
    assert(!ThemVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root, duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, thayDoi, undoStack, loi));
    assert(duLieu.dsLopTinChi.n == 2 && duLieu.dsLopTinChi.maTiepTheo == 4);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaTuongLai, 3, "INT100", 1) == nullptr);
    duLieu.tenFileLopTinChi.clear();
    Loptinchi* lopCanLuu = TimLopTinChiTheoMa(duLieu.dsLopTinChi, 3);
    assert(lopCanLuu != nullptr);
    Loptinchi thayDoiSiSo = *lopCanLuu;
    ++thayDoiSiSo.SOSVMAX;
    assert(!CapNhatVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc.root,
        duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, 3, thayDoiSiSo, daThayDoi, undoStack, loi));
    assert(!daThayDoi && loi == u8"Không thể mở tệp dữ liệu để ghi: ");
    assert(lopCanLuu->SOSVMAX == lopSauKhiXoa.SOSVMAX);

    DuLieuKiemThu duLieuDocLai;
    assert(ThemMonHoc(duLieuDocLai.dsMonHoc.root, duLieuDocLai.dsMonHoc.soMonHoc, duLieuDocLai.dsLopTinChi,
                       {"INT100", "Mang may tinh", 3, 0}, loi));
    assert(ThemMonHoc(duLieuDocLai.dsMonHoc.root, duLieuDocLai.dsMonHoc.soMonHoc, duLieuDocLai.dsLopTinChi,
                       {"INT104", "Co so du lieu", 3, 1}, loi));
    assert(DocDanhSachLopTinChi(
        fileLopTinChi.string(), duLieuDocLai.dsLopTinChi, duLieuDocLai.dsMonHoc.root, loi
    ));
    assert(duLieuDocLai.dsLopTinChi.n == 2);
    assert(duLieuDocLai.dsLopTinChi.maTiepTheo == 4);
    assert(duLieuDocLai.dsLopTinChi.nodes[0]->MALOPTC == 1);
    assert(duLieuDocLai.dsLopTinChi.nodes[0]->MAMH == "INT104");
    assert(duLieuDocLai.dsLopTinChi.nodes[0]->dssvdk != nullptr);
    assert(duLieuDocLai.dsLopTinChi.nodes[1]->MALOPTC == 3);
    assert(duLieuDocLai.dsLopTinChi.nodes[0]->soDangKyHieuLuc == 2);
    assert(duLieuDocLai.dsLopTinChi.nodes[1]->soDangKyHieuLuc == 0);
    assert(duLieuDocLai.dsLopTinChi.daTaoTraCuu);
    assert(TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT100")->mh.soLopTinChi == 1);
    assert(TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT104")->mh.soLopTinChi == 1);
    assert(!DocDanhSachLopTinChi((fileLopTinChi / "khongthemo.txt").string(),
                                duLieuDocLai.dsLopTinChi, duLieuDocLai.dsMonHoc.root, loi));
    assert(TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT100")->mh.soLopTinChi == 1);

    // Xóa lớp mang mã lớn nhất, lưu và nạp lại vẫn phải cấp mã chưa từng sử dụng.
    assert(XoaVaLuuLopTinChi(duLieuDocLai.dsLopTinChi, duLieuDocLai.dsMonHoc.root,
        fileLopTinChi.string(), duLieuDocLai.phienBanDuLieu, 3, undoStack, loi));
    {
        std::ifstream tep(fileLopTinChi);
        string dongDau;
        assert(getline(tep, dongDau) && dongDau == "MA_TIEP_THEO|4");
    }
    assert(DocDanhSachLopTinChi(fileLopTinChi.string(), duLieuDocLai.dsLopTinChi,
        duLieuDocLai.dsMonHoc.root, loi));
    assert(duLieuDocLai.dsLopTinChi.n == 1 && duLieuDocLai.dsLopTinChi.maTiepTheo == 4);
    assert(ThemVaLuuLopTinChi(duLieuDocLai.dsLopTinChi, duLieuDocLai.dsMonHoc.root,
        fileLopTinChi.string(), duLieuDocLai.phienBanDuLieu, lopSauKhiXoa, undoStack, loi));
    assert(duLieuDocLai.dsLopTinChi.nodes[1]->MALOPTC == 4);
    assert(duLieuDocLai.dsLopTinChi.maTiepTheo == 5);

    // Dữ liệu cũ có mã lớp không tăng dần phải được sắp khi nạp; giữ thứ tự đăng ký.
    {
        std::ofstream tep(fileLopTinChi, std::ios::binary);
        tep << "\xEF\xBB\xBF" "9|INT100|2026-2027|1|1|1|50|0\r\n"
            << "SV02|9.2e0|0\r\n"
            << "SV01|8|0\r\n#\r\n"
            << "2|INT101|2026-2027|1|1|1|50|0\n"
            << "SV01|7|1|1\n#\n";
    }
    assert(DocDanhSachLopTinChi(fileLopTinChi.string(), duLieuDocLai.dsLopTinChi, duLieuDocLai.dsMonHoc.root, loi));
    DS_LTC& dsDocLai = duLieuDocLai.dsLopTinChi;
    assert(TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT100")->mh.soLopTinChi == 1);
    assert(TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT104")->mh.soLopTinChi == 0);
    assert(ThemMonHoc(duLieuDocLai.dsMonHoc.root, duLieuDocLai.dsMonHoc.soMonHoc, dsDocLai, {"INT101", "Mon cu", 3, 0}, loi));
    assert(TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT101")->mh.soLopTinChi == 1);
    assert(dsDocLai.n == 2 && dsDocLai.maTiepTheo == 10);
    assert(dsDocLai.nodes[0]->MALOPTC == 2 && dsDocLai.nodes[1]->MALOPTC == 9);
    assert(dsDocLai.nodes[0]->soDangKyHieuLuc == 0);
    assert(dsDocLai.nodes[1]->soDangKyHieuLuc == 2);
    assert(dsDocLai.nodes[0]->soDangKy == 1 && dsDocLai.nodes[1]->soDangKy == 2);
    assert(dsDocLai.nodes[1]->dssvdk->dk.MASV == "SV02");
    assert(dsDocLai.nodes[1]->dssvdk->dk.DIEM == 9.2F);
    assert(dsDocLai.nodes[1]->dssvdk->next->dk.MASV == "SV01");
    assert(TimLopTinChiTheoMa(dsDocLai, 9) == dsDocLai.nodes[1]);
    assert(TimLopTinChiTheoMa(dsDocLai, 3) == nullptr);
    assert(TimViTriLopTinChiTheoMa(dsDocLai, 2) == 0);
    assert(TimViTriLopTinChiTheoMa(dsDocLai, 1) == -1);
    assert(TimViTriLopTinChiTheoMa(dsDocLai, 10) == -1);
    int lopTheoKyCount = 0;
    Loptinchi** lopTheoKy = LocLopTinChi(dsDocLai, duLieuDocLai.dsMonHoc.root, "", "2026-2027", 0, 1, lopTheoKyCount);
    assert(lopTheoKyCount == 2 && lopTheoKy[0] == dsDocLai.nodes[0] && lopTheoKy[1] == dsDocLai.nodes[1]);
    GiaiPhongMang(lopTheoKy, lopTheoKyCount);
    lopTheoKy = LocLopTinChi(dsDocLai, duLieuDocLai.dsMonHoc.root, "", "2026-2027", 0, 2, lopTheoKyCount);
    assert(lopTheoKyCount == 0);
    GiaiPhongMang(lopTheoKy, lopTheoKyCount);
    assert(TimLopTinChi(dsDocLai, " 2026-2027 ", 1, " int100 ", 1) == dsDocLai.nodes[1]);
    assert(dsDocLai.daTaoTraCuu && dsDocLai.soLuongTraCuu == 3);
    assert(dsDocLai.dsTraCuu[0].node->dk.MASV == "SV01");
    assert(dsDocLai.dsTraCuu[0].lopTinChi->MALOPTC == 2);
    assert(dsDocLai.dsTraCuu[1].lopTinChi->MALOPTC == 9);
    assert(dsDocLai.dsTraCuu[0].node->dk.HUYDK && dsDocLai.dsTraCuu[0].node->dk.DIEM == 7.0F);
    assert(dsDocLai.dsTraCuu[0].viTriLopTinChi == 0 && dsDocLai.dsTraCuu[1].viTriLopTinChi == 1);

    // Trùng mã lớp, dù bộ khóa khác nhau.
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\n#\n"
            << "9|INT101|2026-2027|1|1|1|50|0\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(loi == u8"Lỗi tại dòng 3: Mã lớp tín chỉ bị trùng.");
    assert(dsDocLai.n == 0 && !dsDocLai.daTaoTraCuu);
    assert(TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT100")->mh.soLopTinChi == 0);
    assert(TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT101")->mh.soLopTinChi == 0);

    // Trùng bộ bốn khóa với mã lớp khác nhau.
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\n#\n"
            << "2|INT100|2026-2027|1|1|1|50|1\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(loi == u8"Lỗi tại dòng 3: Lớp tín chỉ bị trùng môn, niên khóa, học kỳ và nhóm.");

    // Trùng đăng ký trước lỗi trùng lớp hoặc lỗi định dạng về sau.
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\nSV02|7|0\nSV01|8|0\n\n"
            << "sv02|9|1\nSV01|6|0\n#\n"
            << "9|INT101|2026-2027|1|1|1|50|0\nSai format\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(loi == u8"Lỗi tại dòng 5: Sinh viên bị trùng trong lớp tín chỉ.");
    assert(dsDocLai.n == 0 && dsDocLai.dsTraCuu == nullptr && !dsDocLai.daTaoTraCuu);

    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\nSV01|8|0|1|0\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(loi.find(u8"Lỗi tại dòng 2:") == 0);
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\nSV01|8|0|\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc | std::ios::binary);
        tep << "9|INT";
        tep.put(static_cast<char>(0xFF));
        tep << "|2026-2027|1|1|1|50|0\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(loi == u8"Lỗi tại dòng 1: Dữ liệu phải dùng mã hóa UTF-8.");
    {
        std::ofstream tep(fileLopTinChi);
        tep << "9|INT100|2026-2027|1|1|1|50|0\nSV01|9.5abc|0\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(loi.find(u8"Lỗi tại dòng 2:") == 0);
    // Giữ mã đã cấp ngay cả khi danh sách không còn lớp nào.
    {
        std::ofstream tep(fileLopTinChi);
        tep << "MA_TIEP_THEO|12\n";
    }
    assert(DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(dsDocLai.n == 0 && dsDocLai.maTiepTheo == 12);
    assert(dsDocLai.daTaoTraCuu && dsDocLai.dsTraCuu == nullptr && dsDocLai.soLuongTraCuu == 0);
    assert(ThemVaLuuLopTinChi(dsDocLai, duLieuDocLai.dsMonHoc.root, fileLopTinChi.string(),
        duLieuDocLai.phienBanDuLieu, lopSauKhiXoa, undoStack, loi));
    assert(dsDocLai.nodes[0]->MALOPTC == 12);
    assert(XoaVaLuuLopTinChi(dsDocLai, duLieuDocLai.dsMonHoc.root, fileLopTinChi.string(),
        duLieuDocLai.phienBanDuLieu, 12, undoStack, loi));
    assert(DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(dsDocLai.n == 0 && dsDocLai.maTiepTheo == 13);

    // Từ chối mã tiếp theo không hợp lệ hoặc nhỏ hơn mã lớp đã có.
    {
        std::ofstream tep(fileLopTinChi);
        tep << "MA_TIEP_THEO|0\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    {
        std::ofstream tep(fileLopTinChi);
        tep << "MA_TIEP_THEO|9\n9|INT100|2026-2027|1|1|1|50|0\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, duLieuDocLai.dsMonHoc.root, loi));
    assert(dsDocLai.n == 0 && !dsDocLai.daTaoTraCuu);

    assert(ThemLopTinChi(dsDocLai, duLieuDocLai.dsMonHoc.root, lopSauKhiXoa, loi));
    treeMH monConLop = TimMonHoc(duLieuDocLai.dsMonHoc.root, "INT100");
    assert(monConLop->mh.soLopTinChi == 1);
    monConLop->mh.soLopTinChi = 0;  // Giả lập biến đếm bị lệch.
    GiaiPhongDanhSachLopTinChi(dsDocLai, duLieuDocLai.dsMonHoc.root);
    GiaiPhongDanhSachLopTinChi(dsDocLai, duLieuDocLai.dsMonHoc.root);
    assert(dsDocLai.n == 0 && monConLop->mh.soLopTinChi == 0);

    assert(!std::filesystem::exists("loptinchi_test_temp.txt"));
    assert(!std::filesystem::exists("loptinchi_test_backup.txt"));
    std::filesystem::remove(fileLopTinChi);
    GiaiPhongStackUndo(undoStack);
    return 0;
}
