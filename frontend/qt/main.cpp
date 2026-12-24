#include "MainWindow.h"

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    QCommandLineParser parser;
    parser.setApplicationDescription("Hệ thống quản lý tín chỉ sinh viên");
    parser.addHelpOption();
    const QCommandLineOption dataOption("data-dir", "Thư mục chứa các tệp dữ liệu.", "directory");
    parser.addOption(dataOption);
    parser.process(app);

    QFile resource(":/ptit/styles/ptit.qss");
    if (resource.open(QIODevice::ReadOnly)) {
        QString stylesheet = QString::fromUtf8(resource.readAll());
        stylesheet.replace("__CHEVRON_DOWN_ICON__", ":/ptit/icons/chevron_down.svg");
        stylesheet.replace("__CHEVRON_UP_ICON__", ":/ptit/icons/chevron_up.svg");
        app.setStyleSheet(stylesheet);
    }
    QString dataDirectory = parser.value(dataOption);
    if (dataDirectory.isEmpty()) {
        const QString localData = QDir(QCoreApplication::applicationDirPath()).filePath("backend/data");
        dataDirectory = QFileInfo::exists(QDir(localData).filePath("monhoc.txt"))
            ? localData : QString::fromUtf8(QLTC_SOURCE_DATA_DIR);
    }
    DS_LOP* dsLop = new DS_LOP{};
    DS_LTC* dsLTC = new DS_LTC{};
    treeMH dsMonHoc = nullptr;
    int soMonHoc = 0;
    ThuTuMonHoc thuTuMonHoc;
    PhienBanDuLieu phienBan;
    BanNhapDiem banNhap;
    string tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi;
    string loi;

    const QDir folder(dataDirectory);
    if (NapDanhSachMonHoc(dsMonHoc, soMonHoc, *dsLTC, thuTuMonHoc, tenFileMonHoc, phienBan,
                         folder.filePath("monhoc.txt").toStdString(), loi)
        && NapDanhSachLopSinhVien(*dsLop, tenFileLopSinhVien, phienBan,
                                 folder.filePath("lopsinhvien.txt").toStdString(), loi)) {
        NapDanhSachLopTinChi(*dsLTC, dsMonHoc, tenFileLopTinChi, phienBan,
                            folder.filePath("loptinchi.txt").toStdString(), loi);
    }

    int exitCode;
    {
        MainWindow window(*dsLop, *dsLTC, dsMonHoc, soMonHoc, thuTuMonHoc, phienBan, banNhap,
                          tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi, loi);
        window.show();
        exitCode = app.exec();
    }

    BoBanNhapDiem(banNhap);
    GiaiPhongThuTuMonHoc(thuTuMonHoc);
    GiaiPhongDanhSachLopTinChi(*dsLTC, dsMonHoc);
    GiaiPhongDanhSachLop(*dsLop);
    GiaiPhongCayMonHoc(dsMonHoc);
    delete dsLTC;
    delete dsLop;
    return exitCode;
}

