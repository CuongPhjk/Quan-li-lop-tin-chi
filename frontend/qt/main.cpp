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
        app.setStyleSheet(QString::fromUtf8(resource.readAll()));
    }
    QString dataDirectory = parser.value(dataOption);
    if (dataDirectory.isEmpty()) {
        const QString localData = QDir(QCoreApplication::applicationDirPath()).filePath("backend/data");
        dataDirectory = QFileInfo::exists(QDir(localData).filePath("monhoc.txt"))
            ? localData : QString::fromUtf8(QLTC_SOURCE_DATA_DIR);
    }
    DS_LOP dslop;
    DS_LTC dsltc;
    DS_MON_HOC dsMonHoc;
    PhienBanDuLieu phienBan;
    StackUndo undoStack;
    string tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi;
    string loi;

    const QDir folder(dataDirectory);
    if (NapDanhSachMonHoc(dsMonHoc, dsltc, tenFileMonHoc, phienBan,
                         folder.filePath("monhoc.txt").toStdString(), loi)
        && NapDanhSachLopSinhVien(dslop, tenFileLopSinhVien, phienBan,
                                 folder.filePath("lopsinhvien.txt").toStdString(), loi)) {
        NapDanhSachLopTinChi(dsltc, dsMonHoc.root, tenFileLopTinChi, phienBan,
                            folder.filePath("loptinchi.txt").toStdString(), loi);
    }

    int exitCode;
    {
        MainWindow window(dslop, dsltc, dsMonHoc, phienBan,
                          tenFileLopSinhVien, tenFileMonHoc, tenFileLopTinChi, undoStack, loi);
        window.show();
        exitCode = app.exec();
    }

    GiaiPhongStackUndo(undoStack);
    GiaiPhongDanhSachLopTinChi(dsltc, dsMonHoc.root);
    GiaiPhongDanhSachLop(dslop);
    GiaiPhongDanhSachMonHoc(dsMonHoc);
    return exitCode;
}

