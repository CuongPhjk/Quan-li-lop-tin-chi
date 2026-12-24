#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#include "../../backend/src/KhaiBao.h"

namespace {

std::string docNoiDungFile(std::filesystem::path& duongDan) {
    std::ifstream tep(duongDan);
    std::ostringstream noiDung;
    noiDung << tep.rdbuf();
    return noiDung.str();
}

int chieuCaoCay(treeMH root) {
    if (root == nullptr) return 0;
    int trai = chieuCaoCay(root->left);
    int phai = chieuCaoCay(root->right);
    return 1 + (trai > phai ? trai : phai);
}

}  // namespace

int main() {
    DuLieuKiemThu appData;
    std::string loi;
    bool daThayDoi;

    Monhoc lapTrinh{"  int101  ", "  Lap   trinh C++  ", 3, 1};
    assert(ThemVaLuuMonHoc(appData.dsMonHoc, appData.n, appData.dsLopTinChi, appData.thuTuMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, lapTrinh, loi));

    Monhoc coSoDuLieu{"DB101", "Co so du lieu", 3, 0};
    assert(ThemVaLuuMonHoc(appData.dsMonHoc, appData.n, appData.dsLopTinChi, appData.thuTuMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, coSoDuLieu, loi));

    Monhoc trungMa{"INT101", "Mon trung ma", 2, 0};
    assert(!ThemVaLuuMonHoc(appData.dsMonHoc, appData.n, appData.dsLopTinChi, appData.thuTuMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, trungMa, loi));

    Monhoc timThay{"", "", 0, 0};
    assert(TimThongTinMonHoc(appData.dsMonHoc, " int101 ", timThay));
    assert(timThay.MAMH == "INT101");
    assert(timThay.TENMH == "Lap trinh C++");

    int soLuong;
    treeMH* danhSach = LayDanhSachMonHoc(appData.dsMonHoc, appData.n, soLuong);
    assert(soLuong == 2);
    assert(danhSach[0]->mh.TENMH == "Co so du lieu");
    assert(danhSach[1]->mh.TENMH == "Lap trinh C++");
    delete[] danhSach;

    Monhoc duLieuMoi{"MA_KHONG_DUOC_DOI", "Lap trinh hien dai", 4, 0};
    assert(CapNhatVaLuuMonHoc(appData.dsMonHoc, appData.thuTuMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, "int101", duLieuMoi, daThayDoi, loi));
    assert(TimThongTinMonHoc(appData.dsMonHoc, "INT101", timThay));
    assert(timThay.MAMH == "INT101");
    assert(timThay.TENMH == "Lap trinh hien dai");

    assert(ThemMonHoc(appData.dsMonHoc, appData.n, appData.dsLopTinChi,
                      {"MAT101", "Toan", 3, 0}, loi));
    assert(ThemLopTinChi(appData.dsLopTinChi, appData.dsMonHoc,
                         {0, "INT101", "2026-2027", 1, 1, 1, 40}, loi));
    assert(ThemLopTinChi(appData.dsLopTinChi, appData.dsMonHoc,
                         {0, "MAT101", "2026-2027", 1, 1, 1, 40}, loi));
    assert(TimMonHoc(appData.dsMonHoc, "INT101")->mh.soLopTinChi == 1);
    assert(CapNhatVaLuuMonHoc(appData.dsMonHoc, appData.thuTuMonHoc, appData.tenFileMonHoc,
                              appData.phienBanDuLieu, "INT101", {"INT101", "Lap trinh nang cao", 3, 2},
                              daThayDoi, loi));
    assert(daThayDoi && TimMonHoc(appData.dsMonHoc, "INT101")->mh.soLopTinChi == 1);
    assert(HuyLopTinChi(*appData.dsLopTinChi.nodes[0], loi));
    assert(TimMonHoc(appData.dsMonHoc, "INT101")->mh.soLopTinChi == 1);
    assert(!XoaVaLuuMonHoc(appData.dsMonHoc, appData.n, appData.thuTuMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, "INT101", loi));

    assert(XoaLopTinChi(appData.dsLopTinChi, appData.dsMonHoc, 1, loi));
    assert(XoaMonHoc(appData.dsMonHoc, appData.n, "INT101", loi));
    // Xóa gốc có hai con phải giữ số lớp của môn thế mạng.
    assert(appData.dsMonHoc->mh.MAMH == "MAT101" && appData.dsMonHoc->mh.soLopTinChi == 1);
    assert(!XoaMonHoc(appData.dsMonHoc, appData.n, "MAT101", loi));
    assert(XoaVaLuuMonHoc(appData.dsMonHoc, appData.n, appData.thuTuMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, "DB101", loi));
    assert(appData.n == 1);

    appData.clear();
    assert(appData.n == 0);

    std::filesystem::path fileMonHoc =
        std::filesystem::current_path() / "monhoc_test.txt";
    {
        std::ofstream tep(fileMonHoc);
        tep << u8"CS102|Hệ điều hành|3|1\n";
    }

    DuLieuKiemThu duLieuTuFile;
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.n == 1);
    Monhoc monHocUnicode{"", "", 0, 0};
    assert(TimThongTinMonHoc(duLieuTuFile.dsMonHoc, "CS102", monHocUnicode));
    assert(monHocUnicode.TENMH == u8"Hệ điều hành");
    int soLuongUnicode;
    treeMH* danhSachUnicode = LayDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, soLuongUnicode);
    assert(soLuongUnicode == 1);
    assert(danhSachUnicode[0]->mh.TENMH == u8"Hệ điều hành");
    delete[] danhSachUnicode;

    Monhoc monThem{"INT101", "Lap trinh Python", 3, 1};
    assert(ThemVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, monThem, loi));
    assert(docNoiDungFile(fileMonHoc)
           == u8"CS102|Hệ điều hành|3|1\n"
              "INT101|Lap trinh Python|3|1\n");

    Monhoc monSua{"CS102", "Cau truc du lieu va giai thuat", 4, 0};
    assert(CapNhatVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS102", monSua, daThayDoi, loi));
    assert(docNoiDungFile(fileMonHoc)
           == "CS102|Cau truc du lieu va giai thuat|4|0\n"
              "INT101|Lap trinh Python|3|1\n");

    duLieuTuFile.tenFileMonHoc = (fileMonHoc / "khongtheghi.txt").string();
    const auto phienBanCu = duLieuTuFile.phienBanDuLieu.monHoc;
    assert(CapNhatVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, " cs102 ", {"CS102", " Cau  truc du lieu va giai thuat ", 4, 0}, daThayDoi, loi));
    assert(!daThayDoi && duLieuTuFile.phienBanDuLieu.monHoc == phienBanCu);
    assert(!CapNhatVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS102", {"CS102", "Mon tren RAM", 4, 0}, daThayDoi, loi));
    assert(daThayDoi && TimThongTinMonHoc(duLieuTuFile.dsMonHoc, "CS102", timThay) && timThay.TENMH == "Mon tren RAM");
    duLieuTuFile.tenFileMonHoc = fileMonHoc.string();
    assert(XoaVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS102", loi));
    assert(docNoiDungFile(fileMonHoc)
           == "INT101|Lap trinh Python|3|1\n");
    assert(!std::filesystem::exists("monhoc_test_temp.txt"));
    assert(!std::filesystem::exists("monhoc_test_backup.txt"));
    // File LNR có mã tăng dần phải tạo cây 5 tầng cho 20 môn.
    {
        std::ofstream tep(fileMonHoc);
        for (int i = 101; i <= 120; ++i) {
            tep << "CS" << i << "|Mon " << i << "|3|1\n";
        }
    }
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.n == 20);
    assert(duLieuTuFile.dsMonHoc->mh.MAMH == "CS110");
    assert(chieuCaoCay(duLieuTuFile.dsMonHoc) == 5);
    for (int i = 101; i <= 120; ++i) {
        assert(TimThongTinMonHoc(duLieuTuFile.dsMonHoc, "CS" + std::to_string(i), timThay));
    }

    assert(ThemVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, Monhoc{"CS121", "Mon moi", 3, 0}, loi));
    assert(CapNhatVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS110", Monhoc{"CS110", "Mon da sua", 4, 0}, daThayDoi, loi));
    assert(XoaVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS105", loi));
    assert(ThemLopTinChi(duLieuTuFile.dsLopTinChi, duLieuTuFile.dsMonHoc,
                         {0, "CS110", "2026-2027", 1, 1, 1, 40}, loi));
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.n == 20);
    assert(chieuCaoCay(duLieuTuFile.dsMonHoc) == 5);
    assert(TimThongTinMonHoc(duLieuTuFile.dsMonHoc, "CS121", timThay));
    assert(TimThongTinMonHoc(duLieuTuFile.dsMonHoc, "CS110", timThay));
    assert(timThay.TENMH == "Mon da sua" && timThay.STCLT == 4);
    assert(TimMonHoc(duLieuTuFile.dsMonHoc, "CS110")->mh.soLopTinChi == 1);
    assert(!XoaMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, "CS110", loi));
    assert(!TimThongTinMonHoc(duLieuTuFile.dsMonHoc, "CS105", timThay));

    // Vẫn hỗ trợ tệp không tăng dần, các mã cần chuẩn hóa và dòng trống.
    {
        std::ofstream tep(fileMonHoc);
        tep << "CS103|Mon ba|3|1\n\n cs101 |Mon mot|3|1\nCS102|Mon hai|3|1\n";
    }
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.n == 3);
    assert(duLieuTuFile.dsMonHoc->mh.MAMH == "CS102");
    assert(chieuCaoCay(duLieuTuFile.dsMonHoc) == 2);
    assert(TimThongTinMonHoc(duLieuTuFile.dsMonHoc, "CS101", timThay));

    // Báo đúng dòng trùng đầu tiên theo thứ tự file, kể cả khi file chưa sắp xếp.
    {
        std::ofstream tep(fileMonHoc);
        tep << "CS103|Mon ba|3|1\nCS101|Mon mot|3|1\n\n cs103 |Trung|3|1\nSai dinh dang\n";
    }
    assert(!NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(loi == u8"Lỗi tại dòng 4: Mã môn học đã tồn tại.");
    assert(duLieuTuFile.dsMonHoc == nullptr && duLieuTuFile.n == 0);

    {
        std::ofstream tep(fileMonHoc);
        tep << "CS101|Mon mot|3|1\nSai dinh dang\n";
    }
    assert(!NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(loi.find(u8"Lỗi tại dòng 2:") == 0);
    assert(duLieuTuFile.dsMonHoc == nullptr && duLieuTuFile.n == 0);

    {
        std::ofstream tep(fileMonHoc);
        tep << "\n";
    }
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.n, duLieuTuFile.dsLopTinChi, duLieuTuFile.thuTuMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.dsMonHoc == nullptr && duLieuTuFile.n == 0);

    std::filesystem::remove(fileMonHoc);
    return 0;
}
