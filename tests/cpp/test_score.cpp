#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <memory>
#include "../../backend/src/KhaiBao.h"

int main() {
    auto data = std::make_unique<DuLieuKiemThu>();
    const auto fileLopSinhVien = std::filesystem::current_path() / "test_score_students.txt";
    data->tenFileLopSinhVien = fileLopSinhVien.string();
    const auto fileMonHoc = std::filesystem::current_path() / "test_score_subjects.txt";
    data->tenFileMonHoc = fileMonHoc.string();
    const auto fileLopTinChiBanDau = std::filesystem::current_path() / "test_score_sections.txt";
    data->tenFileLopTinChi = fileLopTinChiBanDau.string();
    string error;
    bool daThayDoi;
    int viTriDangKy;
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L1", "Lop mot"}, error));
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L2", "Lop hai"}, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", {"SV3", "Le", "An", "Nam", "0901234567"}, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", {"SV1", "Le", "Cuong", "Nam", "0901234567"}, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L2", {"SV2", "Le", "Binh", "Nam", "0901234567"}, error));
    assert(ThemVaLuuMonHoc(data->dsMonHoc, data->dsLopTinChi, data->tenFileMonHoc, data->phienBanDuLieu, {"MH1", "Java", 3, 0}, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, {0, "MH1", "2026-2027", 1, 1, 1, 50}, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, {0, "MH1", "2026-2027", 2, 1, 1, 50}, error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 1, "SV2", error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 1, "SV1", error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 1, "SV3", error));
    assert(HuyDangKyVaLuu(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, 1, "SV3", error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 2, "SV1", error));

    int count;
    const PTRDK* rows = TaiBangDiem(data->dsLopTinChi, "2026-2027", 1, "MH1", 1, count, error);
    assert(error.empty() && count == 2);
    assert(rows == data->dsLopTinChi.banNhap.bangDiem);
    assert(rows[0] == data->dsLopTinChi.nodes[0]->dssvdk && rows[1] == rows[0]->next);
    assert(rows[0]->dk.MASV == "SV2" && rows[1]->dk.MASV == "SV1");
    assert(rows[0]->dk.DIEM == -1.0F && rows[1]->dk.DIEM == -1.0F);
    PTRSV student = TimSinhVienTheoMa(data->dsLop, " sv1 ");
    assert(student != nullptr && student->sv.TEN == "Cuong");
    assert(TimSinhVienTheoMa(data->dsLop, "missing") == nullptr);
    assert(CapNhatVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV1", {"SV1", "Le", "An", "Nam", "0901234567"}, daThayDoi, error));
    assert(TimSinhVienTheoMa(data->dsLop, "SV1") == student);
    assert(TimSinhVienTheoMa(data->dsLop, "SV1")->sv.TEN == "An");
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L2", {"SV4", "Le", "Dung", "Nam", "0901234567"}, error));
    assert(TimSinhVienTheoMa(data->dsLop, "SV4") != nullptr);
    assert(XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV4", error));
    assert(TimSinhVienTheoMa(data->dsLop, "SV4") == nullptr);

    assert(!SuaBanNhapDiem(data->dsLopTinChi.banNhap, -1, "8", error));
    assert(!SuaBanNhapDiem(data->dsLopTinChi.banNhap, count, "8", error));
    assert(!CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "", error));
    assert(!CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8.5", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "invalid", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8.5", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "invalid", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    int soDongIn;
    assert(LayBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH1", 1, soDongIn, error) == nullptr);
    assert(soDongIn == 0 && error.empty() && CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(data->dsLopTinChi.banNhap.soDongDaSua == 2 && data->dsLopTinChi.banNhap.dsDongDaSua[0] == 0
           && data->dsLopTinChi.banNhap.dsDongDaSua[1] == 1);
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == -1);
    assert(!LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == -1);
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "0", error));
    assert(LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(!CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == 8.5F);
    assert(TimDangKy(data->dsLopTinChi, 1, "SV2", viTriDangKy)->dk.DIEM == 0);
    assert(TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM == -1);

    const PTRDK* printed = LayBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH1", 1, soDongIn, error);
    assert(error.empty() && soDongIn == 2 && printed == data->dsLopTinChi.mangSinhVienDangKy);
    assert(printed[0]->dk.MASV == "SV2" && printed[0]->dk.DIEM == 0);
    assert(printed[1]->dk.MASV == "SV1" && printed[1]->dk.DIEM == 8.5F);
    assert(printed != rows && printed[0] == rows[0] && printed[1] == rows[1]);
    string ho, ten;
    LayHoTenBangDiem(data->dsLop, printed[0]->dk.MASV, ho, ten);
    assert(ho == "Le" && ten == "Binh");
    LayHoTenBangDiem(data->dsLop, printed[1]->dk.MASV, ho, ten);
    assert(ho == "Le" && ten == "An");
    assert(LayBangDiemIn(data->dsLopTinChi, "2026-2027", 2, "MH1", 1, soDongIn, error) == nullptr);
    assert(soDongIn == 0 && error.empty());
    assert(LayBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH1", 99, soDongIn, error) == nullptr);
    assert(soDongIn == 0 && !error.empty());

    TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM = 9.5F;
    TimDangKy(data->dsLopTinChi, 1, "SV3", viTriDangKy)->dk.DIEM = 10.0F; // Cancelled registration is excluded.
    printed = LayBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH1", 1, soDongIn, error);
    assert(error.empty() && soDongIn == 2);
    assert(printed[0]->dk.MASV == "SV2" && printed[1]->dk.MASV == "SV1");
    assert(ThemVaLuuMonHoc(data->dsMonHoc, data->dsLopTinChi, data->tenFileMonHoc, data->phienBanDuLieu, {"MH2", "SQL", 1, 0}, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, {0, "MH2", "2026-2027", 1, 1, 1, 50}, error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 3, "SV1", error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 3, "SV3", error));
    auto* third = TimLopTinChiTheoMa(data->dsLopTinChi, 3);
    TimDangKy(data->dsLopTinChi, 3, "SV1", viTriDangKy)->dk.DIEM = 7.0F;
    TimDangKy(data->dsLopTinChi, 3, "SV3", viTriDangKy)->dk.DIEM = 6.5F;
    BaoCaoDiemLop report;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L1", error, report);
    assert(error.empty() && report.sinhVien.size() == 2 && report.cotDiem.size() == 2);
    assert(report.sinhVien[0].maSV == "SV1" && report.sinhVien[1].maSV == "SV3");
    assert(report.cotDiem[0].maMon == "MH1");
    assert(report.cotDiem[0].diem[0] == 9.5F && report.cotDiem[0].diem[1] == -1.0F);
    assert(report.cotDiem[1].maMon == "MH2");
    assert(report.cotDiem[1].diem[0] == 7.0F && report.cotDiem[1].diem[1] == 6.5F);
    assert(report.sinhVien[0].diemTrungBinh == 8.875 && report.sinhVien[1].diemTrungBinh == 6.5);
    // A lower or equal result for a repeated subject must not add credits again.
    TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM = 7.5F;
    BaoCaoDiemLop reportDiemThap;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L1", error, reportDiemThap);
    assert(error.empty() && reportDiemThap.cotDiem[0].diem[0] == 8.5F);
    assert(reportDiemThap.sinhVien[0].diemTrungBinh == 8.125);
    TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM = 8.5F;
    BaoCaoDiemLop reportDiemBang;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L1", error, reportDiemBang);
    assert(error.empty() && reportDiemBang.sinhVien[0].diemTrungBinh == 8.125);
    TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM = 9.5F;
    TraCuuDangKy* mangTraCuu = data->dsLopTinChi.dsTraCuu;
    assert(mangTraCuu != nullptr && data->dsLopTinChi.soLuongTraCuu == 6);
    int viTriSV1 = TimViTriDangKyDauTien(data->dsLopTinChi, "SV1");
    assert(viTriSV1 == 0 && mangTraCuu[2].node->dk.MASV == "SV1");
    BaoCaoDiemLop reportL2;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L2", error, reportL2);
    assert(reportL2.sinhVien.size() == 1 && reportL2.cotDiem.size() == 1);
    assert(reportL2.cotDiem[0].diem[0] == 0.0F);
    assert(reportL2.sinhVien[0].diemTrungBinh == 0.0);
    assert(data->dsLopTinChi.dsTraCuu == mangTraCuu);

    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8.50", error));
    assert(!CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == -1);

    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "9", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    assert(HuyDangKyVaLuu(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, 1, "SV1", error));
    assert(!LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == -1);
    assert(TimDangKy(data->dsLopTinChi, 1, "SV2", viTriDangKy)->dk.DIEM == 0.0F);
    BoBanNhapDiem(data->dsLopTinChi.banNhap);

    rows = TaiBangDiem(data->dsLopTinChi, "2026-2027", 1, "MH2", 1, count, error);
    assert(error.empty() && count == 2);
    assert(rows[0]->dk.MASV == "SV1" && rows[1]->dk.MASV == "SV3");
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "10.5", error));
    assert(!LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(TimDangKy(data->dsLopTinChi, 3, "SV1", viTriDangKy)->dk.DIEM == 7.0F);
    assert(TimDangKy(data->dsLopTinChi, 3, "SV3", viTriDangKy)->dk.DIEM == 6.5F);

    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "0", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "", error));
    assert(LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(TimDangKy(data->dsLopTinChi, 3, "SV3", viTriDangKy)->dk.DIEM == -1.0F);
    assert(TimDangKy(data->dsLopTinChi, 3, "SV1", viTriDangKy)->dk.DIEM == 0.0F);
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    third->HUYLOP = true;
    assert(LayBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH2", 1, soDongIn, error) == nullptr);
    assert(soDongIn == 0 && !error.empty());
    assert(!LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(TimDangKy(data->dsLopTinChi, 3, "SV1", viTriDangKy)->dk.DIEM == 0.0F);
    BoBanNhapDiem(data->dsLopTinChi.banNhap);

    // Cột môn được thêm theo thứ tự gặp điểm hợp lệ khi duyệt sinh viên.
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, {"L3", "Lop ba"}, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L3", {"SV5", "Le", "An", "Nam", "0901234567"}, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L3", {"SV6", "Le", "Binh", "Nam", "0901234567"}, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, {0, "MH2", "2026-2027", 2, 1, 1, 50}, error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 4, "SV5", error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 2, "SV6", error));
    TimDangKy(data->dsLopTinChi, 4, "SV5", viTriDangKy)->dk.DIEM = 6.0F;
    TimDangKy(data->dsLopTinChi, 2, "SV6", viTriDangKy)->dk.DIEM = 8.0F;
    BaoCaoDiemLop reportL3;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L3", error, reportL3);
    assert(error.empty() && reportL3.cotDiem.size() == 2);
    assert(reportL3.cotDiem[0].maMon == "MH2" && reportL3.cotDiem[0].diem[0] == 6.0F);
    assert(reportL3.cotDiem[1].maMon == "MH1" && reportL3.cotDiem[1].diem[1] == 8.0F);
    auto* mangL3 = data->dsLopTinChi.dsTraCuu;
    TimDangKy(data->dsLopTinChi, 2, "SV6", viTriDangKy)->dk.DIEM = 9.0F;
    BaoCaoDiemLop reportMoi;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L3", error, reportMoi);
    assert(reportMoi.cotDiem[1].diem[1] == 9.0F && data->dsLopTinChi.dsTraCuu == mangL3);
    assert(HuyDangKyVaLuu(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, 2, "SV6", error));
    BaoCaoDiemLop reportHuy;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L3", error, reportHuy);
    assert(reportHuy.cotDiem.size() == 1 && reportHuy.cotDiem[0].maMon == "MH2");
    assert(reportHuy.sinhVien[0].diemTrungBinh == 6.0);
    assert(reportHuy.sinhVien[1].diemTrungBinh == -1.0);
    assert(data->dsLopTinChi.dsTraCuu == mangL3);
    assert(!XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV6", error));

    // A failed open must preserve saved grades and keep the draft available for retry.
    namespace fs = std::filesystem;
    const auto file = fs::current_path() / "test_score_persistence.txt";
    const auto temp = fs::current_path() / "test_score_persistence.txt.tmp";
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 2, "SV6", error));
    assert(GhiDanhSachLopTinChi(file.u8string(), data->dsLopTinChi, error));
    data->tenFileLopTinChi = file.u8string();

    rows = TaiBangDiem(data->dsLopTinChi, "2026-2027", 2, "MH1", 1, count, error);
    assert(error.empty() && count == 2);
    assert(rows[0]->dk.MASV == "SV1" && rows[1]->dk.MASV == "SV6");
    // Edit in reverse row order; file writing still follows the original register order.
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "6", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "8", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "7", error));

    // A reload requires resolving unsaved edits before replacing the registration nodes.
    assert(!NapDanhSachLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi,
        data->phienBanDuLieu, file.u8string(), error));
    assert(!error.empty() && data->dsLopTinChi.banNhap.bangDiem == rows);
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    data->tenFileLopTinChi = (file / "khongtheghi.txt").u8string();
    assert(!LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error) && !error.empty());
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM == 9.5F);
    assert(TimDangKy(data->dsLopTinChi, 2, "SV6", viTriDangKy)->dk.DIEM == -1.0F);
    printed = LayBangDiemIn(data->dsLopTinChi, "2026-2027", 2, "MH1", 1, soDongIn, error);
    assert(error.empty() && soDongIn == 1);
    assert(printed[0]->dk.MASV == "SV1" && printed[0]->dk.DIEM == 9.5F);
    BaoCaoDiemLop reportAfterFailure;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L1", error, reportAfterFailure);
    assert(error.empty() && reportAfterFailure.sinhVien[0].diemTrungBinh == 9.5);
    assert(reportAfterFailure.sinhVien[1].diemTrungBinh == -1.0);
    DS_LTC saved{};
    assert(DocDanhSachLopTinChi(file.u8string(), saved, nullptr, error));
    assert(TimDangKy(saved, 2, "SV1", viTriDangKy)->dk.DIEM == 9.5F);
    GiaiPhongDanhSachLopTinChi(saved, nullptr);

    // Direct writes succeed even when the former temporary path is blocked.
    data->tenFileLopTinChi = file.u8string();
    assert(fs::create_directory(temp));
    assert(LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(fs::remove(temp));
    assert(!CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM == 8.0F);
    assert(TimDangKy(data->dsLopTinChi, 2, "SV6", viTriDangKy)->dk.DIEM == 7.0F);
    assert(DocDanhSachLopTinChi(file.u8string(), saved, nullptr, error));
    assert(TimDangKy(saved, 2, "SV1", viTriDangKy)->dk.DIEM == 8.0F);
    assert(TimDangKy(saved, 2, "SV6", viTriDangKy)->dk.DIEM == 7.0F);
    assert(TimLopTinChiTheoMa(saved, 2)->dssvdk->dk.MASV == "SV1");
    assert(TimDangKy(saved, 1, "SV2", viTriDangKy)->dk.DIEM == 0.0F);
    GiaiPhongDanhSachLopTinChi(saved, nullptr);

    // A clean draft is closed before a reload, including when the file has a different row order.
    PTRDK& dauDangKy = TimLopTinChiTheoMa(data->dsLopTinChi, 2)->dssvdk;
    PTRDK dangKyThuHai = dauDangKy->next;
    dauDangKy->next = dangKyThuHai->next;
    dangKyThuHai->next = dauDangKy;
    dauDangKy = dangKyThuHai;
    assert(GhiDanhSachLopTinChi(file.u8string(), data->dsLopTinChi, error));
    assert(NapDanhSachLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi,
        data->phienBanDuLieu, file.u8string(), error));
    assert(data->dsLopTinChi.banNhap.bangDiem == nullptr && data->dsLopTinChi.banNhap.soDong == 0);
    assert(data->dsLopTinChi.mangSinhVienDangKy == nullptr);
    assert(!SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    assert(!LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    rows = TaiBangDiem(data->dsLopTinChi, "2026-2027", 2, "MH1", 1, count, error);
    assert(error.empty() && count == 2 && rows[0]->dk.MASV == "SV6" && rows[0]->dk.DIEM == 7.0F);
    GiaiPhongDanhSachDangKy(data->dsLopTinChi, *TimLopTinChiTheoMa(data->dsLopTinChi, 2));
    assert(data->dsLopTinChi.banNhap.bangDiem == nullptr);
    assert(!SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    assert(fs::remove(file));

    data->clear();
    assert(data->dsLopTinChi.dsTraCuu == nullptr && !data->dsLopTinChi.daTaoTraCuu);
    assert(TimSinhVienTheoMa(data->dsLop, "SV1") == nullptr);
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "missing", error, report);
    assert(!error.empty());
    assert(report.sinhVien.phanTu == nullptr && report.sinhVien.empty());
    assert(report.cotDiem.phanTu == nullptr && report.cotDiem.empty());

    GiaiPhongBaoCaoDiem(report);
    GiaiPhongBaoCaoDiem(reportDiemThap);
    GiaiPhongBaoCaoDiem(reportDiemBang);
    GiaiPhongBaoCaoDiem(reportL2);
    GiaiPhongBaoCaoDiem(reportL3);
    GiaiPhongBaoCaoDiem(reportMoi);
    GiaiPhongBaoCaoDiem(reportHuy);
    GiaiPhongBaoCaoDiem(reportAfterFailure);
    assert(std::filesystem::remove(fileLopSinhVien));
    assert(std::filesystem::remove(fileMonHoc));
    assert(std::filesystem::remove(fileLopTinChiBanDau));
    return 0;
}
