#include "MainWindow.h"
#include "../../tests/cpp/DuLieuKiemThu.h"

#include <QClipboard>
#include <QKeyEvent>

#include <memory>

#include <stdexcept>

namespace {
void check(bool ok, const char* text) {
    if (!ok) throw std::runtime_error(text);
}
void napDuLieu(DuLieuKiemThu& data, const QDir& directory) {
    string error;
    check(NapDanhSachMonHoc(data.dsMonHoc, data.dsLopTinChi,
                           data.tenFileMonHoc, data.phienBanDuLieu,
                           directory.filePath("monhoc.txt").toStdString(), error),
          "Cannot load fixture subjects");
    check(NapDanhSachLopSinhVien(data.dsLop, data.tenFileLopSinhVien, data.phienBanDuLieu,
                               directory.filePath("lopsinhvien.txt").toStdString(), error),
          "Cannot load fixture students");
    check(NapDanhSachLopTinChi(data.dsLopTinChi, data.dsMonHoc.root, data.tenFileLopTinChi, data.phienBanDuLieu,
                             directory.filePath("loptinchi.txt").toStdString(), error),
          "Cannot load fixture credit classes");
}
Page* current(MainWindow& window) {
    return qobject_cast<Page*>(qobject_cast<QStackedWidget*>(window.centralWidget())->currentWidget());
}
Page* navigate(MainWindow& window, const QString& id) {
    for (auto* item : current(window)->findChildren<QPushButton*>()) {
        if (item->property("pageId").toString() == id) {
            item->click();
            QApplication::processEvents();
            return current(window);
        }
    }
    throw std::runtime_error("Navigation button missing");
}
template<class Widget, class Predicate>
Widget* find(Page* page, Predicate matches) {
    for (auto* item : page->findChildren<Widget*>())
        if (item->isVisible() && matches(item)) return item;
    throw std::runtime_error("Visible control missing");
}
void expectVisibleText(Page* page, const QString& expected) {
    for (QLabel* label : page->findChildren<QLabel*>()) {
        if (label->isVisible() && label->text() == expected) return;
    }
    throw std::runtime_error(("Missing visible message: " + expected).toStdString());
}
QPushButton* findButton(Page* page, const QString& caption) {
    return find<QPushButton>(page, [&](auto* item) { return caption == item->text(); });
}
QLineEdit* fieldAt(Page* page, const QString& caption) {
    return find<QLineEdit>(page, [&](auto* item) { return caption == item->placeholderText(); });
}
QTableWidget* table(Page* page) { return find<QTableWidget>(page, [](auto*) { return true; }); }
void seed(const QDir& directory, const QString& name, const QByteArray& bytes) {
    QFile file(directory.filePath(name));
    check(file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size(), "Cannot write fixture");
}
void dialogChoice(bool accept) {
    QTimer::singleShot(0, [accept] {
        if (auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget()))
            dialog->done(accept ? QDialog::Accepted : QDialog::Rejected);
    });
}
int rowWithCode(Page* page, int column, const QString& code) {
    auto* grid = table(page);
    for (int row = 0; row < grid->rowCount(); ++row) {
        auto* cell = grid->item(row, column);
        if (cell && cell->text() == code) return row;
    }
    return -1;
}

void rowAction(Page* page, int column, const QString& code, const QString& action) {
    int row = rowWithCode(page, column, code);
    check(row >= 0, "Record missing before row action");
    auto* grid = table(page);
    auto* actions = grid->cellWidget(row, grid->columnCount() - 1);
    find<QPushButton>(page, [&](auto* item) {
        return actions && actions->isAncestorOf(item) && item->toolTip() == action;
    })->click();
}

void checkDashboardShortcuts(MainWindow& window) {
    window.resize(1050, 680);
    auto* student = navigate(window, "student");
    emit table(student)->cellDoubleClicked(0, 1);
    findButton(student, "Quay lại danh sách lớp");
    const struct {
        const char* title;
        const char* destination;
        const char* formTitle;
    } shortcuts[] = {
        {"Mở lớp tín chỉ", "credit_class", "Mở lớp tín chỉ"},
        {"Đăng ký học", "registration", nullptr},
        {"Thêm lớp hành chính", "student", "Thêm lớp"},
        {"Nhập điểm", "score", nullptr},
        {"Báo cáo điểm", "report", nullptr}
    };
    for (const auto& shortcut : shortcuts) {
        Page* dashboard = navigate(window, "dashboard");
        auto* viewport = dashboard->findChild<QScrollArea*>("dashboardScroll")->viewport();
        auto* action = find<QPushButton>(dashboard, [&](auto* button) {
            return button->objectName() == "quickActionButton" && button->text() == shortcut.title;
        });
        check(viewport->rect().contains(QRect(action->mapTo(viewport, QPoint()), action->size())),
              "Dashboard shortcut clipped at 1050 x 680");
        action->click();
        QApplication::processEvents();
        Page* destination = current(window);
        find<QPushButton>(destination, [&](auto* button) {
            return button->property("pageId").toString() == shortcut.destination && button->isChecked();
        });
        if (shortcut.formTitle) {
            find<QWidget>(destination, [&](auto* form) {
                return form->objectName() == "subjectDialog" && form->windowTitle() == shortcut.formTitle;
            });
        }
        if (destination == student) findButton(student, "Thêm lớp");
    }
    window.resize(1536, 900);
}

void checkCatalogCrud(MainWindow& window, const QString& year) {
    Page* page = navigate(window, "student");
    findButton(page, "Thêm lớp")->click();
    fieldAt(page, "Ví dụ: D21CQCN01")->setText("LOPTEST");
    fieldAt(page, "Nhập tên lớp")->setText("Lớp kiểm thử");
    findButton(page, "Lưu")->click();
    expectVisibleText(page, "Đã thêm lớp.");
    rowAction(page, 1, "LOPTEST", "Cập nhật lớp");
    check(fieldAt(page, "Nhập tên lớp")->text() == "Lớp kiểm thử", "Existing class name missing in edit form");
    fieldAt(page, "Nhập tên lớp")->setText("Lớp mới");
    findButton(page, "Lưu")->click();
    expectVisibleText(page, "Đã cập nhật lớp.");
    int row = rowWithCode(page, 1, "LOPTEST");
    check(row >= 0 && table(page)->item(row, 2)->text() == "Lớp mới", "Class rename did not reach table");
    emit table(page)->cellDoubleClicked(row, 1);
    expectVisibleText(page, "Lớp mới");
    findButton(page, "Thêm sinh viên")->click();
    fieldAt(page, "Ví dụ: N21DCCN001")->setText("SVTEST");
    fieldAt(page, "Họ và tên đệm")->setText("Trần");
    fieldAt(page, "Tên")->setText("An");
    fieldAt(page, "Số điện thoại từ 9 đến 11 chữ số")->setText("0901234567");
    findButton(page, "Lưu")->click();
    expectVisibleText(page, "Đã thêm sinh viên.");
    dialogChoice(true);
    rowAction(page, 1, "SVTEST", "Xóa sinh viên");
    expectVisibleText(page, "Đã xóa sinh viên.");
    check(rowWithCode(page, 1, "SVTEST") < 0, "Deleted student still in table");
    findButton(page, "Quay lại danh sách lớp")->click();
    dialogChoice(false);
    rowAction(page, 1, "LOPTEST", "Xóa lớp");
    check(rowWithCode(page, 1, "LOPTEST") >= 0, "Cancelled deletion removed a class");
    dialogChoice(true);
    rowAction(page, 1, "LOPTEST", "Xóa lớp");
    expectVisibleText(page, "Đã xóa lớp.");
    check(rowWithCode(page, 1, "LOPTEST") < 0, "Deleted class still in table");

    page = navigate(window, "credit_class");
    findButton(page, "Mở lớp tín chỉ")->click();
    auto* course = find<QComboBox>(page, [](auto* box) { return box->placeholderText() == "Chọn mã môn học"; });
    course->setCurrentIndex(course->findData("ZT101"));
    auto* yearEdit = fieldAt(page, "Ví dụ: 2026-2027");
    yearEdit->setText("2026-2028");
    findButton(page, "Lưu")->click();
    check(yearEdit->property("invalid").toBool(), "Invalid academic year was not flagged");
    expectVisibleText(page, "Niên khóa phải có dạng YYYY-YYYY và gồm hai năm liên tiếp.");
    check(yearEdit->text() == "2026-2028", "Invalid year was erased");
    yearEdit->setText("2026-202");
    check(yearEdit->property("invalid").toBool(), "Incomplete correction cleared the year error");
    yearEdit->setText(year);
    check(!yearEdit->property("invalid").toBool(), "Corrected year still marked invalid");
    auto* minimum = find<QSpinBox>(page, [](auto* box) { return box->value() == 20; });
    auto* maximum = find<QSpinBox>(page, [](auto* box) { return box->value() == 50; });
    minimum->setValue(60);
    findButton(page, "Lưu")->click();
    expectVisibleText(page, "Sĩ số tối thiểu không được lớn hơn sĩ số tối đa.");
    check(minimum->value() == 60 && maximum->value() == 50, "Capacity error erased the inputs");
    maximum->setValue(65);
    check(!minimum->property("invalid").toBool(), "Raising the maximum did not clear the capacity error");
    minimum->setValue(20);
    maximum->setValue(50);
    findButton(page, "Lưu")->click();
    expectVisibleText(page, "Đã mở lớp tín chỉ.");
    row = rowWithCode(page, 1, "ZT101");
    check(row >= 0, "New credit class missing");
    const QString id = table(page)->item(row, 0)->text();
    rowAction(page, 0, id, "Cập nhật lớp tín chỉ");
    check(fieldAt(page, "Ví dụ: 2026-2027")->text() == year, "Existing credit class year missing in edit form");
    auto* editCourse = find<QComboBox>(page, [](auto* box) { return box->placeholderText() == "Chọn mã môn học"; });
    check(editCourse->currentData().toString() == "ZT101", "Existing credit class subject missing in edit form");
    find<QSpinBox>(page, [](auto* box) { return box->value() == 50; })->setValue(51);
    findButton(page, "Lưu")->click();
    expectVisibleText(page, "Đã cập nhật lớp tín chỉ.");
    check(table(page)->item(row, 7)->text() == "51", "Credit class maximum was not updated");
    dialogChoice(true);
    rowAction(page, 0, id, "Xóa lớp tín chỉ");
    expectVisibleText(page, "Đã xóa lớp tín chỉ.");
    check(rowWithCode(page, 0, id) < 0, "Deleted credit class still in table");
}
}

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    try {
#ifdef Q_OS_WIN
        for (const auto& font : {"segoeui.ttf", "seguisb.ttf", "segoeuib.ttf"})
            QFontDatabase::addApplicationFont(QString("C:/Windows/Fonts/") + font);
        app.setFont(QFont("Segoe UI", 10));
#endif
        QFile qss(":/ptit/styles/ptit.qss");
        check(qss.open(QIODevice::ReadOnly), "Cannot read application stylesheet");
        auto style = QString::fromUtf8(qss.readAll());
        style.replace("__CHEVRON_DOWN_ICON__", ":/ptit/icons/chevron_down.svg");
        style.replace("__CHEVRON_UP_ICON__", ":/ptit/icons/chevron_up.svg");
        app.setStyleSheet(style);
        if (const auto output = qEnvironmentVariable("QLTC_QT_SCREENSHOTS"); !output.isEmpty()) {
            QDir directory(output);
            check(directory.mkpath("."), "Cannot create screenshot directory");
            auto data = std::make_unique<DuLieuKiemThu>();
            napDuLieu(*data, QDir(QString::fromUtf8(QLTC_SOURCE_DATA_DIR)));
            MainWindow window(data->dsLop, data->dsLopTinChi, data->dsMonHoc,
                              data->phienBanDuLieu,
                              data->tenFileLopSinhVien, data->tenFileMonHoc, data->tenFileLopTinChi, {});
            window.show();
            for (int width : {1050, 1536}) {
                window.resize(width, width == 1050 ? 680 : 900);
                for (const auto id : {"dashboard", "subject", "credit_class", "student", "registration", "score", "report"}) {
                    navigate(window, id);
                    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
                    app.processEvents();
                    QCoreApplication::sendPostedEvents(nullptr, QEvent::LayoutRequest);
                    app.processEvents();
                    check(window.grab().save(directory.filePath(QString("%1-%2.png").arg(id).arg(width))),
                          "Cannot save screenshot");
                }
            }
        }

        QTemporaryDir fixture;
        check(fixture.isValid(), "Cannot create test directory");
        QDir root(fixture.path());
        auto year = QByteArray::fromStdString(NienKhoaHienTai());
        const auto previousYear = QByteArray::number(year.left(4).toInt() - 1) + "-" + year.left(4);
        QByteArray subjectData = "INT101|Lập trình|3|1\nINT102|Cơ sở dữ liệu|3|0\n";
        for (int i = 101; i <= 113; ++i)
            subjectData += "ZT" + QByteArray::number(i) + "|Mon thu nghiem|3|0\n";
        seed(root, "monhoc.txt", subjectData);
        QByteArray studentData = "D26CQCN01|Công nghệ thông tin 1\n"
            "N26DCCN001|Nguyễn Văn|An|Nam|0912345678\nN26DCCN002|Trần Văn|Bình|Nam|0912345679\n";
        for (int i = 3; i <= 16; ++i)
            studentData += "N26DCCN" + QByteArray::number(i).rightJustified(3, '0')
                + "|Lê Văn|Zung|Nam|0912345678\n";
        studentData += "#\n";
        seed(root, "lopsinhvien.txt", studentData);
        seed(root, "loptinchi.txt", "1|INT101|" + year + "|1|1|1|30|0\nN26DCCN001|6.56|0\nN26DCCN003|-1|1\n#\n"
            "2|INT102|" + year + "|1|1|1|30|0\n#\n"
            "3|INT101|" + year + "|2|1|1|30|0\n#\n"
            "4|INT102|" + previousYear + "|1|1|1|30|0\n#\n");
        auto data = std::make_unique<DuLieuKiemThu>();
        napDuLieu(*data, root);
        MainWindow window(data->dsLop, data->dsLopTinChi, data->dsMonHoc,
                          data->phienBanDuLieu,
                          data->tenFileLopSinhVien, data->tenFileMonHoc, data->tenFileLopTinChi, {});
        window.show();
        checkDashboardShortcuts(window);
        checkCatalogCrud(window, QString::fromUtf8(year));
        auto* view = navigate(window, "credit_class");

        // Kết quả lọc giữ con trỏ lớp gốc cả khi chuyển trang.
        int maDau = data->dsLopTinChi.maTiepTheo;
        string errorLocLop;
        for (int i = 0; i < 10; ++i) {
            check(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root,
                      data->tenFileLopTinChi, data->phienBanDuLieu,
                      {0, "ZT101", year.toStdString(), 1, 20 + i, 1, 30}, errorLocLop),
                  "Cannot add credit classes for pagination");
        }
        view->refresh();
        check(table(view)->rowCount() == 12, "Credit class first page did not load");
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 2, "Credit class second page did not load");
        QApplication::processEvents();
        const QString maBiXoa = table(view)->item(0, 0)->text();
        const string tepLopTinChi = data->tenFileLopTinChi;
        data->tenFileLopTinChi = root.filePath("missing_directory/loptinchi.txt").toStdString();
        dialogChoice(true);
        rowAction(view, 0, maBiXoa, "Xóa lớp tín chỉ");
        expectVisibleText(view, QString("Không thể mở tệp dữ liệu để ghi: ")
                              + QString::fromStdString(data->tenFileLopTinChi));
        check(!TimLopTinChiTheoMa(data->dsLopTinChi, maBiXoa.toInt())
              && table(view)->rowCount() == 1 && rowWithCode(view, 0, maBiXoa) < 0,
              "Failed file write left a deleted credit class in the cached table");

        QApplication::processEvents();
        // Nạp lại file thay thế các đối tượng lớp, rồi chuyển trang trước khi gọi refresh.
        check(NapDanhSachLopTinChi(data->dsLopTinChi, data->dsMonHoc.root,
                  data->tenFileLopTinChi, data->phienBanDuLieu, tepLopTinChi, errorLocLop),
              "Cannot reload credit class fixture");
        findButton(view, "1")->click();
        check(table(view)->rowCount() == 12, "Reload did not refresh credit class first page");
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 2 && rowWithCode(view, 0, maBiXoa) >= 0,
              "Reloaded class missing after pagination");

        QApplication::processEvents();
        for (int i = 0; i < 10; ++i) {
            check(XoaVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root,
                      data->tenFileLopTinChi, data->phienBanDuLieu, maDau + i, errorLocLop),
                  "Cannot remove credit class fixture");
        }
        findButton(view, "1")->click();
        check(table(view)->rowCount() == 4, "Credit class table retained deleted classes after pagination");
        QApplication::processEvents();

        check(table(view)->item(0, 2) && table(view)->item(0, 2)->text() == "Lập trình",
              "Credit class table did not display the subject name");
        const int nextTerm = rowWithCode(view, 0, "3");
        check(nextTerm >= 0 && table(view)->item(nextTerm, 3)->text() == QString::fromUtf8(year)
              && table(view)->item(nextTerm, 4)->text() == "2" && table(view)->item(nextTerm, 5)->text() == "1",
              "Year, semester or group missing for a second section of the same subject");
        QPersistentModelIndex creditBeforeSubjectChange(table(view)->model()->index(0, 0));
        view = navigate(window, "subject");
        check(table(view)->rowCount() == 12, "First subject page did not load");
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 3 && table(view)->item(0, 0)->text() == "13"
              && table(view)->item(0, 1)->text() == "ZT111", "Second subject page was rendered incorrectly");
        QPersistentModelIndex subjectPageTwo(table(view)->model()->index(0, 1));
        navigate(window, "dashboard");
        view = navigate(window, "subject");
        check(subjectPageTwo.isValid() && table(view)->item(0, 1)->text() == "ZT111",
              "Returning to an unchanged subject page rebuilt the table");

        const string tepMonHocGoc = data->tenFileMonHoc;
        data->tenFileMonHoc = root.filePath("missing_directory/subjects.txt").toStdString();
        dialogChoice(true);
        rowAction(view, 1, "ZT113", "Xóa môn học");
        expectVisibleText(view, QString("Không thể mở tệp dữ liệu để ghi: ")
                              + QString::fromStdString(data->tenFileMonHoc));
        check(!TimMonHoc(data->dsMonHoc.root, "ZT113") && table(view)->rowCount() == 2
              && rowWithCode(view, 1, "ZT113") < 0, "Failed subject write retained a deleted node in the table");
        QApplication::processEvents();
        string subjectReloadError;
        check(NapDanhSachMonHoc(data->dsMonHoc, data->dsLopTinChi, data->tenFileMonHoc,
                  data->phienBanDuLieu, tepMonHocGoc, subjectReloadError), "Cannot reload subject fixture");
        findButton(view, "1")->click();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 3 && rowWithCode(view, 1, "ZT113") >= 0,
              "Subject pagination did not refresh after reloading the tree");
        QApplication::processEvents();
        findButton(view, "1")->click();
        check(table(view)->rowCount() == 12 && table(view)->item(0, 1)->text() == "INT101",
              "Returning to the first subject page failed");
        fieldAt(view, "Tìm theo mã hoặc tên môn học...")->setText("INT102");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 1, "Subject search failed");
        findButton(view, "Thêm môn học")->click();
        findButton(view, "Lưu")->click();
        expectVisibleText(view, "Vui lòng nhập mã môn học.");
        expectVisibleText(view, "Vui lòng nhập tên môn học.");
        fieldAt(view, "Ví dụ: INT101")->setText("INT101");
        fieldAt(view, "Nhập tên môn học")->setText("Môn trùng");
        findButton(view, "Lưu")->click();
        expectVisibleText(view, "Mã môn học đã tồn tại.");
        fieldAt(view, "Ví dụ: INT101")->setText("INT103");
        fieldAt(view, "Nhập tên môn học")->setText("Mạng máy tính");
        findButton(view, "Lưu")->click();
        expectVisibleText(view, "Đã thêm môn học.");
        QFile subjects(root.filePath("monhoc.txt"));
        check(subjects.open(QIODevice::ReadOnly) && subjects.readAll().contains("INT103|"), "New subject was not saved");
        subjects.close();
        QPersistentModelIndex subjectAfterAdd(table(view)->model()->index(0, 1));
        view = navigate(window, "credit_class");
        check(!creditBeforeSubjectChange.isValid(), "Credit table was not refreshed after a subject change");
        view = navigate(window, "subject");
        check(subjectAfterAdd.isValid(), "A subject edit was refreshed a second time on navigation");

        fieldAt(view, "Tìm theo mã hoặc tên môn học...")->clear();
        findButton(view, "Lọc")->click();
        auto* subjectOrder = find<QComboBox>(view, [](auto* item) { return item->itemText(1) == "Tên môn A → Z"; });
        subjectOrder->setCurrentIndex(1);
        check(table(view)->item(0, 1)->text() == "INT102", "Subject list was not sorted by name");
        findButton(view, "Thêm môn học")->click();
        fieldAt(view, "Ví dụ: INT101")->setText("INT104");
        fieldAt(view, "Nhập tên môn học")->setText("An toàn thông tin");
        findButton(view, "Lưu")->click();
        check(table(view)->item(0, 1)->text() == "INT104", "Adding a subject left the sorted list stale");

        auto* editCell = table(view)->cellWidget(0, 6);
        find<QPushButton>(view, [editCell](auto* item) {
            return editCell->isAncestorOf(item) && item->toolTip() == "Cập nhật môn học";
        })->click();
        check(fieldAt(view, "Nhập tên môn học")->text() == "An toàn thông tin", "Existing subject name missing in edit form");
        check(find<QSpinBox>(view, [](auto* box) { return box->value() == 3; }) != nullptr, "Theory credits missing in edit form");
        find<QSpinBox>(view, [](auto* box) { return box->value() == 0; });
        fieldAt(view, "Nhập tên môn học")->setText("Xác suất");
        findButton(view, "Lưu")->click();
        check(table(view)->item(0, 1)->text() == "INT102", "Renaming a subject did not reorder the list");
        expectVisibleText(view, "Đã cập nhật môn học.");
        subjectOrder->setCurrentIndex(2);
        check(table(view)->item(0, 1)->text() == "INT104", "Reversing the subject order failed after rename");

        auto* deleteCell = table(view)->cellWidget(0, 6);
        dialogChoice(true);
        find<QPushButton>(view, [deleteCell](auto* item) {
            return deleteCell->isAncestorOf(item) && item->toolTip() == "Xóa môn học";
        })->click();
        check(table(view)->item(0, 1)->text() != "INT104", "Deleting a subject left the sorted list stale");
        expectVisibleText(view, "Đã xóa môn học.");
        QPersistentModelIndex subjectBeforeOtherChanges(table(view)->model()->index(0, 1));

        view = navigate(window, "student");
        auto* classTable = table(view);
        dialogChoice(true);
        find<QPushButton>(view, [](auto* item) { return item->toolTip() == "Xóa lớp"; })->click();
        expectVisibleText(view, "Không thể xóa lớp đang có sinh viên.");
        QPersistentModelIndex classBeforePhoneEdit(classTable->model()->index(0, 1));
        emit classTable->cellDoubleClicked(0, 1);
        check(table(view)->rowCount() == 15, "First student detail page did not load");
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 0)->text() == "16"
              && table(view)->item(0, 1)->text() == "N26DCCN016", "Second student page was rendered incorrectly");
        auto* searchStudent = fieldAt(view, "Tìm theo mã sinh viên hoặc tên...");
        searchStudent->setText("TRẦN VĂN");
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN016",
              "Student search ran before clicking its button");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN002",
              "Vietnamese student search did not return the matching student");

        find<QPushButton>(view, [](auto* item) { return item->toolTip() == "Cập nhật sinh viên"; })->click();
        fieldAt(view, "Số điện thoại từ 9 đến 11 chữ số")->setText("0901234567");
        findButton(view, "Lưu")->click();
        check(table(view)->item(0, 5)->text() == "0901234567", "Student phone change did not refresh the detail table");
        find<QLabel>(view, [](auto* item) {
            return item->objectName() == "dialogStatus" && item->text() == "Đã cập nhật sinh viên.";
        });
        QEventLoop closeDelay;
        QPointer<QWidget> editedForm = find<QWidget>(view, [](auto* item) {
            return item->objectName() == "subjectDialog";
        });
        QObject::connect(editedForm, &QObject::destroyed, &closeDelay, &QEventLoop::quit);
        QTimer::singleShot(2500, &closeDelay, &QEventLoop::quit);
        closeDelay.exec();
        check(editedForm.isNull(), "Updated student form did not close");
        check(classBeforePhoneEdit.isValid() && classTable->item(0, 3)->text() == "16",
              "Student phone change rebuilt the class list");

        string studentError;
        check(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "D26CQCN01",
              {"N26DCCN017", "Lê Văn", "An", "Nam", "0901234567"}, studentError), "Cannot add a test student");
        view->refresh();
        check(!classBeforePhoneEdit.isValid() && classTable->item(0, 3)->text() == "17",
              "Adding a student did not refresh the class size");
        check(XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien, data->phienBanDuLieu,
              "N26DCCN017", studentError), "Cannot remove the test student");
        view->refresh();
        check(classTable->item(0, 3)->text() == "16", "Removing a student did not refresh the class size");

        searchStudent->clear();
        findButton(view, "Tìm kiếm")->click();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN016",
              "Student second page did not load before reload");
        const string tepSinhVienGoc = data->tenFileLopSinhVien;
        check(NapDanhSachLopSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu,
                  tepSinhVienGoc, studentError), "Cannot reload student fixture");
        QApplication::processEvents();
        findButton(view, "1")->click();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN016",
              "Student pagination did not refresh after reloading linked lists");
        QApplication::processEvents();
        data->tenFileLopSinhVien = root.filePath("missing_directory/students.txt").toStdString();
        dialogChoice(true);
        rowAction(view, 1, "N26DCCN016", "Xóa sinh viên");
        expectVisibleText(view, QString("Không thể mở tệp dữ liệu để ghi: ")
                              + QString::fromStdString(data->tenFileLopSinhVien));
        check(!TimSinhVienTheoMa(data->dsLop, "N26DCCN016") && table(view)->rowCount() == 15
              && rowWithCode(view, 1, "N26DCCN016") < 0, "Failed student write retained a deleted node in the table");
        check(NapDanhSachLopSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu,
                  tepSinhVienGoc, studentError), "Cannot restore student fixture");
        view->refresh();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN016",
              "Restored student missing from the table");

        view = navigate(window, "credit_class");
        auto* underfilledYear = find<QComboBox>(view, [&](auto* box) {
            return box->findData(QString::fromUtf8(previousYear)) > 0;
        });
        auto* underfilledSemester = find<QComboBox>(view, [](auto* box) {
            return box->count() == 4 && box->itemText(3) == "3";
        });
        underfilledYear->setCurrentIndex(underfilledYear->findData(QString::fromUtf8(previousYear)));
        underfilledSemester->setCurrentIndex(1);
        bool previewSubjectFound = false;
        QTimer::singleShot(0, [&] {
            auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
            if (!dialog) return;
            auto* preview = dialog->findChild<QTableWidget*>();
            previewSubjectFound = preview && preview->item(0, 1) && preview->item(0, 1)->text() == "INT102 – Cơ sở dữ liệu";
            dialog->reject();
        });
        findButton(view, "Hủy lớp thiếu sĩ số")->click();
        check(previewSubjectFound, "Underfilled preview did not show the subject name");
        Loptinchi* underfilledClass = TimLopTinChiTheoMa(data->dsLopTinChi, 4);
        check(underfilledClass && !underfilledClass->HUYLOP, "Rejecting the preview cancelled a class");
        int versionBeforeCancel = data->phienBanDuLieu.lopTinChi;
        dialogChoice(true);
        findButton(view, "Hủy lớp thiếu sĩ số")->click();
        check(underfilledClass->HUYLOP && data->phienBanDuLieu.lopTinChi == versionBeforeCancel + 1,
              "Confirming the preview did not cancel the selected class");
        expectVisibleText(view, "Đã hủy 1 lớp tín chỉ thiếu sĩ số.");
        underfilledYear->setCurrentIndex(0);
        underfilledSemester->setCurrentIndex(0);
        QWidget* firstCreditActions = table(view)->cellWidget(0, table(view)->columnCount() - 1);
        dialogChoice(true);
        find<QPushButton>(view, [firstCreditActions](auto* item) {
            return firstCreditActions->isAncestorOf(item) && item->toolTip() == "Xóa lớp tín chỉ";
        })->click();
        expectVisibleText(view, "Không thể xóa lớp tín chỉ đã có dữ liệu đăng ký.");
        emit table(view)->cellDoubleClicked(0, 0);
        check(table(view)->rowCount() == 2, "Credit class detail did not load");
        expectVisibleText(view, QString("Lớp tín chỉ 1 • INT101 • %1 • Học kỳ 1 • Nhóm 1").arg(QString::fromUtf8(year)));
        check(table(view)->item(0, 1)->text() == "Nguyễn Văn An" && table(view)->item(0, 2)->text() == "Đang đăng ký",
              "Credit class detail did not display the student's name and registration status");
        check(table(view)->item(1, 2)->text() == "Đã hủy", "Cancelled registration label changed");
        auto* activeBadge = table(view)->cellWidget(0, 2);
        auto* cancelledBadge = table(view)->cellWidget(1, 2);
        auto* activeLabel = activeBadge ? activeBadge->findChild<QLabel*>() : nullptr;
        auto* cancelledLabel = cancelledBadge ? cancelledBadge->findChild<QLabel*>() : nullptr;
        check(activeLabel && activeLabel->text() == "Đang đăng ký" && activeLabel->styleSheet().contains("#15803d"),
              "Active registration must have the green badge");
        check(cancelledLabel && cancelledLabel->text() == "Đã hủy" && cancelledLabel->styleSheet().contains("#dc2626"),
              "Cancelled registration must have the red badge");
        fieldAt(view, "Tìm theo mã sinh viên hoặc tên...")->setText("NGUYỄN");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 0)->text() == "N26DCCN001",
              "Roster name search did not return the enrolled student");
        auto* rosterSearch = fieldAt(view, "Tìm theo mã sinh viên hoặc tên...");
        rosterSearch->setText("KHONGTONTAI");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 0, "Roster search did not clear rows when nothing matched");
        rosterSearch->clear();
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 2, "Clearing the roster search did not restore all registrations");
        view = navigate(window, "registration");
        auto* studentInput = fieldAt(view, "Nhập mã sinh viên...");
        auto* semester = find<QComboBox>(view, [](auto* item) { return item->currentText() == "Học kỳ 1"; });
        auto* yearSelector = find<QComboBox>(view, [&year](auto* item) {
            return item->currentData().toString() == QString::fromUtf8(year);
        });
        auto chooseFirst = [&view] {
            find<QRadioButton>(view, [](auto*) { return true; })->click();
        };
        auto expectBlocked = [&view](const QString& message) {
            dialogChoice(false);
            findButton(view, "Xác nhận đăng ký")->click();
            QApplication::processEvents();
            find<NotificationBanner>(view, [&](auto* notice) { return notice->toolTip() == message; });
        };

        studentInput->setText("N26DCCN002");
        findButton(view, "Tìm sinh viên")->click();
        check(table(view)->rowCount() == 2, "Registration did not load open classes");
        chooseFirst();
        studentInput->setText("N26DCCN001");
        check(table(view)->rowCount() == 0, "Changing student code must clear the old class list");
        expectBlocked("Vui lòng xác nhận sinh viên trước");
        studentInput->setText("N26DCCN002");
        expectBlocked("Vui lòng xác nhận sinh viên trước");
        findButton(view, "Tìm sinh viên")->click();
        chooseFirst();

        semester->setCurrentIndex(1);
        check(table(view)->rowCount() == 0, "Changing semester must only clear the class list");
        expectBlocked("Vui lòng hiển thị lớp đang mở trước");
        navigate(window, "dashboard");
        view = navigate(window, "registration");
        check(table(view)->rowCount() == 0, "Returning to registration must not load an unapplied semester");
        findButton(view, "Hiển thị lớp đang mở")->click();
        check(table(view)->rowCount() == 1, "Explicitly loading the new semester did not load its classes");
        chooseFirst();

        yearSelector->setCurrentIndex(1);
        check(table(view)->rowCount() == 0, "Changing academic year must clear the old class list");
        expectBlocked("Vui lòng hiển thị lớp đang mở trước");
        yearSelector->setCurrentIndex(0);
        semester->setCurrentIndex(0);
        findButton(view, "Hiển thị lớp đang mở")->click();
        check(table(view)->rowCount() == 2, "Reloading the original term did not load its classes");
        chooseFirst();
        dialogChoice(true);
        findButton(view, "Xác nhận đăng ký")->click();
        auto* registered = find<QTableWidget>(view, [](auto* item) { return item->columnCount() == 3; });
        check(registered->rowCount() == 1 && registered->item(0, 0)->text() == "INT101"
              && registered->item(0, 1)->text() == "Lập trình", "Registered table did not display the new registration");

        view = navigate(window, "score");
        window.resize(1050, 680);
        QApplication::processEvents();
        auto* saveButton = findButton(view, "Lưu điểm");
        auto* scroll = view->findChild<QScrollArea*>("subjectScroll");
        const QPoint initial = saveButton->mapTo(&window, QPoint());
        check(window.rect().contains(QRect(initial, saveButton->size())), "Save button outside compact window");
        scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->maximum());
        check(saveButton->mapTo(&window, QPoint()) == initial, "Save button moves with score content");
        scroll->verticalScrollBar()->setValue(0);
        auto* scoreSemester = find<QComboBox>(view, [](auto* item) {
            return item->findText("Học kỳ 1") >= 0;
        });
        check(scoreSemester->count() == 3 && scoreSemester->findData(3) >= 0,
              "Score page must always offer three semesters");
        scoreSemester->setCurrentIndex(scoreSemester->findData(3));
        scoreSemester->setCurrentIndex(scoreSemester->findData(1));
        findButton(view, "Hiển thị danh sách")->click();
        auto* grades = table(view);
        check(grades->rowCount() == 2, "Score page did not load the saved registration");
        check(grades->item(0, 2)->text() == "Nguyễn Văn" && grades->item(0, 3)->text() == "An",
              "Score page did not load the student's name");
        auto* grade = qobject_cast<QLineEdit*>(grades->cellWidget(0, 4));
        check(grade && grade->text() == "6.56", "Previously saved grade must retain its precision");
        view = navigate(window, "report");
        findButton(view, "Điểm trung bình khóa học")->click();
        check(table(view)->item(0, 4) && table(view)->item(0, 4)->text() == "6.6",
              "Course average must round previously saved grades to one decimal place");

        view = navigate(window, "score");
        grade = qobject_cast<QLineEdit*>(table(view)->cellWidget(0, 4));
        check(grade && grade->text() == "6.56", "Reopening the editor must preserve the saved grade");
        grade->selectAll();
        grade->insert("8.5");
        check(grade->text() == "8.5" && grade->hasAcceptableInput(), "One decimal place must be accepted");
        QKeyEvent extraDigit(QEvent::KeyPress, Qt::Key_6, Qt::NoModifier, "6");
        QApplication::sendEvent(grade, &extraDigit);
        check(grade->text() == "8.5", "Typing a second decimal place must be rejected");
        grade->selectAll();
        QApplication::clipboard()->setText("8.56");
        grade->paste();
        check(grade->text() == "8.5", "Pasting a second decimal place must be rejected");
        dialogChoice(false);
        check(navigate(window, "report") == view && CoDiemChuaLuu(data->dsLopTinChi.banNhap),
              "Cancelling navigation must keep the draft open");
        dialogChoice(true);
        view = navigate(window, "report");
        check(data->dsLopTinChi.banNhap.bangDiem == nullptr, "Leaving the score page must close the draft");
        findButton(view, "Bảng điểm tổng kết")->click();
        check(table(view)->item(0, 3) && table(view)->item(0, 3)->text() == "8.5", "Saved grade did not reach the report");
        findButton(view, "Điểm trung bình khóa học")->click();
        check(table(view)->item(0, 4) && table(view)->item(0, 4)->text() == "8.5", "Course average must round to one decimal place");
        QPersistentModelIndex reportResult(table(view)->model()->index(0, 4));
        view = navigate(window, "subject");
        check(subjectBeforeOtherChanges.isValid(), "Unrelated registration or grade changes refreshed the subject table");
        view = navigate(window, "report");
        check(reportResult.isValid() && table(view)->item(0, 4)->text() == "8.5",
              "Unchanged report was discarded during navigation");

        view = navigate(window, "score");
        grade = qobject_cast<QLineEdit*>(table(view)->cellWidget(0, 4));
        check(grade && grade->text() == "8.5", "Saved grade was lost after leaving the score page");
        grade->setText("9.5");
        bool printAskedToSave = false;
        bool printedSavedGrade = false;
        bool printedSubjectName = false;
        QTimer::singleShot(0, [&] {
            auto* prompt = qobject_cast<QDialog*>(QApplication::activeModalWidget());
            if (!prompt) return;
            if (prompt->windowTitle() != "Điểm chưa lưu") {
                prompt->reject();
                return;
            }
            printAskedToSave = true;
            QTimer::singleShot(0, [&] {
                auto* report = qobject_cast<QDialog*>(QApplication::activeModalWidget());
                if (!report) return;
                auto* rows = report->findChild<QTableWidget*>();
                printedSavedGrade = rows && rows->item(0, 4) && rows->item(0, 4)->text() == "8.5";
                for (auto* title : report->findChildren<QLabel*>()) {
                    if (title->text() == "Bảng điểm môn học – Lập trình") printedSubjectName = true;
                }
                report->accept();
            });
            prompt->done(2);
        });
        findButton(view, "In bảng điểm")->click();
        check(printAskedToSave && printedSavedGrade, "Printing must prompt and use the saved grade after discard");
        check(printedSubjectName, "Printed report did not display the subject name");

        grade = qobject_cast<QLineEdit*>(table(view)->cellWidget(0, 4));
        check(grade && grade->text() == "8.5", "Discarding a draft must restore the saved grade");
        grade->setText("9.5");
        dialogChoice(false);
        check(!window.close() && CoDiemChuaLuu(data->dsLopTinChi.banNhap), "Cancelling exit must keep the draft");
        QTimer::singleShot(0, [] {
            if (auto* prompt = qobject_cast<QDialog*>(QApplication::activeModalWidget())) prompt->done(2);
        });
        check(window.close() && data->dsLopTinChi.banNhap.bangDiem == nullptr,
              "Discarding the draft must allow exit and close the draft");
        return 0;
    } catch (const std::exception& error) {
        qCritical("%s", error.what());
        return 1;
    }
}

