#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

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
    StackUndo undoStack;
    DuLieuKiemThu appData;
    const auto fileMonHocBanDau = std::filesystem::current_path() / "test_subject_initial.txt";
    appData.tenFileMonHoc = fileMonHocBanDau.string();
    std::string loi;
    bool daThayDoi;

    Monhoc lapTrinh{"  int101  ", "  Lap   trinh C++  ", 3, 1};
    assert(ThemVaLuuMonHoc(appData.dsMonHoc, appData.dsLopTinChi, appData.tenFileMonHoc, appData.phienBanDuLieu, lapTrinh, undoStack, loi));

    Monhoc coSoDuLieu{"DB101", "Co so du lieu", 3, 0};
    assert(ThemVaLuuMonHoc(appData.dsMonHoc, appData.dsLopTinChi, appData.tenFileMonHoc, appData.phienBanDuLieu, coSoDuLieu, undoStack, loi));

    Monhoc trungMa{"INT101", "Mon trung ma", 2, 0};
    assert(!ThemVaLuuMonHoc(appData.dsMonHoc, appData.dsLopTinChi, appData.tenFileMonHoc, appData.phienBanDuLieu, trungMa, undoStack, loi));

    treeMH timThay = TimMonHoc(appData.dsMonHoc.root, ChuanHoaMa(" int101 "));
    assert(timThay != nullptr);
    assert(timThay->mh.MAMH == "INT101");
    assert(timThay->mh.TENMH == "Lap Trinh C++");

    treeMH* danhSach = LayDanhSachMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc);
    assert(appData.dsMonHoc.soMonHoc == 2);
    assert(danhSach[0]->mh.TENMH == "Co So Du Lieu");
    assert(danhSach[1]->mh.TENMH == "Lap Trinh C++");
    delete[] danhSach;

    int theoTenCount = 0;
    treeMH* theoTen = LocMonHoc(appData.dsMonHoc, theoTenCount, "", -1, -1, THU_TU_TANG_DAN);
    treeMH* mangTheoTen = appData.dsMonHoc.theoTen;
    assert(mangTheoTen[0] == TimMonHoc(appData.dsMonHoc.root, "DB101"));
    assert(theoTenCount == appData.dsMonHoc.soMonHoc && theoTen[0] == mangTheoTen[0] && theoTen[0]->mh.MAMH == "DB101" && theoTen[1]->mh.MAMH == "INT101");
    GiaiPhongMang(theoTen, theoTenCount);
    theoTen = LocMonHoc(appData.dsMonHoc, theoTenCount, "", -1, -1, THU_TU_GIAM_DAN);
    assert(appData.dsMonHoc.theoTen == mangTheoTen && theoTen[0]->mh.MAMH == "INT101" && theoTen[1]->mh.MAMH == "DB101");
    GiaiPhongMang(theoTen, theoTenCount);
    theoTen = LocMonHoc(appData.dsMonHoc, theoTenCount);
    assert(theoTenCount == 2 && theoTen[0]->mh.MAMH == "DB101" && theoTen[1]->mh.MAMH == "INT101");
    assert(appData.dsMonHoc.theoTen == mangTheoTen);
    assert(CapNhatVaLuuMonHoc(appData.dsMonHoc, appData.tenFileMonHoc,
                             appData.phienBanDuLieu, "INT101", {"INT101", "Lap trinh C++", 4, 1},
                             daThayDoi, undoStack, loi));
    assert(daThayDoi && appData.dsMonHoc.theoTen == mangTheoTen && mangTheoTen[1]->mh.STCLT == 4);
    assert(theoTen[1] == timThay && theoTen[1]->mh.STCLT == 4);

    Monhoc duLieuMoi{"MA_KHONG_DUOC_DOI", "An toan lap trinh", 4, 0};
    assert(CapNhatVaLuuMonHoc(appData.dsMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, "int101", duLieuMoi, daThayDoi, undoStack, loi));
    timThay = TimMonHoc(appData.dsMonHoc.root, "INT101");
    assert(timThay != nullptr);
    assert(timThay->mh.MAMH == "INT101");
    assert(timThay->mh.TENMH == "An Toan Lap Trinh");
    assert(daThayDoi && appData.dsMonHoc.theoTen == nullptr);
    GiaiPhongMang(theoTen, theoTenCount);
    theoTen = LocMonHoc(appData.dsMonHoc, theoTenCount, "", -1, -1, THU_TU_TANG_DAN);
    assert(theoTenCount == appData.dsMonHoc.soMonHoc && theoTen[0]->mh.MAMH == "INT101" && theoTen[1]->mh.MAMH == "DB101");
    GiaiPhongMang(theoTen, theoTenCount);

    assert(ThemVaLuuMonHoc(appData.dsMonHoc, appData.dsLopTinChi,
                          appData.tenFileMonHoc, appData.phienBanDuLieu, {"MAT101", "Toan", 3, 0}, undoStack, loi));
    assert(appData.dsMonHoc.soMonHoc == 3 && appData.dsMonHoc.theoTen == nullptr);
    int theoMaCount = 0;
    treeMH* theoMa = LocMonHoc(appData.dsMonHoc, theoMaCount);
    assert(theoMaCount == 3 && theoMa[0]->mh.MAMH == "DB101"
        && theoMa[1]->mh.MAMH == "INT101" && theoMa[2]->mh.MAMH == "MAT101");
    GiaiPhongMang(theoMa, theoMaCount);
    theoMa = LocMonHoc(appData.dsMonHoc, theoMaCount, " 101 ", 3, 0);
    assert(theoMaCount == 2 && theoMa[0]->mh.MAMH == "DB101" && theoMa[1]->mh.MAMH == "MAT101");
    GiaiPhongMang(theoMa, theoMaCount);
    theoMa = LocMonHoc(appData.dsMonHoc, theoMaCount, "AN TOAN", 4, 0);
    assert(theoMaCount == 1 && theoMa[0]->mh.MAMH == "INT101");
    GiaiPhongMang(theoMa, theoMaCount);
    theoMa = LocMonHoc(appData.dsMonHoc, theoMaCount, "", -1, 2);
    assert(theoMaCount == 0 && appData.dsMonHoc.theoTen == nullptr);
    GiaiPhongMang(theoMa, theoMaCount);
    assert(ThemLopTinChi(appData.dsLopTinChi, appData.dsMonHoc.root,
                         {0, "INT101", "2026-2027", 1, 1, 1, 40}, loi));
    assert(ThemLopTinChi(appData.dsLopTinChi, appData.dsMonHoc.root,
                         {0, "MAT101", "2026-2027", 1, 1, 1, 40}, loi));
    assert(TimMonHoc(appData.dsMonHoc.root, "INT101")->mh.soLopTinChi == 1);
    assert(CapNhatVaLuuMonHoc(appData.dsMonHoc, appData.tenFileMonHoc,
                              appData.phienBanDuLieu, "INT101", {"INT101", "Lap trinh nang cao", 3, 2},
                              daThayDoi, undoStack, loi));
    assert(daThayDoi && TimMonHoc(appData.dsMonHoc.root, "INT101")->mh.soLopTinChi == 1);
    appData.dsLopTinChi.nodes[0]->HUYLOP = true;
    assert(TimMonHoc(appData.dsMonHoc.root, "INT101")->mh.soLopTinChi == 1);
    assert(!XoaVaLuuMonHoc(appData.dsMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, "INT101", undoStack, loi));

    assert(XoaLopTinChi(appData.dsLopTinChi, appData.dsMonHoc.root, 1, loi));
    assert(XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, "INT101", loi));
    // Xóa gốc có hai con phải giữ số lớp của môn thế mạng.
    assert(appData.dsMonHoc.root->mh.MAMH == "MAT101" && appData.dsMonHoc.root->mh.soLopTinChi == 1);
    assert(!XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, "MAT101", loi));
    theoTen = LocMonHoc(appData.dsMonHoc, theoTenCount, "", -1, -1, THU_TU_TANG_DAN);
    GiaiPhongMang(theoTen, theoTenCount);
    assert(appData.dsMonHoc.theoTen != nullptr);
    assert(XoaVaLuuMonHoc(appData.dsMonHoc, appData.tenFileMonHoc, appData.phienBanDuLieu, "DB101", undoStack, loi));
    assert(appData.dsMonHoc.soMonHoc == 1 && appData.dsMonHoc.theoTen == nullptr);

    appData.clear();
    assert(appData.dsMonHoc.soMonHoc == 0);
    assert(std::filesystem::remove(fileMonHocBanDau));

    // Xóa node có hai con với node thế mạng nằm sâu và có con phải.
    for (const char* ma : {"MH20", "MH10", "MH40", "MH30", "MH35"}) {
        assert(ThemMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, appData.dsLopTinChi,
                          {ma, "Mon hoc", 3, 0}, loi));
    }
    assert(!XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, "MH99", loi));
    assert(loi == u8"Không tìm thấy môn học." && appData.dsMonHoc.soMonHoc == 5);
    assert(XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, " mh20 ", loi));
    assert(appData.dsMonHoc.root->mh.MAMH == "MH30" && appData.dsMonHoc.soMonHoc == 4);
    assert(appData.dsMonHoc.root->right->left->mh.MAMH == "MH35");
    assert(XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, "MH40", loi));
    assert(appData.dsMonHoc.root->right->mh.MAMH == "MH35");
    assert(XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, "MH10", loi));
    assert(XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, "MH30", loi));
    assert(appData.dsMonHoc.root->mh.MAMH == "MH35" && appData.dsMonHoc.soMonHoc == 1);
    assert(XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, "MH35", loi));
    assert(appData.dsMonHoc.root == nullptr && appData.dsMonHoc.soMonHoc == 0);
    assert(!XoaMonHoc(appData.dsMonHoc.root, appData.dsMonHoc.soMonHoc, "MH35", loi));
    assert(loi == u8"Danh sách môn học đang rỗng.");

    std::filesystem::path fileMonHoc =
        std::filesystem::current_path() / "monhoc_test.txt";
    {
        std::ofstream tep(fileMonHoc);
        tep << u8"CS102|  hỆ   điều HÀNH  |3|1\n";
    }

    DuLieuKiemThu duLieuTuFile;
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.dsMonHoc.soMonHoc == 1);
    treeMH monHocUnicode = TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS102");
    assert(monHocUnicode != nullptr && monHocUnicode->mh.TENMH == u8"Hệ Điều Hành");
    treeMH* danhSachUnicode = LayDanhSachMonHoc(duLieuTuFile.dsMonHoc.root, duLieuTuFile.dsMonHoc.soMonHoc);
    assert(duLieuTuFile.dsMonHoc.soMonHoc == 1);
    assert(danhSachUnicode[0]->mh.TENMH == u8"Hệ Điều Hành");
    delete[] danhSachUnicode;

    Monhoc monThem{"INT101", "Lap trinh Python", 3, 1};
    assert(ThemVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, monThem, undoStack, loi));
    assert(docNoiDungFile(fileMonHoc)
           == u8"CS102|Hệ Điều Hành|3|1\n"
              "INT101|Lap Trinh Python|3|1\n");

    Monhoc monSua{"CS102", "Cau truc du lieu va giai thuat", 4, 0};
    assert(CapNhatVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS102", monSua, daThayDoi, undoStack, loi));
    assert(docNoiDungFile(fileMonHoc)
           == "CS102|Cau Truc Du Lieu Va Giai Thuat|4|0\n"
              "INT101|Lap Trinh Python|3|1\n");

    duLieuTuFile.tenFileMonHoc = (fileMonHoc / "khongtheghi.txt").string();
    theoTen = LocMonHoc(duLieuTuFile.dsMonHoc, theoTenCount, "", -1, -1, THU_TU_TANG_DAN);
    GiaiPhongMang(theoTen, theoTenCount);
    assert(duLieuTuFile.dsMonHoc.theoTen != nullptr);
    const auto phienBanCu = duLieuTuFile.phienBanDuLieu.monHoc;
    assert(CapNhatVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, " cs102 ", {"CS102", " CAU  truc DU LIEU va GIAI THUAT ", 4, 0}, daThayDoi, undoStack, loi));
    assert(!daThayDoi && duLieuTuFile.phienBanDuLieu.monHoc == phienBanCu);
    assert(!CapNhatVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS102", {"CS102", "Mon tren RAM", 4, 0}, daThayDoi, undoStack, loi));
    timThay = TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS102");
    assert(!daThayDoi && duLieuTuFile.dsMonHoc.theoTen != nullptr && timThay != nullptr && timThay->mh.TENMH == "Cau Truc Du Lieu Va Giai Thuat");
    duLieuTuFile.tenFileMonHoc = fileMonHoc.string();
    assert(XoaVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS102", undoStack, loi));
    assert(docNoiDungFile(fileMonHoc)
           == "INT101|Lap Trinh Python|3|1\n");
    assert(!std::filesystem::exists("monhoc_test_temp.txt"));
    assert(!std::filesystem::exists("monhoc_test_backup.txt"));
    theoTen = LocMonHoc(duLieuTuFile.dsMonHoc, theoTenCount, "", -1, -1, THU_TU_TANG_DAN);
    GiaiPhongMang(theoTen, theoTenCount);
    assert(duLieuTuFile.dsMonHoc.theoTen != nullptr);
    // File LNR có mã tăng dần phải tạo cây 5 tầng cho 20 môn.
    {
        std::ofstream tep(fileMonHoc);
        for (int i = 101; i <= 120; ++i) {
            tep << "CS" << i << "|Mon " << i << "|3|1\n";
        }
    }
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.dsMonHoc.soMonHoc == 20 && duLieuTuFile.dsMonHoc.theoTen == nullptr);
    assert(duLieuTuFile.dsMonHoc.root->mh.MAMH == "CS110");
    assert(chieuCaoCay(duLieuTuFile.dsMonHoc.root) == 5);
    for (int i = 101; i <= 120; ++i) {
        assert(TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS" + std::to_string(i)) != nullptr);
    }

    assert(ThemVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, Monhoc{"CS121", "Mon moi", 3, 0}, undoStack, loi));
    assert(CapNhatVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS110", Monhoc{"CS110", "Mon da sua", 4, 0}, daThayDoi, undoStack, loi));
    assert(XoaVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, "CS105", undoStack, loi));
    assert(ThemLopTinChi(duLieuTuFile.dsLopTinChi, duLieuTuFile.dsMonHoc.root,
                         {0, "CS110", "2026-2027", 1, 1, 1, 40}, loi));
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.dsMonHoc.soMonHoc == 20);
    assert(chieuCaoCay(duLieuTuFile.dsMonHoc.root) == 5);
    assert(TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS121") != nullptr);
    timThay = TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS110");
    assert(timThay != nullptr && timThay->mh.TENMH == "Mon Da Sua" && timThay->mh.STCLT == 4);
    assert(TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS110")->mh.soLopTinChi == 1);
    assert(!XoaMonHoc(duLieuTuFile.dsMonHoc.root, duLieuTuFile.dsMonHoc.soMonHoc, "CS110", loi));
    assert(TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS105") == nullptr);

    // Vẫn hỗ trợ tệp không tăng dần, các mã cần chuẩn hóa và dòng trống.
    {
        std::ofstream tep(fileMonHoc);
        tep << "CS103|Mon ba|3|1\n\n cs101 |Mon mot|3|1\nCS102|Mon hai|3|1\n";
    }
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.dsMonHoc.soMonHoc == 3);
    assert(duLieuTuFile.dsMonHoc.root->mh.MAMH == "CS102");
    assert(chieuCaoCay(duLieuTuFile.dsMonHoc.root) == 2);
    assert(TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS101") != nullptr);

    // Báo đúng dòng trùng đầu tiên theo thứ tự file, kể cả khi file chưa sắp xếp.
    {
        std::ofstream tep(fileMonHoc);
        tep << "CS103|Mon ba|3|1\nCS101|Mon mot|3|1\n\n cs103 |Trung|3|1\nSai dinh dang\n";
    }
    assert(!NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(loi == u8"Lỗi tại dòng 4: Mã môn học đã tồn tại.");
    assert(duLieuTuFile.dsMonHoc.root == nullptr && duLieuTuFile.dsMonHoc.soMonHoc == 0);

    {
        std::ofstream tep(fileMonHoc);
        tep << "CS101|Mon mot|3|1\nSai dinh dang\n";
    }
    assert(!NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(loi.find(u8"Lỗi tại dòng 2:") == 0);
    assert(duLieuTuFile.dsMonHoc.root == nullptr && duLieuTuFile.dsMonHoc.soMonHoc == 0);

    {
        std::ofstream tep(fileMonHoc);
        tep << "\n";
    }
    assert(NapDanhSachMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, duLieuTuFile.tenFileMonHoc, duLieuTuFile.phienBanDuLieu, fileMonHoc.string(), loi));
    assert(duLieuTuFile.dsMonHoc.root == nullptr && duLieuTuFile.dsMonHoc.soMonHoc == 0);

    // Ghi thất bại phải gỡ môn vừa thêm khỏi RAM.
    assert(!ThemVaLuuMonHoc(duLieuTuFile.dsMonHoc, duLieuTuFile.dsLopTinChi, "",
                           duLieuTuFile.phienBanDuLieu, {"CS101", "Mon mot", 3, 0}, undoStack, loi));
    assert(loi == u8"Không thể mở tệp dữ liệu để ghi: ");
    assert(TimMonHoc(duLieuTuFile.dsMonHoc.root, "CS101") == nullptr);

    std::filesystem::remove(fileMonHoc);
    GiaiPhongStackUndo(undoStack);
    return 0;
}
