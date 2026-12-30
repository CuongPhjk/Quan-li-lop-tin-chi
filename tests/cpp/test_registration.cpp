#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <memory>
#include <string>

#include "../../backend/src/KhaiBao.h"

namespace {

void TaoDuLieuCoBan(DuLieuKiemThu& duLieu, std::string& loi) {
    std::string nienKhoa = NienKhoaHienTai();
    assert(ThemMonHoc(duLieu.dsMonHoc.root, duLieu.dsMonHoc.soMonHoc, duLieu.dsLopTinChi, Monhoc{"INT100", "Mang may tinh", 3, 0}, loi
    ));
    assert(ThemMonHoc(duLieu.dsMonHoc.root, duLieu.dsMonHoc.soMonHoc, duLieu.dsLopTinChi, Monhoc{"INT101", "Co so du lieu", 3, 1}, loi
    ));
    assert(ThemLop(
        duLieu.dsLop, Lop{"D21CQCN01", "Cong nghe thong tin", nullptr}, loi
    ));
    assert(ThemSinhVien(
        duLieu.dsLop, "D21CQCN01",
        Sinhvien{"N21DCCN002", "Tran Thi", "Binh", u8"Nữ", "0987654321"},
        loi
    ));
    assert(ThemSinhVien(
        duLieu.dsLop, "D21CQCN01",
        Sinhvien{"N21DCCN001", "Nguyen Van", "An", "Nam", "0901234567"},
        loi
    ));

    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root,
        Loptinchi{0, "INT100", nienKhoa, 1, 1, 1, 2, false, nullptr},
        loi
    ));
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root,
        Loptinchi{0, "INT100", nienKhoa, 1, 2, 1, 2, false, nullptr},
        loi
    ));
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root,
        Loptinchi{0, "INT101", nienKhoa, 1, 1, 1, 1, false, nullptr},
        loi
    ));
    assert(ThemLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsMonHoc.root,
        Loptinchi{0, "INT101", nienKhoa, 2, 1, 1, 2, false, nullptr},
        loi
    ));
    TimLopTinChiTheoMa(duLieu.dsLopTinChi, 4)->HUYLOP = true;
}

struct DongLopMongDoi {
    int maLopTC;
    bool daDangKy;
};

void KiemTraDanhSachLopDangKy(DS_LTC& dsLTC, string maSV, int hocKy,
    std::initializer_list<DongLopMongDoi> danhSach) {
    const string nienKhoa = NienKhoaHienTai();
    int viTriLop = 0;
    int viTriDangKy = BatDauDuyetLopDangKy(dsLTC, maSV);
    bool daDangKy;
    for (const DongLopMongDoi& mongDoi : danhSach) {
        const Loptinchi* lop = LayDongLopDangKyTiepTheo(
            dsLTC, maSV, nienKhoa, hocKy, viTriLop, viTriDangKy, daDangKy);
        assert(lop == TimLopTinChiTheoMa(dsLTC, mongDoi.maLopTC) && lop != nullptr);
        assert(daDangKy == mongDoi.daDangKy);
    }
    assert(LayDongLopDangKyTiepTheo(dsLTC, maSV, nienKhoa, hocKy,
                                   viTriLop, viTriDangKy, daDangKy) == nullptr);
}

}  // namespace

int main() {
    DuLieuKiemThu duLieu;
    std::string loi;
    TaoDuLieuCoBan(duLieu, loi);

    assert(!DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 1, "KHONGTONTAI", loi
    ));
    assert(DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 1, "N21DCCN002", loi
    ));
    assert(DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 1, "N21DCCN001", loi
    ));
    Loptinchi* lopMot = TimLopTinChiTheoMa(duLieu.dsLopTinChi, 1);
    assert(lopMot != nullptr);
    assert(lopMot->dssvdk->dk.MASV == "N21DCCN002");
    assert(lopMot->dssvdk->next->dk.MASV == "N21DCCN001");
    assert(lopMot->soDangKyHieuLuc == 2);

    assert(!DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 1, "N21DCCN001", loi
    ));
    assert(loi == "Sinh viên đã đăng ký lớp tín chỉ này.");
    assert(!DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 2, "N21DCCN001", loi
    ));
    assert(loi == "Sinh viên đã đăng ký môn học này trong cùng học kỳ.");
    assert(DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 3, "N21DCCN001", loi
    ));
    assert(!DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 3, "N21DCCN002", loi
    ));
    assert(!DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 4, "N21DCCN001", loi
    ));

    assert(lopMot->soDangKyHieuLuc == 2);
    // Tạo dữ liệu đăng ký đã hủy để kiểm tra khả năng đọc và đăng ký lại.
    int viTriDangKy;
    TimDangKy(duLieu.dsLopTinChi, 1, "N21DCCN001", viTriDangKy)->dk.HUYDK = true;
    --lopMot->soDangKyHieuLuc;
    assert(lopMot->soDangKyHieuLuc == 1);
    assert(TimDangKy(duLieu.dsLopTinChi, 1, "N21DCCN001", viTriDangKy)->dk.HUYDK);
    assert(lopMot->soDangKy == 2);
    assert(TimDangKy(duLieu.dsLopTinChi, 2, "N21DCCN001", viTriDangKy) == nullptr);
    DS_LTC& dsLTC = duLieu.dsLopTinChi;
    assert(dsLTC.daTaoTraCuu && dsLTC.soLuongTraCuu == 3);
    assert(dsLTC.sucChuaTraCuu >= 4);
    TraCuuDangKy* mangCu = dsLTC.dsTraCuu;
    assert(DangKyLopTinChi(
        dsLTC, duLieu.dsLop, 2, "N21DCCN001", loi
    ));
    assert(dsLTC.daTaoTraCuu && dsLTC.dsTraCuu == mangCu);
    assert(dsLTC.soLuongTraCuu == 4);
    for (int i = 0; i < 3; ++i) {
        assert(dsLTC.dsTraCuu[i].node->dk.MASV == "N21DCCN001");
        assert(dsLTC.dsTraCuu[i].lopTinChi->MALOPTC == i + 1);
    }
    assert(dsLTC.dsTraCuu[3].node == lopMot->dssvdk);
    // Không khôi phục đăng ký đã hủy nếu sinh viên đang học cùng môn ở nhóm khác.
    assert(!DangKyLopTinChi(dsLTC, duLieu.dsLop, 1, "N21DCCN001", loi));
    assert(loi == "Sinh viên đã đăng ký môn học này trong cùng học kỳ.");
    assert(lopMot->soDangKyHieuLuc == 1 && dsLTC.soLuongTraCuu == 4);
    assert(TimDangKy(dsLTC, 1, "N21DCCN001", viTriDangKy)->dk.HUYDK);

    KiemTraDanhSachLopDangKy(dsLTC, "n21dccn001", 1, {{1, false}, {2, true}, {3, true}});
    KiemTraDanhSachLopDangKy(dsLTC, "N21DCCN002", 1, {{1, true}, {2, false}, {3, false}});
    KiemTraDanhSachLopDangKy(dsLTC, "KHONGTONTAI", 1, {{1, false}, {2, false}, {3, false}});
    KiemTraDanhSachLopDangKy(dsLTC, "N21DCCN001", 2, {});
    assert(dsLTC.dsTraCuu == mangCu);

    int tongSoDangKy;
    bool lopDaHuy, conHieuLuc;
    string tuKhoaDangKy, maSVDangKy, hoTenDangKy, trangThaiDangKy;
    PTRDK nodeDangKy = BatDauDanhSachDangKy(duLieu.dsLopTinChi, 1, tuKhoaDangKy,
                                            tongSoDangKy, lopDaHuy, loi);
    assert(loi.empty() && tongSoDangKy == 2 && !lopDaHuy);
    assert(nodeDangKy == lopMot->dssvdk);
    assert(LayDongDangKyTiepTheo(duLieu.dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, loi));
    assert(maSVDangKy == "N21DCCN002" && trangThaiDangKy == "Đang đăng ký" && conHieuLuc);
    assert(LayDongDangKyTiepTheo(duLieu.dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, loi));
    assert(maSVDangKy == "N21DCCN001" && trangThaiDangKy == "Đã hủy" && !conHieuLuc);
    assert(nodeDangKy == nullptr);
    assert(BatDauDanhSachDangKy(dsLTC, 4, tuKhoaDangKy, tongSoDangKy, lopDaHuy, loi) == nullptr);
    assert(loi.empty() && tongSoDangKy == 0 && lopDaHuy);
    assert(BatDauDanhSachDangKy(dsLTC, 999, tuKhoaDangKy, tongSoDangKy, lopDaHuy, loi) == nullptr);
    assert(loi == "Không tìm thấy lớp tín chỉ.");

    assert(ThemLopTinChi(dsLTC, duLieu.dsMonHoc.root,
        Loptinchi{0, "INT101", NienKhoaHienTai(), 2, 2, 1, 2, false, nullptr}, loi));
    assert(DangKyLopTinChi(dsLTC, duLieu.dsLop, 5, "N21DCCN001", loi));
    assert(dsLTC.soLuongTraCuu == 5 && dsLTC.sucChuaTraCuu >= 5);
    assert(dsLTC.dsTraCuu[3].lopTinChi->MALOPTC == 5);
    assert(dsLTC.dsTraCuu[3].viTriLopTinChi == 4);
    mangCu = dsLTC.dsTraCuu;
    assert(XoaLopTinChi(dsLTC, duLieu.dsMonHoc.root, 4, loi));
    assert(dsLTC.daTaoTraCuu && dsLTC.dsTraCuu == mangCu);
    assert(dsLTC.dsTraCuu[3].viTriLopTinChi == 3);
    assert(dsLTC.nodes[3] == dsLTC.dsTraCuu[3].lopTinChi);
    KiemTraDanhSachLopDangKy(dsLTC, "N21DCCN001", 2, {{5, true}});
    PTRDK nodeDangKyCu = TimDangKy(dsLTC, 5, "N21DCCN001", viTriDangKy);
    nodeDangKyCu->dk.HUYDK = true;
    nodeDangKyCu->dk.DIEM = 8.5F;
    --dsLTC.nodes[3]->soDangKyHieuLuc;
    assert(dsLTC.nodes[3]->soDangKy == 1 && dsLTC.nodes[3]->soDangKyHieuLuc == 0);
    assert(DangKyLopTinChi(dsLTC, duLieu.dsLop, 5, "N21DCCN001", loi));
    assert(dsLTC.nodes[3]->soDangKy == 1 && dsLTC.nodes[3]->soDangKyHieuLuc == 1);
    assert(TimDangKy(dsLTC, 5, "N21DCCN001", viTriDangKy) == nodeDangKyCu);
    assert(!nodeDangKyCu->dk.HUYDK && nodeDangKyCu->dk.DIEM == -1.0F);
    assert(dsLTC.daTaoTraCuu && dsLTC.dsTraCuu == mangCu && dsLTC.soLuongTraCuu == 5);
    KiemTraDanhSachLopDangKy(dsLTC, "N21DCCN001", 2, {{5, true}});

    std::filesystem::path fileDangKy =
        std::filesystem::current_path() / "registration_test.txt";
    {
        std::ofstream tep(fileDangKy);
    }
    std::unique_ptr<DuLieuKiemThu> duLieuGhiFile(new DuLieuKiemThu());
    TaoDuLieuCoBan(*duLieuGhiFile, loi);
    duLieuGhiFile->tenFileLopTinChi = fileDangKy.string();
    assert(DangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->dsLop, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN001", loi));
    KiemTraDanhSachLopDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001", 1,
                            {{1, true}, {2, false}, {3, false}});
    Loptinchi* lopCanKiemTra = TimLopTinChiTheoMa(duLieuGhiFile->dsLopTinChi, 1);
    assert(lopCanKiemTra->soDangKyHieuLuc == 1);
    assert(SinhVienDaDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001"));
    assert(!SinhVienDaDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN002"));
    assert(duLieuGhiFile->dsLopTinChi.soLuongTraCuu == 1);

    // Đường dẫn trống cũng phải báo lỗi ghi file; dữ liệu RAM vẫn đã thay đổi.
    duLieuGhiFile->tenFileLopTinChi.clear();
    int phienBanTruocLoi = duLieuGhiFile->phienBanDuLieu.dangKy;
    assert(!DangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->dsLop, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN002", loi));
    assert(loi == "Không thể mở tệp dữ liệu để ghi: ");
    assert(duLieuGhiFile->phienBanDuLieu.dangKy == phienBanTruocLoi + 1);
    assert(lopCanKiemTra->soDangKyHieuLuc == 2);
    duLieuGhiFile->tenFileLopTinChi = (fileDangKy / "khongtheghi.txt").string();
    TimDangKy(duLieuGhiFile->dsLopTinChi, 1, "N21DCCN001", viTriDangKy)->dk.HUYDK = true;
    --lopCanKiemTra->soDangKyHieuLuc;
    assert(!GhiDanhSachLopTinChi(duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->dsLopTinChi, loi));
    assert(lopCanKiemTra->soDangKyHieuLuc == 1);
    KiemTraDanhSachLopDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001", 1,
                            {{1, false}, {2, false}, {3, false}});
    assert(SinhVienDaDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN002"));
    assert(SinhVienDaDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001"));
    duLieuGhiFile->tenFileLopTinChi = fileDangKy.string();

    std::unique_ptr<DuLieuKiemThu> duLieuDocLai(new DuLieuKiemThu());
    TaoDuLieuCoBan(*duLieuDocLai, loi);
    assert(DocDanhSachLopTinChi(
        fileDangKy.string(), duLieuDocLai->dsLopTinChi, duLieuDocLai->dsMonHoc.root, loi
    ));
    PTRDK dangKyDocLai = TimDangKy(duLieuDocLai->dsLopTinChi, 1, "N21DCCN001", viTriDangKy);
    assert(dangKyDocLai != nullptr && !dangKyDocLai->dk.HUYDK);
    nodeDangKy = BatDauDanhSachDangKy(duLieuDocLai->dsLopTinChi, 1, tuKhoaDangKy,
                                      tongSoDangKy, lopDaHuy, loi);
    assert(loi.empty() && tongSoDangKy == 1 && nodeDangKy == dangKyDocLai);
    assert(LayDongDangKyTiepTheo(duLieuDocLai->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, loi));
    assert(maSVDangKy == "N21DCCN001" && nodeDangKy == nullptr);
    assert(TimLopTinChiTheoMa(duLieuDocLai->dsLopTinChi, 1)->soDangKy == 1);
    assert(!SinhVienDaDangKy(duLieuDocLai->dsLopTinChi, "N21DCCN002"));
    duLieuGhiFile->tenFileLopTinChi = (fileDangKy / "khongtheghi.txt").string();
    assert(!DangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->dsLop, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN001", loi));
    assert(lopCanKiemTra->soDangKyHieuLuc == 2);
    KiemTraDanhSachLopDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001", 1,
                            {{1, true}, {2, false}, {3, false}});
    duLieuGhiFile->tenFileLopTinChi = fileDangKy.string();
    TimDangKy(duLieuGhiFile->dsLopTinChi, 1, "N21DCCN001", viTriDangKy)->dk.HUYDK = true;
    --lopCanKiemTra->soDangKyHieuLuc;
    assert(GhiDanhSachLopTinChi(duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->dsLopTinChi, loi));
    assert(lopCanKiemTra->soDangKyHieuLuc == 1);
    assert(DocDanhSachLopTinChi(fileDangKy.string(), duLieuDocLai->dsLopTinChi, duLieuDocLai->dsMonHoc.root, loi));
    assert(TimDangKy(duLieuDocLai->dsLopTinChi, 1, "N21DCCN001", viTriDangKy)->dk.HUYDK);
    assert(TimLopTinChiTheoMa(duLieuDocLai->dsLopTinChi, 1)->soDangKyHieuLuc == 1);
    assert(DangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->dsLop, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN001", loi));
    assert(lopCanKiemTra->soDangKyHieuLuc == 2);
    assert(SinhVienDaDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001"));
    assert(SinhVienDaDangKy(duLieuDocLai->dsLopTinChi, "N21DCCN001"));
    {
        std::ofstream tep(fileDangKy, std::ios::trunc);
        tep << "1|INT101|" << NienKhoaHienTai() << "|1|1|1|2|0\n"
            << "N21DCCN002|8.5|0\n#\n";
    }
    assert(DocDanhSachLopTinChi(fileDangKy.string(), duLieuDocLai->dsLopTinChi, duLieuDocLai->dsMonHoc.root, loi));
    nodeDangKy = BatDauDanhSachDangKy(duLieuDocLai->dsLopTinChi, 1, tuKhoaDangKy,
                                      tongSoDangKy, lopDaHuy, loi);
    assert(loi.empty() && tongSoDangKy == 1);
    assert(nodeDangKy == duLieuDocLai->dsLopTinChi.nodes[0]->dssvdk && nodeDangKy->dk.DIEM == 8.5F);
    assert(LayDongDangKyTiepTheo(duLieuDocLai->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, loi));
    assert(maSVDangKy == "N21DCCN002" && nodeDangKy == nullptr);

    // File cũ có đăng ký mà mã sinh viên không tồn tại: trả lỗi khi duyệt tới node đó.
    {
        std::ofstream tep(fileDangKy, std::ios::trunc);
        tep << "1|INT101|" << NienKhoaHienTai() << "|1|1|1|2|0\n"
            << "N21DCCN002|8.5|0\nN21DCCN999|-1|0\n#\n";
    }
    assert(DocDanhSachLopTinChi(fileDangKy.string(), duLieuDocLai->dsLopTinChi, duLieuDocLai->dsMonHoc.root, loi));
    nodeDangKy = BatDauDanhSachDangKy(duLieuDocLai->dsLopTinChi, 1, tuKhoaDangKy,
                                      tongSoDangKy, lopDaHuy, loi);
    assert(tongSoDangKy == 2 && loi.empty());
    assert(LayDongDangKyTiepTheo(duLieuDocLai->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, loi));
    assert(maSVDangKy == "N21DCCN002");
    assert(!LayDongDangKyTiepTheo(duLieuDocLai->dsLop, nodeDangKy, tuKhoaDangKy, lopDaHuy,
                                 maSVDangKy, hoTenDangKy, trangThaiDangKy, conHieuLuc, loi));
    assert(loi == "Không tìm thấy thông tin sinh viên N21DCCN999" && nodeDangKy == nullptr);

    {
        std::ofstream tep(fileDangKy, std::ios::trunc);
    }
    assert(DocDanhSachLopTinChi(fileDangKy.string(), duLieuDocLai->dsLopTinChi, duLieuDocLai->dsMonHoc.root, loi));
    assert(!SinhVienDaDangKy(duLieuDocLai->dsLopTinChi, "N21DCCN001"));

    // Chèn trước đăng ký có sẵn của cùng sinh viên và giữ đúng thứ tự tra cứu.
    auto duLieuChen = std::make_unique<DuLieuKiemThu>();
    TaoDuLieuCoBan(*duLieuChen, loi);
    assert(DangKyLopTinChi(duLieuChen->dsLopTinChi, duLieuChen->dsLop, 3, "N21DCCN001", loi));
    assert(DangKyLopTinChi(duLieuChen->dsLopTinChi, duLieuChen->dsLop, 1, "N21DCCN001", loi));
    assert(DangKyLopTinChi(duLieuChen->dsLopTinChi, duLieuChen->dsLop, 2, "N21DCCN002", loi));
    assert(duLieuChen->dsLopTinChi.soLuongTraCuu == 3);
    TraCuuDangKy* mangChen = duLieuChen->dsLopTinChi.dsTraCuu;
    assert(mangChen[0].lopTinChi->MALOPTC == 1 && mangChen[0].node->dk.MASV == "N21DCCN001");
    assert(mangChen[1].lopTinChi->MALOPTC == 3 && mangChen[1].node->dk.MASV == "N21DCCN001");
    assert(mangChen[2].lopTinChi->MALOPTC == 2 && mangChen[2].node->dk.MASV == "N21DCCN002");

    std::filesystem::remove(fileDangKy);
    std::filesystem::remove("registration_test_temp.txt");
    std::filesystem::remove("registration_test_backup.txt");
    return 0;
}
