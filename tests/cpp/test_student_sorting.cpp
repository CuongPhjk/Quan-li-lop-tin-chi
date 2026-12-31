#include "DuLieuKiemThu.h"
#include <cassert>
#include <filesystem>
#include <memory>

int main() {
    StackUndo undoStack;
    auto data = std::make_unique<DuLieuKiemThu>();
    const auto fileLopSinhVien = std::filesystem::current_path() / "test_student_sorting_students.txt";
    data->tenFileLopSinhVien = fileLopSinhVien.string();
    string error;
    bool daThayDoi;
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L1", "Lop mot"}, undoStack, error));
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L2", "Lop hai"}, undoStack, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV3", "Le", "An", "Nam", "0901234567"}, undoStack, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV1", "Le", "Cuong", "Nam", "0901234567"}, undoStack, error));
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"SV2", "Le", "Binh", "Nam", "0901234567"}, undoStack, error));
    int count;
    PTRSV originalHead = data->dsLop.nodes[0].dssv;
    PTRSV originalNext = originalHead->next;
    PTRSV* sorted = LaySinhVienTheoMa(data->dsLop, " l1 ", count);
    assert(count == 3);
    assert(sorted[0]->sv.MASV == "SV1" && sorted[1]->sv.MASV == "SV2" && sorted[2]->sv.MASV == "SV3");
    assert(data->dsLop.nodes[0].dssv == originalHead && originalHead->next == originalNext);
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted);
    // A name-order export must not discard this class's ID-order cache.
    PTRSV* byName = LayDanhSachSinhVien(data->dsLop, "L1", count);
    assert(byName[0]->sv.MASV == "SV3" && byName[1]->sv.MASV == "SV2");
    delete[] byName;
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted);
    int theoTenCount = 0;
    PTRSV* theoTen = LocSinhVien(data->dsLop, " l1 ", "", THU_TU_MAC_DINH, theoTenCount);
    assert(theoTenCount == 3 && theoTen[0] == originalHead && theoTen[0]->sv.MASV == "SV3"
        && theoTen[1]->sv.MASV == "SV2" && theoTen[2]->sv.MASV == "SV1");
    int locTheoTenCount = 0;
    PTRSV* locTheoTen = LocSinhVien(data->dsLop, "L1", " lE bInH ", THU_TU_MAC_DINH, locTheoTenCount);
    assert(locTheoTenCount == 1 && locTheoTen[0]->sv.MASV == "SV2");
    int locTheoMaCount = 0;
    PTRSV* locTheoMa = LocSinhVien(data->dsLop, "L1", "sv1", THU_TU_MAC_DINH, locTheoMaCount);
    assert(locTheoMaCount == 1 && locTheoMa[0] == sorted[0] && locTheoMa[0]->sv.MASV == "SV1");
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted);
    assert(data->dsLop.nodes[0].dssv == originalHead && originalHead->next == originalNext);
    int ketQuaSinhVienCount = 0;
    PTRSV* ketQuaSinhVien = LocSinhVien(data->dsLop, "L2", "", THU_TU_MAC_DINH, ketQuaSinhVienCount);
    assert(ketQuaSinhVienCount == 0);
    GiaiPhongMang(ketQuaSinhVien, ketQuaSinhVienCount);
    ketQuaSinhVien = LocSinhVien(data->dsLop, "missing", "", THU_TU_MAC_DINH, ketQuaSinhVienCount);
    assert(ketQuaSinhVienCount == 0);
    assert(data->dsLop.dsTheoMa == sorted && data->dsLop.maLopDangGiu == "L1");
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu,
                           "L2", Sinhvien{"OUTSIDE", "Le", "An", "Nam", "0901234567"}, undoStack, error));
    assert(data->dsLop.dsTheoMa == sorted && TimSinhVienTheoMa(data->dsLop, "OUTSIDE") != nullptr);
    assert(XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien,
                          data->phienBanDuLieu, "OUTSIDE", undoStack, error));
    assert(data->dsLop.dsTheoMa == sorted && TimSinhVienTheoMa(data->dsLop, "OUTSIDE") == nullptr);
    // Editing fields, even moving a node in the linked list, preserves node addresses.
    assert(CapNhatVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "SV3", Sinhvien{"SV3", "Le", "Zung", "Nam", "0912345678"}, daThayDoi, undoStack, error));
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted);
    assert(sorted[2] == originalHead && sorted[2]->sv.TEN == "Zung");
    assert(data->dsLop.nodes[0].dssv->sv.MASV == "SV2");
    // Changing the cached class through the core functions also invalidates its cache.
    assert(XoaSinhVien(data->dsLop, data->dsLopTinChi, "SV2", error));
    assert(data->dsLop.dsTheoMa == nullptr);
    LaySinhVienTheoMa(data->dsLop, "L1", count);
    assert(count == 2);
    assert(ThemSinhVien(data->dsLop, "L1", Sinhvien{"SV4", "Le", "Dung", "Nam", "0901234567"}, error));
    assert(data->dsLop.dsTheoMa == nullptr);
    sorted = LaySinhVienTheoMa(data->dsLop, "L1", count);
    assert(count == 3 && sorted[0]->sv.MASV == "SV1" && sorted[1]->sv.MASV == "SV3" && sorted[2]->sv.MASV == "SV4");
    assert(LaySinhVienTheoMa(data->dsLop, "L2", count) == nullptr && count == 0);
    assert(data->dsLop.dsTheoMa == sorted && data->dsLop.soLuongTheoMa == 3 && data->dsLop.maLopDangGiu == "L1");
    assert(LaySinhVienTheoMa(data->dsLop, "missing", count) == nullptr && count == 0);
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == sorted && count == 3);
    assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L2", Sinhvien{"ONLY", "Le", "An", "Nam", "0901234567"}, undoStack, error));
    sorted = LaySinhVienTheoMa(data->dsLop, "L2", count);
    assert(count == 1 && sorted[0]->sv.MASV == "ONLY");
    assert(LaySinhVienTheoMa(data->dsLop, "missing", count) == nullptr && count == 0);
    assert(LaySinhVienTheoMa(data->dsLop, "L2", count) == sorted && count == 1);
    assert(XoaSinhVien(data->dsLop, data->dsLopTinChi, "ONLY", error));
    bool lopTonTai = false;
    assert(LaySinhVienTheoMa(data->dsLop, "L2", count, &lopTonTai) == nullptr && count == 0 && lopTonTai);
    data->dsLop.maLopDangGiu = "L2";  // Giả lập mã lớp còn sót khi mảng đã rỗng.
    assert(XoaLop(data->dsLop, " l2 ", error));
    assert(data->dsLop.maLopDangGiu.empty() && data->dsLop.dsTheoMa == nullptr);
    assert(LaySinhVienTheoMa(data->dsLop, "L2", count, &lopTonTai) == nullptr && count == 0 && !lopTonTai);
    sorted = LaySinhVienTheoMa(data->dsLop, "L1", count);
    data->clear();
    data->tenFileLopSinhVien = fileLopSinhVien.string();
    assert(LaySinhVienTheoMa(data->dsLop, "L1", count) == nullptr && count == 0);
    assert(ThemVaLuuLop(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, Lop{"L1", "New class"}, undoStack, error));
    for (int i = 30; i >= 0; --i) {
        assert(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "L1", Sinhvien{"CODE" + to_string(i), "Le", "An", "Nam", "0901234567"}, undoStack, error));
    }
    sorted = LaySinhVienTheoMa(data->dsLop, "L1", count);
    assert(count == 31);
    for (int i = 1; i < count; ++i) assert(sorted[i-1]->sv.MASV < sorted[i]->sv.MASV);
    GiaiPhongThuTuSinhVien(data->dsLop);
    GiaiPhongThuTuSinhVien(data->dsLop);
    sorted = LaySinhVienTheoMa(data->dsLop, "L1", count);
    assert(count == 31);
    data->clear();  // Dọn lần nữa để kiểm tra giải phóng an toàn.
    GiaiPhongMang(theoTen, theoTenCount);
    GiaiPhongMang(locTheoTen, locTheoTenCount);
    GiaiPhongMang(locTheoMa, locTheoMaCount);
    GiaiPhongMang(ketQuaSinhVien, ketQuaSinhVienCount);
    assert(std::filesystem::remove(fileLopSinhVien));
    GiaiPhongStackUndo(undoStack);
    return 0;
}
