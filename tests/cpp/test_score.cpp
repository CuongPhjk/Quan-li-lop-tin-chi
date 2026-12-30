#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <memory>
#include "../../backend/src/KhaiBao.h"

const PTRDK* NapBangDiemKiemThu(DuLieuKiemThu& data, string nienKhoa, int hocKy,
    string maMH, int nhom, int& count, string& error) {
    PTRDK node = BatDauNhapDiem(data.dsLopTinChi, nienKhoa, hocKy, maMH, nhom, error);
    count = 0;
    if (!error.empty()) return nullptr;

    int viTri;
    string maSV, ho, ten;
    float diem;
    while (LayDongNhapDiemTiepTheo(data.dsLop, data.dsLopTinChi.banNhap, node,
                                  viTri, maSV, ho, ten, diem)) {
        assert(viTri == count++);
        assert(data.dsLopTinChi.banNhap.bangDiem[viTri]->dk.MASV == maSV);
        assert(data.dsLopTinChi.banNhap.bangDiem[viTri]->dk.DIEM == diem);
    }
    assert(data.dsLopTinChi.banNhap.soDong == count);
    return data.dsLopTinChi.banNhap.bangDiem;
}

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
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 1, "SV3", error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 1, "SV1", error));
    // Tạo dữ liệu đã hủy để kiểm tra việc loại khỏi bảng điểm.
    TimDangKy(data->dsLopTinChi, 1, "SV3", viTriDangKy)->dk.HUYDK = true;
    --TimLopTinChiTheoMa(data->dsLopTinChi, 1)->soDangKyHieuLuc;
    assert(GhiDanhSachLopTinChi(data->tenFileLopTinChi, data->dsLopTinChi, error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 2, "SV1", error));

    BanNhapDiem& banNhap = data->dsLopTinChi.banNhap;
    PTRDK node = BatDauNhapDiem(data->dsLopTinChi, "2026-2027", 1, "MH1", 1, error);
    assert(error.empty() && node == data->dsLopTinChi.nodes[0]->dssvdk);
    assert(banNhap.soDong == 0 && banNhap.soDongDaSua == 0);
    assert(banNhap.bangDiem && banNhap.diemDangNhap && banNhap.dsDongDaSua);

    int viTri;
    string maDiem, hoDiem, tenDiem;
    float diem;
    assert(LayDongNhapDiemTiepTheo(data->dsLop, banNhap, node,
                                 viTri, maDiem, hoDiem, tenDiem, diem));
    assert(viTri == 0 && banNhap.soDong == 1 && maDiem == "SV2");
    assert(hoDiem == "Le" && tenDiem == "Binh" && diem == -1.0F);
    assert(banNhap.diemDangNhap[0].empty());
    assert(!SuaBanNhapDiem(banNhap, 1, "8", error));
    assert(LayDongNhapDiemTiepTheo(data->dsLop, banNhap, node,
                                 viTri, maDiem, hoDiem, tenDiem, diem));
    assert(viTri == 1 && banNhap.soDong == 2 && maDiem == "SV1");
    assert(hoDiem == "Le" && tenDiem == "Cuong" && diem == -1.0F);
    assert(!LayDongNhapDiemTiepTheo(data->dsLop, banNhap, node,
                                  viTri, maDiem, hoDiem, tenDiem, diem));
    assert(node == nullptr && banNhap.diemDangNhap[1].empty());
    int count = banNhap.soDong;
    const PTRDK* rows = banNhap.bangDiem;
    assert(rows[0] == data->dsLopTinChi.nodes[0]->dssvdk && rows[1] == rows[0]->next->next);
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
    assert(BatDauNhapDiem(data->dsLopTinChi, "2026-2027", 2, "MH1", 1, error) == nullptr);
    assert(!error.empty() && banNhap.bangDiem == rows && banNhap.soDongDaSua == 1);
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "", error));
    assert(!CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8.5", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "6", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8.5", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "7", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    string maSVIn, ho, ten;
    float diemIn;
    PTRDK printed = BatDauBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH1", 1, error);
    assert(LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(maSVIn == "SV2" && diemIn == -1);
    assert(LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(maSVIn == "SV1" && diemIn == -1);
    assert(!LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(printed == nullptr && error.empty() && CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(data->dsLopTinChi.banNhap.soDongDaSua == 2 && data->dsLopTinChi.banNhap.dsDongDaSua[0] == 0
           && data->dsLopTinChi.banNhap.dsDongDaSua[1] == 1);
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == -1);
    assert(!LuuDiem(data->dsLopTinChi, "", data->phienBanDuLieu, error) && !error.empty());
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == -1);
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "0", error));
    assert(LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(!CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == 8.5F);
    assert(TimDangKy(data->dsLopTinChi, 1, "SV2", viTriDangKy)->dk.DIEM == 0);
    assert(TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM == -1);

    printed = BatDauBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH1", 1, error);
    assert(error.empty() && printed == rows[0]);
    assert(LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(maSVIn == "SV2" && diemIn == 0 && ho == "Le" && ten == "Binh");
    assert(printed == rows[0]->next && printed->dk.HUYDK);
    assert(LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(maSVIn == "SV1" && diemIn == 8.5F && ho == "Le" && ten == "An");
    assert(!LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(printed == nullptr && data->dsLopTinChi.banNhap.bangDiem == rows);
    printed = BatDauBangDiemIn(data->dsLopTinChi, "2026-2027", 2, "MH1", 1, error);
    assert(error.empty() && LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(maSVIn == "SV1" && diemIn == -1);
    assert(!LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(BatDauBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH1", 99, error) == nullptr);
    assert(!error.empty());

    TimDangKy(data->dsLopTinChi, 2, "SV1", viTriDangKy)->dk.DIEM = 9.5F;
    TimDangKy(data->dsLopTinChi, 1, "SV3", viTriDangKy)->dk.DIEM = 10.0F; // Cancelled registration is excluded.
    printed = BatDauBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH1", 1, error);
    assert(error.empty());
    assert(LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn) && maSVIn == "SV2");
    assert(LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn) && maSVIn == "SV1");
    assert(!LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(ThemVaLuuMonHoc(data->dsMonHoc, data->dsLopTinChi, data->tenFileMonHoc, data->phienBanDuLieu, {"MH2", "SQL", 1, 0}, error));
    assert(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root, data->tenFileLopTinChi, data->phienBanDuLieu, {0, "MH2", "2026-2027", 1, 1, 1, 50}, error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 3, "SV1", error));
    assert(DangKyVaLuu(data->dsLopTinChi, data->dsLop, data->tenFileLopTinChi, data->phienBanDuLieu, 3, "SV3", error));
    auto* third = TimLopTinChiTheoMa(data->dsLopTinChi, 3);
    TimDangKy(data->dsLopTinChi, 3, "SV1", viTriDangKy)->dk.DIEM = 7.0F;
    TimDangKy(data->dsLopTinChi, 3, "SV3", viTriDangKy)->dk.DIEM = 6.5F;
    BaoCaoDiemLop report;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L1", error, report);
    assert(error.empty() && report.soSinhVien == 2 && report.soCot == 2);
    assert(report.sinhVien[0].node == TimSinhVienTheoMa(data->dsLop, "SV1"));
    assert(report.sinhVien[1].node == TimSinhVienTheoMa(data->dsLop, "SV3"));
    assert(report.sinhVien[0].node->sv.MASV == "SV1" && report.sinhVien[1].node->sv.MASV == "SV3");
    assert(report.cotDiem[0].maMon == "MH1");
    assert(report.cotDiem[0].diem[0] == 9.5F && report.cotDiem[0].diem[1] == -1.0F);
    assert(report.cotDiem[1].maMon == "MH2");
    assert(report.cotDiem[1].diem[0] == 7.0F && report.cotDiem[1].diem[1] == 6.5F);
    assert(report.sinhVien[0].diemTrungBinh == 8.875 && report.sinhVien[1].diemTrungBinh == 6.5);
    // Số môn truyền vào có thể lệch với cây môn học. Báo lỗi và dọn cả kết quả đã gom.
    BaoCaoDiemLop reportThieuSucChua;
    for (int soMonHoc : {0, 1}) {
        LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, soMonHoc, "L1", error, reportThieuSucChua);
        assert(error == u8"Số cột điểm vượt quá số môn học của báo cáo.");
        assert(reportThieuSucChua.soCot == 0 && reportThieuSucChua.cotDiem == nullptr);
        assert(reportThieuSucChua.soSinhVien == 0 && reportThieuSucChua.sinhVien == nullptr);
    }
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
    assert(reportL2.soSinhVien == 1 && reportL2.soCot == 1);
    assert(reportL2.cotDiem[0].diem[0] == 0.0F);
    assert(reportL2.sinhVien[0].diemTrungBinh == 0.0);
    assert(data->dsLopTinChi.dsTraCuu == mangTraCuu);
    // Đổi lớp đã thay mảng theo mã nhưng các node của báo cáo cũ vẫn còn.
    assert(data->dsLop.maLopDangGiu == "L2" && report.sinhVien[0].node == student);
    assert(report.sinhVien[0].node->sv.TEN == "An");

    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "8.50", error));
    assert(!CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == -1);

    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "9", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    BoBanNhapDiem(data->dsLopTinChi.banNhap);
    // Nạp dữ liệu đăng ký đã hủy sau khi đóng bản nháp.
    TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.HUYDK = true;
    --TimLopTinChiTheoMa(data->dsLopTinChi, 1)->soDangKyHieuLuc;
    assert(GhiDanhSachLopTinChi(data->tenFileLopTinChi, data->dsLopTinChi, error));
    rows = NapBangDiemKiemThu(*data, "2026-2027", 1, "MH1", 1, count, error);
    assert(error.empty() && count == 1 && rows[0]->dk.MASV == "SV2");
    assert(TimDangKy(data->dsLopTinChi, 1, "SV1", viTriDangKy)->dk.DIEM == -1);
    assert(TimDangKy(data->dsLopTinChi, 1, "SV2", viTriDangKy)->dk.DIEM == 0.0F);
    BoBanNhapDiem(data->dsLopTinChi.banNhap);

    rows = NapBangDiemKiemThu(*data, "2026-2027", 1, "MH2", 1, count, error);
    assert(error.empty() && count == 2);
    assert(rows[0]->dk.MASV == "SV1" && rows[1]->dk.MASV == "SV3");
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "10", error));
    assert(CoDiemChuaLuu(data->dsLopTinChi.banNhap));
    assert(TimDangKy(data->dsLopTinChi, 3, "SV1", viTriDangKy)->dk.DIEM == 7.0F);
    assert(TimDangKy(data->dsLopTinChi, 3, "SV3", viTriDangKy)->dk.DIEM == 6.5F);

    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "0", error));
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 1, "", error));
    assert(LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    assert(TimDangKy(data->dsLopTinChi, 3, "SV3", viTriDangKy)->dk.DIEM == -1.0F);
    assert(TimDangKy(data->dsLopTinChi, 3, "SV1", viTriDangKy)->dk.DIEM == 0.0F);
    assert(SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    third->HUYLOP = true;
    assert(BatDauBangDiemIn(data->dsLopTinChi, "2026-2027", 1, "MH2", 1, error) == nullptr);
    assert(!error.empty());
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
    assert(error.empty() && reportL3.soCot == 2);
    assert(reportL3.cotDiem[0].maMon == "MH2" && reportL3.cotDiem[0].diem[0] == 6.0F);
    assert(reportL3.cotDiem[1].maMon == "MH1" && reportL3.cotDiem[1].diem[1] == 8.0F);
    auto* mangL3 = data->dsLopTinChi.dsTraCuu;
    TimDangKy(data->dsLopTinChi, 2, "SV6", viTriDangKy)->dk.DIEM = 9.0F;
    BaoCaoDiemLop reportMoi;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L3", error, reportMoi);
    assert(reportMoi.cotDiem[1].diem[1] == 9.0F && data->dsLopTinChi.dsTraCuu == mangL3);
    TimDangKy(data->dsLopTinChi, 2, "SV6", viTriDangKy)->dk.HUYDK = true;
    --TimLopTinChiTheoMa(data->dsLopTinChi, 2)->soDangKyHieuLuc;
    assert(GhiDanhSachLopTinChi(data->tenFileLopTinChi, data->dsLopTinChi, error));
    BaoCaoDiemLop reportHuy;
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "L3", error, reportHuy);
    assert(reportHuy.soCot == 1 && reportHuy.cotDiem[0].maMon == "MH2");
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

    rows = NapBangDiemKiemThu(*data, "2026-2027", 2, "MH1", 1, count, error);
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
    printed = BatDauBangDiemIn(data->dsLopTinChi, "2026-2027", 2, "MH1", 1, error);
    assert(error.empty());
    assert(LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(maSVIn == "SV1" && diemIn == 9.5F);
    assert(LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
    assert(maSVIn == "SV6" && diemIn == -1);
    assert(!LayDongDiemInTiepTheo(data->dsLop, printed, maSVIn, ho, ten, diemIn));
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
    assert(!SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    assert(!LuuDiem(data->dsLopTinChi, data->tenFileLopTinChi, data->phienBanDuLieu, error));
    rows = NapBangDiemKiemThu(*data, "2026-2027", 2, "MH1", 1, count, error);
    assert(error.empty() && count == 2 && rows[0]->dk.MASV == "SV6" && rows[0]->dk.DIEM == 7.0F);
    GiaiPhongDanhSachDangKy(data->dsLopTinChi, *TimLopTinChiTheoMa(data->dsLopTinChi, 2));
    assert(data->dsLopTinChi.banNhap.bangDiem == nullptr);
    assert(!SuaBanNhapDiem(data->dsLopTinChi.banNhap, 0, "9", error));
    assert(BatDauNhapDiem(data->dsLopTinChi, "2026-2027", 2, "MH1", 1, error) == nullptr);
    assert(error.empty() && banNhap.soDong == 0 && banNhap.bangDiem == nullptr);
    // Điểm cũ có nhiều chữ số phải sửa được và giữ nguyên khi chỉ sửa dòng khác.
    {
        std::ofstream tep(file);
        tep << "1|MH1|2026-2027|1|1|1|50|0\nSV1|8.1234567|0\nSV2|6.543219|0\n#\n";
    }
    assert(DocDanhSachLopTinChi(file.string(), data->dsLopTinChi, data->dsMonHoc.root, error));
    rows = NapBangDiemKiemThu(*data, "2026-2027", 1, "MH1", 1, count, error);
    assert(count == 2 && !CoDiemChuaLuu(banNhap));
    assert(SuaBanNhapDiem(banNhap, 0, "9", error) && banNhap.soDongDaSua == 1);
    assert(SuaBanNhapDiem(banNhap, 0, "8.1234567", error) && !CoDiemChuaLuu(banNhap));
    assert(SuaBanNhapDiem(banNhap, 0, "9", error) && banNhap.dsDongDaSua[0] == 0);
    assert(LuuDiem(data->dsLopTinChi, file.string(), data->phienBanDuLieu, error));
    assert(rows[0]->dk.DIEM == 9.0F && !CoDiemChuaLuu(banNhap));
    assert(DocDanhSachLopTinChi(file.string(), saved, nullptr, error));
    assert(TimDangKy(saved, 1, "SV1", viTriDangKy)->dk.DIEM == 9.0F);
    assert(TimDangKy(saved, 1, "SV2", viTriDangKy)->dk.DIEM == 6.543219F);
    GiaiPhongDanhSachLopTinChi(saved, nullptr);
    assert(fs::remove(file));

    data->clear();
    assert(data->dsLopTinChi.dsTraCuu == nullptr && !data->dsLopTinChi.daTaoTraCuu);
    assert(TimSinhVienTheoMa(data->dsLop, "SV1") == nullptr);
    assert(ThemLop(data->dsLop, {"LEMPTY", "Lop rong"}, error));
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "LEMPTY", error, report);
    assert(error.empty() && report.soSinhVien == 0 && report.soCot == 0);
    LapBaoCaoDiem(data->dsLop, data->dsLopTinChi, data->dsMonHoc.root, data->dsMonHoc.soMonHoc, "missing", error, report);
    assert(!error.empty());
    assert(report.sinhVien == nullptr && report.soSinhVien == 0);
    assert(report.cotDiem == nullptr && report.soCot == 0);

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
