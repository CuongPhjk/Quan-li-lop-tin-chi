#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <fstream>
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
    assert(HuyLopTinChi(*TimLopTinChiTheoMa(duLieu.dsLopTinChi, 4), loi));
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
    assert(!DangKyLopTinChi(
        duLieu.dsLopTinChi, duLieu.dsLop, 2, "N21DCCN001", loi
    ));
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
    assert(HuyDangKy(duLieu.dsLopTinChi, 1, "N21DCCN001", loi));
    assert(lopMot->soDangKyHieuLuc == 1);
    assert(!HuyDangKy(duLieu.dsLopTinChi, 1, "N21DCCN001", loi));
    assert(lopMot->soDangKyHieuLuc == 1);
    int viTriDangKy;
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

    MangKetQua<Loptinchi*> lopDangMo, lopDaDangKy;
    LayLopDangKy(duLieu.dsLopTinChi, "n21dccn001", NienKhoaHienTai(), 1, lopDangMo, lopDaDangKy);
    assert(lopDangMo.size() == 3 && lopDaDangKy.size() == 2);
    assert(lopDaDangKy[0] == lopDangMo[1] && lopDaDangKy[1] == lopDangMo[2]);
    LayLopDangKy(duLieu.dsLopTinChi, "N21DCCN002", NienKhoaHienTai(), 1, lopDangMo, lopDaDangKy);
    assert(lopDangMo.size() == 3 && lopDaDangKy.size() == 1 && lopDaDangKy[0] == lopDangMo[0]);
    LayLopDangKy(duLieu.dsLopTinChi, "KHONGTONTAI", NienKhoaHienTai(), 1, lopDangMo, lopDaDangKy);
    assert(lopDangMo.size() == 3 && lopDaDangKy.empty());

    int soDongDangKy, tongSoDangKy;
    bool lopDaHuy;
    const PTRDK* danhSach = LaySinhVienDangKy(duLieu.dsLopTinChi, duLieu.dsLop, 1, "",
                                            soDongDangKy, tongSoDangKy, lopDaHuy, loi);
    assert(loi.empty() && soDongDangKy == 2 && tongSoDangKy == 2 && !lopDaHuy);
    assert(danhSach[0]->dk.MASV == "N21DCCN002");
    bool conHieuLuc;
    assert(TrangThaiSinhVienDangKy(danhSach[0]->dk, lopDaHuy, conHieuLuc) == "Đang đăng ký" && conHieuLuc);
    assert(danhSach[1]->dk.MASV == "N21DCCN001");
    assert(TrangThaiSinhVienDangKy(danhSach[1]->dk, lopDaHuy, conHieuLuc) == "Đã hủy" && !conHieuLuc);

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
    LayLopDangKy(duLieu.dsLopTinChi, "N21DCCN001", NienKhoaHienTai(), 2, lopDangMo, lopDaDangKy);
    assert(lopDangMo.size() == 1 && lopDaDangKy.size() == 1 && lopDaDangKy[0]->MALOPTC == 5);
    assert(HuyDangKy(dsLTC, 5, " n21dccn001 ", loi));
    assert(dsLTC.nodes[3]->soDangKy == 1 && dsLTC.nodes[3]->soDangKyHieuLuc == 0);
    assert(DangKyLopTinChi(dsLTC, duLieu.dsLop, 5, "N21DCCN001", loi));
    assert(dsLTC.nodes[3]->soDangKy == 1 && dsLTC.nodes[3]->soDangKyHieuLuc == 1);
    assert(dsLTC.daTaoTraCuu && dsLTC.dsTraCuu == mangCu && dsLTC.soLuongTraCuu == 5);
    LayLopDangKy(duLieu.dsLopTinChi, "N21DCCN001", NienKhoaHienTai(), 2, lopDangMo, lopDaDangKy);
    assert(lopDaDangKy.size() == 1 && lopDaDangKy[0] == lopDangMo[0]);

    std::filesystem::path fileDangKy =
        std::filesystem::current_path() / "registration_test.txt";
    {
        std::ofstream tep(fileDangKy);
    }
    std::unique_ptr<DuLieuKiemThu> duLieuGhiFile(new DuLieuKiemThu());
    TaoDuLieuCoBan(*duLieuGhiFile, loi);
    duLieuGhiFile->tenFileLopTinChi = fileDangKy.string();
    assert(DangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->dsLop, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN001", loi));
    LayLopDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001", NienKhoaHienTai(), 1, lopDangMo, lopDaDangKy);
    assert(lopDaDangKy.size() == 1 && lopDaDangKy[0] == lopDangMo[0]);
    Loptinchi* lopCanKiemTra = TimLopTinChiTheoMa(duLieuGhiFile->dsLopTinChi, 1);
    assert(lopCanKiemTra->soDangKyHieuLuc == 1);
    assert(SinhVienDaDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001"));
    assert(!SinhVienDaDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN002"));
    assert(duLieuGhiFile->dsLopTinChi.soLuongTraCuu == 1);

    // Lỗi ghi file vẫn được báo, các node và sĩ số trên RAM giữ dữ liệu vừa sửa.
    duLieuGhiFile->tenFileLopTinChi = (fileDangKy / "khongtheghi.txt").string();
    assert(!DangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->dsLop, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN002", loi));
    assert(lopCanKiemTra->soDangKyHieuLuc == 2);
    assert(!HuyDangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN001", loi));
    assert(lopCanKiemTra->soDangKyHieuLuc == 1);
    LayLopDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001", NienKhoaHienTai(), 1, lopDangMo, lopDaDangKy);
    assert(!lopDangMo.empty() && lopDaDangKy.empty());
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
    const PTRDK* dongTruocKhiNap = LaySinhVienDangKy(duLieuDocLai->dsLopTinChi, duLieuDocLai->dsLop, 1, "",
                                            soDongDangKy, tongSoDangKy, lopDaHuy, loi);
    assert(loi.empty() && soDongDangKy == 1 && dongTruocKhiNap[0] == dangKyDocLai);
    assert(TimLopTinChiTheoMa(duLieuDocLai->dsLopTinChi, 1)->soDangKy == 1);
    assert(!SinhVienDaDangKy(duLieuDocLai->dsLopTinChi, "N21DCCN002"));
    duLieuGhiFile->tenFileLopTinChi = (fileDangKy / "khongtheghi.txt").string();
    assert(!DangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->dsLop, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN001", loi));
    assert(lopCanKiemTra->soDangKyHieuLuc == 2);
    LayLopDangKy(duLieuGhiFile->dsLopTinChi, "N21DCCN001", NienKhoaHienTai(), 1, lopDangMo, lopDaDangKy);
    assert(lopDaDangKy.size() == 1 && lopDaDangKy[0] == lopDangMo[0]);
    duLieuGhiFile->tenFileLopTinChi = fileDangKy.string();
    assert(HuyDangKyVaLuu(duLieuGhiFile->dsLopTinChi, duLieuGhiFile->tenFileLopTinChi, duLieuGhiFile->phienBanDuLieu, 1, "N21DCCN001", loi));
    assert(lopCanKiemTra->soDangKyHieuLuc == 1);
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
    assert(duLieuDocLai->dsLopTinChi.mangSinhVienDangKy == nullptr);
    assert(duLieuDocLai->dsLopTinChi.sucChuaSinhVienDangKy == 0);
    const PTRDK* dongSauKhiNap = LaySinhVienDangKy(duLieuDocLai->dsLopTinChi, duLieuDocLai->dsLop, 1, "",
                                           soDongDangKy, tongSoDangKy, lopDaHuy, loi);
    assert(loi.empty() && soDongDangKy == 1 && tongSoDangKy == 1);
    assert(dongSauKhiNap[0] == duLieuDocLai->dsLopTinChi.nodes[0]->dssvdk);
    assert(dongSauKhiNap[0]->dk.MASV == "N21DCCN002" && dongSauKhiNap[0]->dk.DIEM == 8.5F);
    {
        std::ofstream tep(fileDangKy, std::ios::trunc);
    }
    assert(DocDanhSachLopTinChi(fileDangKy.string(), duLieuDocLai->dsLopTinChi, duLieuDocLai->dsMonHoc.root, loi));
    assert(!SinhVienDaDangKy(duLieuDocLai->dsLopTinChi, "N21DCCN001"));

    std::filesystem::remove(fileDangKy);
    std::filesystem::remove("registration_test_temp.txt");
    std::filesystem::remove("registration_test_backup.txt");
    GiaiPhongMangKetQua(lopDangMo);
    GiaiPhongMangKetQua(lopDaDangKy);
    return 0;
}
