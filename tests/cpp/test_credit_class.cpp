#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <string>

#include "../../backend/src/KhaiBao.h"

namespace {

std::string NienKhoaTheoDoLech(int doLech) {
    int namBatDau = std::stoi(NienKhoaHienTai().substr(0, 4)) + doLech;
    return std::to_string(namBatDau) + "-" + std::to_string(namBatDau + 1);
}

}  // namespace

int main() {
    DuLieuKiemThu duLieu;
    std::string loi;
    bool daThayDoi;
    std::string nienKhoaHienTai = NienKhoaTheoDoLech(0);
    std::string nienKhoaTuongLai = NienKhoaTheoDoLech(1);

    assert(ThemMonHoc(duLieu.dsMonHoc, duLieu.n,
        Monhoc{"INT100", "Mang may tinh", 3, 0},
        loi
    ));
    assert(ThemMonHoc(duLieu.dsMonHoc, duLieu.n,
        Monhoc{"INT104", "Co so du lieu", 3, 1},
        loi
    ));

    Loptinchi lopNhomMot{
        999, " int100 ", " " + nienKhoaHienTai + " ",
        1, 1, 10, 50, true, nullptr
    };
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc, lopNhomMot, loi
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
        duLieu.dsLopTinChi, duLieu.dsMonHoc, lopNhomMot, loi
    ));
    assert(!loi.empty());

    Loptinchi lopNhomHai{
        0, "INT100", nienKhoaHienTai, 1, 2, 10, 40, false, nullptr
    };
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc, lopNhomHai, loi
    ));
    assert(duLieu.dsLopTinChi.nodes[1]->MALOPTC == 2);
    assert(duLieu.dsLopTinChi.maTiepTheo == 3);

    Loptinchi duLieuSua{
        123, "INT104", nienKhoaHienTai, 2, 1, 5, 30, true, nullptr
    };
    assert(HieuChinhLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc, 1, duLieuSua, daThayDoi, loi
    ));
    Loptinchi* lopDaSua = duLieu.dsLopTinChi.nodes[0];
    assert(lopDaSua->MALOPTC == 1);
    assert(lopDaSua->MAMH == "INT104");
    assert(lopDaSua->HOCKY == 2);
    assert(!lopDaSua->HUYLOP);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaHienTai, 1, "INT100", 1) == nullptr);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaHienTai, 2, "INT104", 1) == lopDaSua);
    assert(duLieu.dsLopTinChi.dsTheoBoKhoa[0]->MALOPTC == 2);
    assert(duLieu.dsLopTinChi.dsTheoBoKhoa[1] == lopDaSua);
    assert(HieuChinhLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc, 1, lopNhomMot, daThayDoi, loi));
    assert(duLieu.dsLopTinChi.dsTheoBoKhoa[0] == lopDaSua);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaHienTai, 1, "INT100", 1) == lopDaSua);
    assert(HieuChinhLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc, 1, duLieuSua, daThayDoi, loi));

    lopDaSua->dssvdk = new nodeDK{{"SV001", 0.0F, false}, nullptr};
    lopDaSua->dssvdk->next = new nodeDK{{"SV002", 0.0F, false}, nullptr};
    lopDaSua->soDangKyHieuLuc = 2;
    lopDaSua->soDangKy = 2;
    assert(TinhSoChoTrong(*lopDaSua) == 28);

    Loptinchi suaSiSo = *lopDaSua;
    suaSiSo.SOSVMIN = 1;
    suaSiSo.SOSVMAX = 1;
    assert(!HieuChinhLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc, 1, suaSiSo, daThayDoi, loi
    ));

    Loptinchi doiMonHoc = *lopDaSua;
    doiMonHoc.MAMH = "INT100";
    assert(!HieuChinhLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc, 1, doiMonHoc, daThayDoi, loi
    ));
    assert(!XoaLopTinChi(duLieu.dsLopTinChi, 1, loi));

    assert(XoaLopTinChi(duLieu.dsLopTinChi, 2, loi));
    assert(duLieu.dsLopTinChi.n == 1);
    assert(duLieu.dsLopTinChi.nodes[0]->MALOPTC == 1);
    assert(duLieu.dsLopTinChi.nodes[1] == nullptr);

    Loptinchi lopSauKhiXoa{
        0, "INT100", nienKhoaTuongLai, 1, 1, 5, 35, false, nullptr
    };
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc, lopSauKhiXoa, loi
    ));
    assert(duLieu.dsLopTinChi.nodes[1]->MALOPTC == 3);
    assert(duLieu.dsLopTinChi.maTiepTheo == 4);

    std::filesystem::path fileLopTinChi =
        std::filesystem::current_path() / "loptinchi_test.txt";
    assert(GhiDanhSachLopTinChi(
        fileLopTinChi.string(), duLieu.dsLopTinChi, loi
    ));

    // Không ghi khi dữ liệu giữ nguyên. Khi ghi thất bại, các mảng tra cứu vẫn
    // phải phản ánh dữ liệu trên RAM đã cập nhật.
    duLieu.tenFileLopTinChi = (fileLopTinChi / "khongtheghi.txt").string();
    assert(CapNhatVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc, duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, 3, lopSauKhiXoa, daThayDoi, loi));
    assert(!daThayDoi);
    Loptinchi thayDoi = lopSauKhiXoa;
    thayDoi.HOCKY = 3;
    assert(!CapNhatVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc, duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, 3, thayDoi, daThayDoi, loi));
    assert(daThayDoi);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaTuongLai, 3, "INT100", 1)
           == TimLopTinChiTheoMa(duLieu.dsLopTinChi, 3));
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaTuongLai, 1, "INT100", 1) == nullptr);
    assert(!XoaVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, 3, loi));
    assert(TimLopTinChiTheoMa(duLieu.dsLopTinChi, 3) == nullptr);
    assert(!ThemVaLuuLopTinChi(duLieu.dsLopTinChi, duLieu.dsMonHoc, duLieu.tenFileLopTinChi, duLieu.phienBanDuLieu, thayDoi, loi));
    assert(duLieu.dsLopTinChi.n == 2 && duLieu.dsLopTinChi.maTiepTheo == 5);
    assert(TimLopTinChi(duLieu.dsLopTinChi, nienKhoaTuongLai, 3, "INT100", 1)
           == TimLopTinChiTheoMa(duLieu.dsLopTinChi, 4));
    duLieu.tenFileLopTinChi.clear();

    DuLieuKiemThu duLieuDocLai;
    assert(DocDanhSachLopTinChi(
        fileLopTinChi.string(), duLieuDocLai.dsLopTinChi, loi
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

    // Dữ liệu cũ có mã lớp không tăng dần phải được sắp khi nạp; giữ thứ tự đăng ký.
    {
        std::ofstream tep(fileLopTinChi, std::ios::binary);
        tep << "\xEF\xBB\xBF" "9|INT100|2026-2027|1|1|1|50|0\r\n"
            << "SV02|9.2e0|0\r\n"
            << "SV01|8|0\r\n#\r\n"
            << "2|INT101|2026-2027|1|1|1|50|0\n"
            << "SV01|7|1|1\n#\n";
    }
    assert(DocDanhSachLopTinChi(fileLopTinChi.string(), duLieuDocLai.dsLopTinChi, loi));
    DS_LTC& dsDocLai = duLieuDocLai.dsLopTinChi;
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
    assert(dsDocLai.dsTheoBoKhoa[0]->MALOPTC == 9);
    assert(dsDocLai.dsTheoBoKhoa[1]->MALOPTC == 2);
    assert(TimLopTinChi(dsDocLai, "2026-2027", 1, "INT100", 1) == dsDocLai.nodes[1]);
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
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, loi));
    assert(loi == u8"Lỗi tại dòng 3: Mã lớp tín chỉ bị trùng.");
    assert(dsDocLai.n == 0 && !dsDocLai.daTaoTraCuu);

    // Trùng bộ bốn khóa với mã lớp khác nhau.
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\n#\n"
            << "2|INT100|2026-2027|1|1|1|50|1\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, loi));
    assert(loi == u8"Lỗi tại dòng 3: Lớp tín chỉ bị trùng môn, niên khóa, học kỳ và nhóm.");

    // Trùng đăng ký trước lỗi trùng lớp hoặc lỗi định dạng về sau.
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\nSV02|7|0\nSV01|8|0\n\n"
            << "sv02|9|1\nSV01|6|0\n#\n"
            << "9|INT101|2026-2027|1|1|1|50|0\nSai format\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, loi));
    assert(loi == u8"Lỗi tại dòng 5: Sinh viên bị trùng trong lớp tín chỉ.");
    assert(dsDocLai.n == 0 && dsDocLai.dsTraCuu == nullptr && !dsDocLai.daTaoTraCuu);

    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\nSV01|8|0|1|0\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, loi));
    assert(loi.find(u8"Lỗi tại dòng 2:") == 0);
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc);
        tep << "9|INT100|2026-2027|1|1|1|50|0\nSV01|8|0|\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, loi));
    {
        std::ofstream tep(fileLopTinChi, std::ios::trunc | std::ios::binary);
        tep << "9|INT";
        tep.put(static_cast<char>(0xFF));
        tep << "|2026-2027|1|1|1|50|0\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, loi));
    assert(loi == u8"Lỗi tại dòng 1: Dữ liệu phải dùng mã hóa UTF-8.");
    {
        std::ofstream tep(fileLopTinChi);
        tep << "9|INT100|2026-2027|1|1|1|50|0\nSV01|9.5abc|0\n#\n";
    }
    assert(!DocDanhSachLopTinChi(fileLopTinChi.string(), dsDocLai, loi));
    assert(loi.find(u8"Lỗi tại dòng 2:") == 0);
    assert(!std::filesystem::exists("loptinchi_test_temp.txt"));
    assert(!std::filesystem::exists("loptinchi_test_backup.txt"));
    std::filesystem::remove(fileLopTinChi);
    return 0;
}
