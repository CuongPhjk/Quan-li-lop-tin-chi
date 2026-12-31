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

void capturePreview(QWidget& widget, const char* name, bool editor = false) {
    const QString output = qEnvironmentVariable("QLTC_QT_SCREENSHOTS");
    if (output.isEmpty()) return;
    if (editor) {
        QEventLoop settle;
        QTimer::singleShot(260, &settle, &QEventLoop::quit);
        settle.exec();
    }
    QCoreApplication::sendPostedEvents(nullptr, QEvent::LayoutRequest);
    const QString file = QDir(output).filePath(QString::fromLatin1(name) + ".png");
    if (!widget.grab().save(file)) qWarning() << "Cannot save screenshot" << file;
}

QList<QRect> controlPositions(QWidget* view) {
    QApplication::processEvents();
    QList<QRect> result;
    for (auto* item : view->findChildren<QWidget*>()) {
        if (!item->isVisible() || item->objectName() == "noticeClose") continue;
        if (item->objectName() == "pageTitle" || qobject_cast<QPushButton*>(item)
            || qobject_cast<QTableWidget*>(item) || qobject_cast<QLineEdit*>(item)
            || qobject_cast<QComboBox*>(item) || qobject_cast<QSpinBox*>(item))
            result.append(QRect(item->mapTo(view, QPoint()), item->size()));
    }
    return result;
}

void checkNoticeLayout(MainWindow& window, const QString& id, bool detail = false) {
    Page* page = navigate(window, id);
    if (detail) emit table(page)->cellDoubleClicked(0, 1);
    auto* title = find<QLabel>(page, [](auto* item) { return item->objectName() == "pageTitle"; });
    auto bounds = [page](QWidget* widget) { return QRect(widget->mapTo(page, QPoint()), widget->size()); };
    for (int width : {1050, 1536}) {
        window.resize(width, width == 1050 ? 680 : 900);
        QApplication::processEvents();
        const auto before = controlPositions(page);
        if (!detail && id == "credit_class") findButton(page, "Hủy lớp thiếu sĩ số")->click();
        else if (id == "registration") findButton(page, "Tìm sinh viên")->click();
        else if (!detail && id == "student") {
            dialogChoice(true);
            rowAction(page, 1, "D26CQCN01", "Xóa lớp");
        } else {
            for (auto* banner : page->findChildren<NotificationBanner*>())
                if (banner->parentWidget()->isVisible()) banner->message("Đã hoàn tác.", NoticeKind::Success);
        }
        check(controlPositions(page) == before, "Showing a notice moved the page controls");
        auto* notice = find<NotificationBanner>(page, [](auto*) { return true; });
        auto* message = notice->findChild<QLabel*>("noticeMessage");
        check(message && message->font().family() == "Segoe UI" && message->font().pixelSize() == 14,
              "Notice font does not match the page");
        check(message->fontMetrics().horizontalAdvance(message->text()) <= message->width(),
              "The required field prompt is truncated");
        const QRect box = bounds(notice);
        check(box.left() > bounds(title).right() && box.top() < bounds(title).bottom()
              && box.bottom() > bounds(title).top() && page->rect().contains(box),
              "Notice does not fit beside the page title");
        for (const auto& control : before)
            check(!box.intersects(control), "Notice overlaps a page control");
        const auto name = id + (detail ? "-detail" : "") + "-notice-" + QString::number(width);
        capturePreview(window, name.toLatin1().constData());
        const QString longMessage = QString("Không thể mở tệp dữ liệu để ghi: ") + QString(200, 'x');
        notice->message(longMessage);
        check(controlPositions(page) == before && notice->toolTip() == longMessage,
              "Long error text changed the layout or lost the full message");
        auto* close = notice->findChild<QPushButton*>("noticeClose");
        check(close && close->isVisible(), "Missing notice close button");
        close->click();
        check(!notice->isVisible() && controlPositions(page) == before, "Closing a notice moved the page controls");
    }
}

void checkCatalogCrud(MainWindow& window, const QString& year) {
    Page* page = navigate(window, "student");
    findButton(page, "Thêm lớp")->click();
    capturePreview(window, "add-class", true);
    fieldAt(page, "Ví dụ: D21CQCN01")->setText("LOPTEST");
    fieldAt(page, "Nhập tên lớp")->setText("lớp kiểm thử");
    findButton(page, "Lưu")->click();
    expectVisibleText(page, "Đã thêm lớp.");
    QApplication::processEvents();
    auto* status = find<QLabel>(page, [](auto* item) { return item->objectName() == "dialogStatus"; });
    check(status->wordWrap() && status->mapTo(page, QPoint()).y() + status->height()
          <= findButton(page, "Lưu")->mapTo(page, QPoint()).y(), "Form status must appear above the buttons");
    rowAction(page, 1, "LOPTEST", "Cập nhật lớp");
    check(fieldAt(page, "Nhập tên lớp")->text() == "Lớp Kiểm Thử", "Existing class name missing in edit form");
    auto* className = fieldAt(page, "Nhập tên lớp");
    className->setText("@@@@");
    findButton(page, "Lưu")->click();
    QApplication::processEvents();
    capturePreview(window, "edit-class-invalid", true);
    auto* error = find<QLabel>(page, [](auto* item) { return item->objectName() == "fieldError"; });
    check(error->wordWrap() && error->mapTo(page, QPoint()).y() >= className->mapTo(page, QPoint()).y() + className->height()
          && error->height() >= error->heightForWidth(error->width()), "Class error must wrap below the input");
    className->setText("lớp MỚI");
    check(!error->isVisible(), "Correcting the class name did not clear the error");
    findButton(page, "Lưu")->click();
    expectVisibleText(page, "Đã cập nhật lớp.");
    int row = rowWithCode(page, 1, "LOPTEST");
    check(row >= 0 && table(page)->item(row, 2)->text() == "Lớp Mới", "Class rename did not reach table");
    emit table(page)->cellDoubleClicked(row, 1);
    expectVisibleText(page, "Lớp Mới");
    auto* undo = findButton(page, "Hoàn tác");
    check(!undo->isEnabled(), "Class history leaked into student detail");
    findButton(page, "Thêm sinh viên")->click();
    capturePreview(window, "add-student", true);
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
    undo->click();
    check(rowWithCode(page, 1, "SVTEST") >= 0, "Undo did not restore student");
    undo->click();
    check(rowWithCode(page, 1, "SVTEST") < 0 && !undo->isEnabled(), "Undo student addition failed");
    findButton(page, "Quay lại danh sách lớp")->click();
    dialogChoice(false);
    rowAction(page, 1, "LOPTEST", "Xóa lớp");
    check(rowWithCode(page, 1, "LOPTEST") >= 0, "Cancelled deletion removed a class");
    dialogChoice(true);
    rowAction(page, 1, "LOPTEST", "Xóa lớp");
    expectVisibleText(page, "Đã xóa lớp.");
    check(rowWithCode(page, 1, "LOPTEST") < 0, "Deleted class still in table");

    undo->click();
    check(rowWithCode(page, 1, "LOPTEST") >= 0, "Undo did not restore class");
    dialogChoice(true);
    rowAction(page, 1, "LOPTEST", "Xóa lớp");
    page = navigate(window, "credit_class");
    check(!findButton(page, "Hoàn tác")->isEnabled(), "Undo history survived navigation");
    findButton(page, "Mở lớp tín chỉ")->click();
    capturePreview(window, "add-credit-class", true);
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
    findButton(page, "Hủy")->click();
    undo = findButton(page, "Hoàn tác");
    undo->click();
    check(rowWithCode(page, 0, id) == row && table(page)->item(row, 7)->text() == "51", "Undo deletion lost section ID");
    undo->click();
    check(table(page)->item(row, 7)->text() == "50", "Undo did not restore capacity");
    undo->click();
    check(rowWithCode(page, 0, id) < 0 && !undo->isEnabled(), "Undo section addition failed");
}
}

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    StackUndo undoStack;
    try {
#ifdef Q_OS_WIN
        for (const auto& font : {"segoeui.ttf", "seguisb.ttf", "segoeuib.ttf"})
            QFontDatabase::addApplicationFont(QString("C:/Windows/Fonts/") + font);
        app.setFont(QFont("Segoe UI", 10));
#endif
        QFile qss(":/ptit/styles/ptit.qss");
        check(qss.open(QIODevice::ReadOnly), "Cannot read application stylesheet");
        app.setStyleSheet(QString::fromUtf8(qss.readAll()));
        if (const auto output = qEnvironmentVariable("QLTC_QT_SCREENSHOTS"); !output.isEmpty()) {
            QDir directory(output);
            check(directory.mkpath("."), "Cannot create screenshot directory");
            auto data = std::make_unique<DuLieuKiemThu>();
            napDuLieu(*data, QDir(QString::fromUtf8(QLTC_SOURCE_DATA_DIR)));
            MainWindow window(data->dsLop, data->dsLopTinChi, data->dsMonHoc,
                              data->phienBanDuLieu,
                              data->tenFileLopSinhVien, data->tenFileMonHoc, data->tenFileLopTinChi, undoStack, {});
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
        for (int i = 101; i <= 120; ++i)
            subjectData += "ZT" + QByteArray::number(i) + "|Mon thu nghiem|3|0\n";
        subjectData += "ZT121|Mon thu nghiem|20|20\n";
        seed(root, "monhoc.txt", subjectData);
        QByteArray studentData = "D26CQCN01|Công nghệ thông tin 1\n"
            "N26DCCN001|Nguyễn Văn|An|Nam|0912345678\nN26DCCN002|Trần Văn|Bình|Nam|0912345679\n";
        for (int i = 3; i <= 21; ++i)
            studentData += "N26DCCN" + QByteArray::number(i).rightJustified(3, '0')
                + "|Lê Văn|Zung|Nam|0912345678\n";
        studentData += "#\n";
        seed(root, "lopsinhvien.txt", studentData);
        seed(root, "loptinchi.txt", "1|INT101|" + year + "|1|1|1|30|0\nN26DCCN001|6.562512|0\nN26DCCN003|-1|1\n#\n"
            "2|INT102|" + year + "|1|1|1|30|0\n#\n"
            "3|INT101|" + year + "|2|1|1|30|0\n#\n"
            "4|INT102|" + previousYear + "|1|1|1|30|0\n#\n");
        auto data = std::make_unique<DuLieuKiemThu>();
        napDuLieu(*data, root);
        MainWindow window(data->dsLop, data->dsLopTinChi, data->dsMonHoc,
                          data->phienBanDuLieu,
                          data->tenFileLopSinhVien, data->tenFileMonHoc, data->tenFileLopTinChi, undoStack, {});
        window.show();
        for (const auto id : {"dashboard", "subject", "credit_class", "student", "registration", "score", "report"}) {
            Page* page = navigate(window, id);
            auto* nav = find<QPushButton>(page, [id](auto* button) {
                return button->property("pageId").toString() == id && button->isChecked();
            });
            check(nav->height() == 46 && !nav->icon().isNull(),
                  "Every page must use the same ERP sidebar");
            check(page->findChild<QFrame*>("topbar")->height() == 50,
                  "Every page must use the same ERP topbar");
            check(table(page)->horizontalHeader()->height() == 38,
                  "Every page must use the same ERP table header");
        }
        for (auto id : {"student", "subject", "credit_class", "registration", "score", "report"})
            checkNoticeLayout(window, id);
        checkNoticeLayout(window, "student", true);
        checkNoticeLayout(window, "credit_class", true);
        checkDashboardShortcuts(window);
        checkCatalogCrud(window, QString::fromUtf8(year));
        auto* view = navigate(window, "credit_class");

        // Kết quả lọc giữ con trỏ lớp gốc cả khi chuyển trang.
        int maDau = data->dsLopTinChi.maTiepTheo;
        string errorLocLop;
        for (int i = 0; i < 18; ++i) {
            check(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root,
                      data->tenFileLopTinChi, data->phienBanDuLieu,
                      {0, "ZT101", year.toStdString(), 1, 20 + i, 1, 30}, undoStack, errorLocLop),
                  "Cannot add credit classes for pagination");
        }
        view->refresh();
        check(table(view)->rowCount() == 20, "Credit class first page did not load");
        check(table(view)->rowHeight(0) == 33 && table(view)->horizontalHeader()->height() == 38,
              "Credit class table should use the compact ERP row and header heights");
        check(view->findChild<QFrame*>("subjectSidebar")->width() == 198,
              "Credit class sidebar should use the compact ERP width");
        auto* creditNav = find<QPushButton>(view, [](auto* button) {
            return button->property("pageId").toString() == "credit_class";
        });
        check(creditNav->height() == 46 && !creditNav->icon().isNull(),
              "Credit class sidebar should show the ERP icon at the reference height");
        QApplication::processEvents();
        const QByteArray previewPath = qgetenv("QLTC_ERP_PREVIEW_PATH");
        if (!previewPath.isEmpty()) {
            if (auto* notice = view->findChild<NotificationBanner*>()) notice->hide();
            QEventLoop settle;
            QTimer::singleShot(300, &settle, &QEventLoop::quit);
            settle.exec();
            check(window.grab().save(QString::fromUtf8(previewPath)), "Cannot save ERP preview");
        }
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
        check(TimLopTinChiTheoMa(data->dsLopTinChi, maBiXoa.toInt())
              && table(view)->rowCount() == 2 && rowWithCode(view, 0, maBiXoa) >= 0,
              "Failed file write lost a credit class");

        QApplication::processEvents();
        // Nạp lại file thay thế các đối tượng lớp, rồi chuyển trang trước khi gọi refresh.
        check(NapDanhSachLopTinChi(data->dsLopTinChi, data->dsMonHoc.root,
                  data->tenFileLopTinChi, data->phienBanDuLieu, tepLopTinChi, errorLocLop),
              "Cannot reload credit class fixture");
        findButton(view, "1")->click();
        check(table(view)->rowCount() == 20, "Reload did not refresh credit class first page");
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 2 && rowWithCode(view, 0, maBiXoa) >= 0,
              "Reloaded class missing after pagination");

        QApplication::processEvents();
        for (int i = 0; i < 18; ++i) {
            check(XoaVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root,
                      data->tenFileLopTinChi, data->phienBanDuLieu, maDau + i, undoStack, errorLocLop),
                  "Cannot remove credit class fixture");
        }
        findButton(view, "1")->click();
        check(table(view)->rowCount() == 4, "Credit class table retained deleted classes after pagination");
        QApplication::processEvents();

        // Khi nhóm và niên khóa biến mất, vẫn phải giữ bộ lọc học kỳ còn hợp lệ.
        const int extraId = data->dsLopTinChi.maTiepTheo;
        check(ThemVaLuuLopTinChi(data->dsLopTinChi, data->dsMonHoc.root,
                  data->tenFileLopTinChi, data->phienBanDuLieu,
                  {0, "ZT101", "2098-2099", 2, 2, 1, 30}, undoStack, errorLocLop), "Cannot add filter fixture");
        view->refresh();
        auto* yearFilter = find<QComboBox>(view, [](auto* box) { return box->accessibleName() == "Niên khóa"; });
        auto* groupFilter = find<QComboBox>(view, [](auto* box) { return box->accessibleName() == "Nhóm"; });
        auto* termFilter = find<QComboBox>(view, [](auto* box) { return box->accessibleName() == "Học kỳ"; });
        yearFilter->setCurrentIndex(yearFilter->findData("2098-2099"));
        groupFilter->setCurrentIndex(groupFilter->findData(2));
        termFilter->setCurrentIndex(termFilter->findData(2));
        findButton(view, "Lọc")->click();
        check(table(view)->rowCount() == 1, "Year/group filter did not isolate the new class");
        dialogChoice(true);
        rowAction(view, 0, QString::number(extraId), "Xóa lớp tín chỉ");
        check(yearFilter->currentIndex() == 0 && groupFilter->currentIndex() == 0
              && termFilter->currentData().toInt() == 2 && table(view)->rowCount() == 1
              && rowWithCode(view, 0, "3") == 0, "Deleted class left stale filters or cleared a valid filter");
        termFilter->setCurrentIndex(0);
        findButton(view, "Lọc")->click();

        check(table(view)->item(0, 2) && table(view)->item(0, 2)->text() == "Lập Trình",
              "Credit class table did not display the subject name");
        const int nextTerm = rowWithCode(view, 0, "3");
        check(nextTerm >= 0 && table(view)->item(nextTerm, 3)->text() == QString::fromUtf8(year)
              && table(view)->item(nextTerm, 4)->text() == "Học kỳ 2"
              && table(view)->item(nextTerm, 5)->text() == "Nhóm 01",
              "Year, semester or group missing for a second section of the same subject");
        QPersistentModelIndex creditBeforeSubjectChange(table(view)->model()->index(0, 0));
        view = navigate(window, "subject");
        check(table(view)->rowCount() == 20, "First subject page did not load");
        auto* theoryFilter = find<QComboBox>(view, [](auto* box) { return box->accessibleName() == "Tín chỉ LT"; });
        auto* practiceFilter = find<QComboBox>(view, [](auto* box) { return box->accessibleName() == "Tín chỉ TH"; });
        for (int credits = 1; credits <= 20; ++credits)
            check(theoryFilter->findData(credits) > 0 && practiceFilter->findData(credits) > 0,
                  "Missing valid credit filter");
        check(practiceFilter->findData(0) > 0, "Missing zero practical credits");
        theoryFilter->setCurrentIndex(theoryFilter->findData(20));
        practiceFilter->setCurrentIndex(practiceFilter->findData(20));
        findButton(view, "Lọc")->click();
        check(table(view)->rowCount() == 1 && rowWithCode(view, 1, "ZT121") == 0,
              "Cannot filter subjects by maximum credits");
        theoryFilter->setCurrentIndex(0);
        practiceFilter->setCurrentIndex(0);
        findButton(view, "Lọc")->click();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 3 && table(view)->item(0, 0)->text() == "21"
              && table(view)->item(0, 1)->text() == "ZT119", "Second subject page was rendered incorrectly");
        QPersistentModelIndex subjectPageTwo(table(view)->model()->index(0, 1));
        navigate(window, "dashboard");
        view = navigate(window, "subject");
        check(subjectPageTwo.isValid() && table(view)->item(0, 1)->text() == "ZT119",
              "Returning to an unchanged subject page rebuilt the table");

        const string tepMonHocGoc = data->tenFileMonHoc;
        data->tenFileMonHoc = root.filePath("missing_directory/subjects.txt").toStdString();
        dialogChoice(true);
        rowAction(view, 1, "ZT121", "Xóa môn học");
        expectVisibleText(view, QString("Không thể mở tệp dữ liệu để ghi: ")
                              + QString::fromStdString(data->tenFileMonHoc));
        check(TimMonHoc(data->dsMonHoc.root, "ZT121") && table(view)->rowCount() == 3
              && rowWithCode(view, 1, "ZT121") >= 0 && !undoStack.top, "Failed write lost a subject or added history");
        QApplication::processEvents();
        string subjectReloadError;
        check(NapDanhSachMonHoc(data->dsMonHoc, data->dsLopTinChi, data->tenFileMonHoc,
                  data->phienBanDuLieu, tepMonHocGoc, subjectReloadError), "Cannot reload subject fixture");
        findButton(view, "1")->click();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 3 && rowWithCode(view, 1, "ZT121") >= 0,
              "Subject pagination did not refresh after reloading the tree");
        QApplication::processEvents();
        findButton(view, "1")->click();
        check(table(view)->rowCount() == 20 && table(view)->item(0, 1)->text() == "INT101",
              "Returning to the first subject page failed");
        fieldAt(view, "Tìm theo mã hoặc tên môn học...")->setText("INT102");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 1, "Subject search failed");
        findButton(view, "Thêm môn học")->click();
        findButton(view, "Lưu")->click();
        capturePreview(window, "add-subject-invalid", true);
        expectVisibleText(view, "Vui lòng nhập mã môn học.");
        expectVisibleText(view, "Vui lòng nhập tên môn học.");
        fieldAt(view, "Ví dụ: INT101")->setText("INT101");
        fieldAt(view, "Nhập tên môn học")->setText("Môn trùng");
        findButton(view, "Lưu")->click();
        expectVisibleText(view, "Mã môn học đã tồn tại.");
        fieldAt(view, "Ví dụ: INT101")->setText("INT103");
        fieldAt(view, "Nhập tên môn học")->setText("mẠng máy tính");
        findButton(view, "Lưu")->click();
        expectVisibleText(view, "Đã thêm môn học.");
        capturePreview(window, "add-subject-success", true);
        QFile subjects(root.filePath("monhoc.txt"));
        check(subjects.open(QIODevice::ReadOnly) && subjects.readAll().contains("INT103|Mạng Máy Tính|"), "New subject was not saved");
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
        check(fieldAt(view, "Nhập tên môn học")->text() == "An Toàn Thông Tin", "Existing subject name missing in edit form");
        check(find<QSpinBox>(view, [](auto* box) { return box->value() == 3; }) != nullptr, "Theory credits missing in edit form");
        find<QSpinBox>(view, [](auto* box) { return box->value() == 0; });
        fieldAt(view, "Nhập tên môn học")->setText("xÁc suất");
        findButton(view, "Lưu")->click();
        check(table(view)->item(0, 1)->text() == "INT102", "Renaming a subject did not reorder the list");
        expectVisibleText(view, "Đã cập nhật môn học.");
        subjectOrder->setCurrentIndex(2);
        check(table(view)->item(0, 1)->text() == "INT104"
              && table(view)->item(0, 2)->text() == "Xác Suất", "Reversing the subject order failed after rename");

        auto* deleteCell = table(view)->cellWidget(0, 6);
        dialogChoice(true);
        find<QPushButton>(view, [deleteCell](auto* item) {
            return deleteCell->isAncestorOf(item) && item->toolTip() == "Xóa môn học";
        })->click();
        check(table(view)->item(0, 1)->text() != "INT104", "Deleting a subject left the sorted list stale");
        expectVisibleText(view, "Đã xóa môn học.");
        auto* undoSubject = findButton(view, "Hoàn tác");
        check(undoStack.soLuong == 3, "Changing subject sort cleared history");
        undoSubject->setFocus();
        QKeyEvent ctrlZ(QEvent::KeyPress, Qt::Key_Z, Qt::ControlModifier);
        QApplication::sendEvent(undoSubject, &ctrlZ);
        check(rowWithCode(view, 1, "INT104") == 0 && undoStack.soLuong == 2, "Ctrl+Z did not restore subject");
        undoSubject->click();
        check(TimMonHoc(data->dsMonHoc.root, "INT104")->mh.TENMH == "An Toàn Thông Tin", "Undo subject edit failed");
        undoSubject->click();
        check(!TimMonHoc(data->dsMonHoc.root, "INT104") && !undoSubject->isEnabled(), "Undo subject addition failed");
        QPersistentModelIndex subjectBeforeOtherChanges(table(view)->model()->index(0, 1));

        view = navigate(window, "student");
        auto* classTable = table(view);
        dialogChoice(true);
        find<QPushButton>(view, [](auto* item) { return item->toolTip() == "Xóa lớp"; })->click();
        expectVisibleText(view, "Không thể xóa lớp đang có sinh viên.");
        QPersistentModelIndex classBeforePhoneEdit(classTable->model()->index(0, 1));
        emit classTable->cellDoubleClicked(0, 1);
        capturePreview(window, "student-detail");
        check(table(view)->rowCount() == 20, "First student detail page did not load");
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 0)->text() == "21"
              && table(view)->item(0, 1)->text() == "N26DCCN021", "Second student page was rendered incorrectly");
        auto* searchStudent = fieldAt(view, "Tìm theo mã sinh viên hoặc tên...");
        searchStudent->setText("TRẦN VĂN");
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN021",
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
        check(classBeforePhoneEdit.isValid() && classTable->item(0, 3)->text() == "21",
              "Student phone change rebuilt the class list");

        string studentError;
        check(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu, "D26CQCN01",
              {"N26DCCN022", "Lê Văn", "An", "Nam", "0901234567"}, undoStack, studentError), "Cannot add a test student");
        view->refresh();
        check(!classBeforePhoneEdit.isValid() && classTable->item(0, 3)->text() == "22",
              "Adding a student did not refresh the class size");
        check(XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien, data->phienBanDuLieu,
              "N26DCCN022", undoStack, studentError), "Cannot remove the test student");
        view->refresh();
        check(classTable->item(0, 3)->text() == "21", "Removing a student did not refresh the class size");

        searchStudent->clear();
        findButton(view, "Tìm kiếm")->click();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN021",
              "Student second page did not load before reload");
        const string tepSinhVienGoc = data->tenFileLopSinhVien;
        check(NapDanhSachLopSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu,
                  tepSinhVienGoc, studentError), "Cannot reload student fixture");
        QApplication::processEvents();
        findButton(view, "1")->click();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN021",
              "Student pagination did not refresh after reloading linked lists");
        QApplication::processEvents();
        data->tenFileLopSinhVien = root.filePath("missing_directory/students.txt").toStdString();
        dialogChoice(true);
        rowAction(view, 1, "N26DCCN021", "Xóa sinh viên");
        expectVisibleText(view, QString("Không thể mở tệp dữ liệu để ghi: ")
                              + QString::fromStdString(data->tenFileLopSinhVien));
        check(TimSinhVienTheoMa(data->dsLop, "N26DCCN021") && table(view)->rowCount() == 1
              && rowWithCode(view, 1, "N26DCCN021") >= 0, "Failed write lost a student");
        check(NapDanhSachLopSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu,
                  tepSinhVienGoc, studentError), "Cannot restore student fixture");
        view->refresh();
        QApplication::processEvents();
        findButton(view, "2")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 1)->text() == "N26DCCN021",
              "Restored student missing from the table");

        view = navigate(window, "credit_class");
        auto* underfilledYear = find<QComboBox>(view, [&](auto* box) {
            return box->findData(QString::fromUtf8(previousYear)) > 0;
        });
        auto* underfilledSemester = find<QComboBox>(view, [](auto* box) {
            return box->count() == 4 && box->accessibleName() == "Học kỳ"
                && box->itemData(3).toInt() == 3;
        });
        underfilledYear->setCurrentIndex(underfilledYear->findData(QString::fromUtf8(previousYear)));
        underfilledSemester->setCurrentIndex(1);
        bool previewSubjectFound = false;
        QTimer::singleShot(0, [&] {
            auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
            if (!dialog) return;
            capturePreview(*dialog, "cancel-underfilled");
            auto* preview = dialog->findChild<QTableWidget*>();
            previewSubjectFound = dialog->objectName() == "erpDialog" && dialog->findChild<QPushButton*>("dangerButton")
                && preview && preview->item(0, 1) && preview->item(0, 1)->text() == "INT102 – Cơ Sở Dữ Liệu";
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
        findButton(view, "Hoàn tác")->click();
        check(!underfilledClass->HUYLOP && !undoStack.top, "Undo cancellation failed");
        underfilledYear->setCurrentIndex(underfilledYear->findData(QString::fromUtf8(previousYear)));
        underfilledSemester->setCurrentIndex(1);
        dialogChoice(true);
        findButton(view, "Hủy lớp thiếu sĩ số")->click();
        view = navigate(window, "dashboard");
        check(table(view)->rowCount() == 1 && table(view)->item(0, 0)->text() == "4",
              "Dashboard did not display the cancelled class");
        view = navigate(window, "credit_class");
        underfilledYear->setCurrentIndex(0);
        underfilledSemester->setCurrentIndex(0);
        QWidget* firstCreditActions = table(view)->cellWidget(0, table(view)->columnCount() - 1);
        dialogChoice(true);
        find<QPushButton>(view, [firstCreditActions](auto* item) {
            return firstCreditActions->isAncestorOf(item) && item->toolTip() == "Xóa lớp tín chỉ";
        })->click();
        expectVisibleText(view, "Không thể xóa lớp tín chỉ đã có dữ liệu đăng ký.");
        TraCuuDangKy* mangTraCuuTruocDanhSach = data->dsLopTinChi.dsTraCuu;
        int soLuongTraCuuTruocDanhSach = data->dsLopTinChi.soLuongTraCuu;
        emit table(view)->cellDoubleClicked(0, 0);
        capturePreview(window, "credit-class-detail");
        check(table(view)->rowCount() == 2, "Credit class detail did not load");
        expectVisibleText(view, QString("Lớp tín chỉ 1 • INT101 • %1 • Học kỳ 1 • Nhóm 01").arg(QString::fromUtf8(year)));
        check(table(view)->item(0, 1)->text() == "Nguyễn Văn An" && table(view)->item(0, 2)->text() == "Đang đăng ký",
              "Credit class detail did not display the student's name and registration status");
        check(table(view)->item(1, 2)->text() == "Đã hủy", "Cancelled registration label changed");
        auto* activeStatus = table(view)->item(0, 2);
        auto* cancelledStatus = table(view)->item(1, 2);
        check(activeStatus->font().bold() && activeStatus->foreground().color() == QColor("#078232"),
              "Active registration should use green ERP status text");
        check(cancelledStatus->font().bold() && cancelledStatus->foreground().color() == QColor("#db2437"),
              "Cancelled registration should use red ERP status text");
        fieldAt(view, "Tìm theo mã sinh viên hoặc tên...")->setText("NGUYỄN");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 0)->text() == "N26DCCN001",
              "Roster name search did not return the enrolled student");
        auto* rosterSearch = fieldAt(view, "Tìm theo mã sinh viên hoặc tên...");
        rosterSearch->setText("  ZUNG  ");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 1 && table(view)->item(0, 0)->text() == "N26DCCN003"
              && table(view)->item(0, 2)->text() == "Đã hủy",
              "Roster iterator did not skip the first nonmatching registration");
        rosterSearch->setText("KHONGTONTAI");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 0, "Roster search did not clear rows when nothing matched");
        rosterSearch->clear();
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 2, "Clearing the roster search did not restore all registrations");
        check(data->dsLopTinChi.dsTraCuu == mangTraCuuTruocDanhSach
              && data->dsLopTinChi.soLuongTraCuu == soLuongTraCuuTruocDanhSach,
              "Roster modified the registration lookup array");
        view = navigate(window, "registration");
        expectVisibleText(view, "Các lớp đã đăng ký trong học kỳ");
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
        bool confirmationShowsSubject = false;
        QTimer::singleShot(0, [&confirmationShowsSubject] {
            auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
            if (dialog == nullptr) return;
            capturePreview(*dialog, "confirm-registration");
            auto* message = dialog->findChild<QLabel*>("dialogMessage");
            confirmationShowsSubject = dialog->objectName() == "erpDialog"
                && dialog->findChild<QPushButton*>("primaryButton") && message != nullptr
                && message->text() == "Đăng ký môn Lập Trình cho N26DCCN002?";
            dialog->accept();
        });
        findButton(view, "Xác nhận đăng ký")->click();
        check(confirmationShowsSubject, "Registration confirmation did not display the subject name");
        auto* registered = find<QTableWidget>(view, [](auto* item) { return item->columnCount() == 3; });
        check(registered->rowCount() == 1 && registered->item(0, 0)->text() == "INT101"
              && registered->item(0, 1)->text() == "Lập Trình", "Registered table did not display the new registration");
        expectVisibleText(view, "1 lớp đã đăng ký");
        capturePreview(window, "registration-loaded");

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
        auto* scoreCourses = find<QComboBox>(view, [](auto* item) {
            return item->findData("INT101") >= 0;
        });
        scoreSemester->setCurrentIndex(scoreSemester->findData(3));
        check(scoreCourses->count() == 0, "Score course selector retained courses from another semester");
        const auto emptyScoreLayout = controlPositions(view);
        findButton(view, "Hiển thị danh sách")->click();
        check(controlPositions(view) == emptyScoreLayout, "Empty score notice moved the controls");
        find<NotificationBanner>(view, [](auto* item) { return item->toolTip() == "Không có dữ liệu"; });
        scoreSemester->setCurrentIndex(scoreSemester->findData(1));
        check(scoreCourses->count() == 2
              && scoreCourses->itemData(0).toString() == "INT101"
              && scoreCourses->itemText(0) == "INT101 - Lập Trình"
              && scoreCourses->itemData(1).toString() == "INT102"
              && scoreCourses->itemText(1) == "INT102 - Cơ Sở Dữ Liệu",
              "Score course selector did not display the correct codes and names");
        findButton(view, "Hiển thị danh sách")->click();
        capturePreview(window, "score-loaded");
        auto* grades = table(view);
        check(grades->rowCount() == 2, "Score page did not load the saved registration");
        check(grades->item(0, 2)->text() == "Nguyễn Văn" && grades->item(0, 3)->text() == "An",
              "Score page did not load the student's name");
        auto* grade = qobject_cast<QLineEdit*>(grades->cellWidget(0, 4));
        check(grade && grade->text().toFloat() == 6.562512F, "Previously saved grade must retain its precision");
        view = navigate(window, "report");
        findButton(view, "Điểm trung bình khóa học")->click();
        capturePreview(window, "report-average");
        check(table(view)->item(0, 4) && table(view)->item(0, 4)->text() == "6.6",
              "Course average must round previously saved grades to one decimal place");

        view = navigate(window, "score");
        grade = qobject_cast<QLineEdit*>(table(view)->cellWidget(0, 4));
        check(grade && grade->text().toFloat() == 6.562512F, "Reopening the editor must preserve the saved grade");
        auto& draft = data->dsLopTinChi.banNhap;
        const auto originalGrade = grade->text().toStdString();
        int scoreVersionBefore = data->phienBanDuLieu.diem;
        grade->setText("10.5");
        findButton(view, "Lưu điểm")->click();
        check(draft.diemDangNhap[0] == originalGrade && draft.bangDiem[0]->dk.DIEM == 6.562512F
              && data->phienBanDuLieu.diem == scoreVersionBefore && !CoDiemChuaLuu(draft),
              "Invalid score must be rejected by Qt before saving");
        grade->setText(".");
        QFocusEvent invalidBlur(QEvent::FocusOut);
        QApplication::sendEvent(grade, &invalidBlur);
        check(draft.diemDangNhap[0] == originalGrade && !CoDiemChuaLuu(draft),
              "An unfinished number must not reach the backend");
        grade->clear();
        check(draft.diemDangNhap[0] == originalGrade && !CoDiemChuaLuu(draft),
              "Clearing a score while editing must wait for focus-out");
        QFocusEvent emptyBlur(QEvent::FocusOut);
        QApplication::sendEvent(grade, &emptyBlur);
        check(draft.diemDangNhap[0].empty() && CoDiemChuaLuu(draft),
              "Leaving a blank field must clear the score in the draft");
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
        check(draft.diemDangNhap[0].empty(), "Typing must not update the draft");
        QKeyEvent finishGrade(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
        QApplication::sendEvent(grade, &finishGrade);
        check(draft.diemDangNhap[0] == "8.5" && CoDiemChuaLuu(draft),
              "Pressing Enter must update the draft");
        dialogChoice(false);
        check(navigate(window, "report") == view && CoDiemChuaLuu(data->dsLopTinChi.banNhap),
              "Cancelling navigation must keep the draft open");
        dialogChoice(true);
        view = navigate(window, "report");
        check(data->dsLopTinChi.banNhap.bangDiem == nullptr, "Leaving the score page must close the draft");
        auto* reportClasses = find<QComboBox>(view, [](auto*) { return true; });
        check(reportClasses->count() == data->dsLop.n, "Report class selector has an incorrect class count");
        for (int i = 0; i < reportClasses->count(); ++i) {
            check(reportClasses->itemData(i).toString() == QString::fromStdString(data->dsLop.nodes[i].MALOP),
                  "Report class selector changed the order of classes");
        }
        findButton(view, "Bảng điểm tổng kết")->click();
        check(findButton(view, "Bảng điểm tổng kết")->isChecked()
              && !findButton(view, "Điểm trung bình khóa học")->isChecked(),
              "Report toolbar did not mark the displayed report");
        capturePreview(window, "report-summary");
        check(table(view)->item(0, 3) && table(view)->item(0, 3)->text() == "8.5", "Saved grade did not reach the report");
        findButton(view, "Điểm trung bình khóa học")->click();
        check(table(view)->item(0, 4) && table(view)->item(0, 4)->text() == "8.5", "Course average must round to one decimal place");
        QPersistentModelIndex reportResult(table(view)->model()->index(0, 4));
        view = navigate(window, "subject");
        check(subjectBeforeOtherChanges.isValid(), "Unrelated registration or grade changes refreshed the subject table");
        view = navigate(window, "report");
        check(reportResult.isValid() && table(view)->item(0, 4)->text() == "8.5",
              "Unchanged report was discarded during navigation");

        // Verify the cached report is invalidated when a borrowed student node can change or disappear.
        view = navigate(window, "student");
        check(ThemVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu,
              "D26CQCN01", {"N26DCCN022", "Lê Văn", "An", "Nam", "0901234567"}, undoStack, studentError),
              "Cannot add a student for the report refresh test");
        view = navigate(window, "report");
        check(!reportResult.isValid(), "Report was not cleared after a student was added");
        findButton(view, "Điểm trung bình khóa học")->click();
        int reportStudentRow = rowWithCode(view, 1, "N26DCCN022");
        check(reportStudentRow >= 0 && table(view)->item(reportStudentRow, 3)->text() == "An",
              "Report did not include the new student");

        view = navigate(window, "student");
        bool changedReportStudent = false;
        check(CapNhatVaLuuSinhVien(data->dsLop, data->tenFileLopSinhVien, data->phienBanDuLieu,
              "N26DCCN022", {"N26DCCN022", "Lê Văn", "Bình", "Nam", "0901234567"},
              changedReportStudent, undoStack, studentError) && changedReportStudent,
              "Cannot edit the student used by the report");
        view = navigate(window, "report");
        findButton(view, "Bảng điểm tổng kết")->click();
        reportStudentRow = rowWithCode(view, 1, "N26DCCN022");
        check(reportStudentRow >= 0 && table(view)->item(reportStudentRow, 2)->text() == "Lê Văn Bình",
              "Report did not display the updated student name");

        view = navigate(window, "student");
        check(XoaVaLuuSinhVien(data->dsLop, data->dsLopTinChi, data->tenFileLopSinhVien,
              data->phienBanDuLieu, "N26DCCN022", undoStack, studentError), "Cannot delete the student used by the report");
        view = navigate(window, "report");
        findButton(view, "Điểm trung bình khóa học")->click();
        check(rowWithCode(view, 1, "N26DCCN022") < 0 && table(view)->item(0, 4)->text() == "8.5",
              "Report retained a deleted student or changed another student's grade");

        view = navigate(window, "score");
        grade = qobject_cast<QLineEdit*>(table(view)->cellWidget(0, 4));
        check(grade && grade->text() == "8.5", "Saved grade was lost after leaving the score page");
        grade->setText("9.5");
        bool printAskedToSave = false;
        bool printedSavedGrade = false;
        bool printedMissingGrade = false;
        bool printedSubjectName = false;
        QTimer::singleShot(0, [&] {
            auto* prompt = qobject_cast<QDialog*>(QApplication::activeModalWidget());
            if (!prompt) return;
            if (prompt->windowTitle() != "Điểm chưa lưu") {
                prompt->reject();
                return;
            }
            capturePreview(*prompt, "unsaved-score");
            printAskedToSave = true;
            QTimer::singleShot(0, [&] {
                auto* report = qobject_cast<QDialog*>(QApplication::activeModalWidget());
                if (!report) return;
                capturePreview(*report, "print-scores");
                auto* rows = report->findChild<QTableWidget*>();
                printedSavedGrade = report->objectName() == "erpDialog" && rows && rows->item(0, 4) && rows->item(0, 4)->text() == "8.5";
                printedMissingGrade = rows && rows->rowCount() == 2
                    && rows->item(1, 1) && rows->item(1, 1)->text() == "N26DCCN002"
                    && rows->item(1, 4) && rows->item(1, 4)->text() == "Chưa có điểm";
                for (auto* title : report->findChildren<QLabel*>()) {
                    if (title->text() == "Bảng điểm môn học – Lập Trình") printedSubjectName = true;
                }
                report->accept();
            });
            prompt->done(2);
        });
        findButton(view, "In bảng điểm")->click();
        check(printAskedToSave && printedSavedGrade, "Printing must prompt and use the saved grade after discard");
        check(printedSubjectName, "Printed report did not display the subject name");
        check(printedMissingGrade, "Printed report did not display the ungraded student");

        grade = qobject_cast<QLineEdit*>(table(view)->cellWidget(0, 4));
        check(grade && grade->text() == "8.5", "Discarding a draft must restore the saved grade");
        grade->setText("9.5");
        check(data->dsLopTinChi.banNhap.diemDangNhap[0] == "8.5",
              "Typing a new score must wait for commit");
        findButton(view, "Lưu điểm")->click();
        check(data->dsLopTinChi.banNhap.bangDiem[0]->dk.DIEM == 9.5F
              && !CoDiemChuaLuu(data->dsLopTinChi.banNhap),
              "Saving must collect a pending score before writing");
        grade->setText("8.5");
        dialogChoice(false);
        check(!window.close() && CoDiemChuaLuu(data->dsLopTinChi.banNhap), "Cancelling exit must keep the draft");
        QTimer::singleShot(0, [] {
            if (auto* prompt = qobject_cast<QDialog*>(QApplication::activeModalWidget())) prompt->done(2);
        });
        check(window.close() && data->dsLopTinChi.banNhap.bangDiem == nullptr,
              "Discarding the draft must allow exit and close the draft");
        check(!undoStack.top && undoStack.soLuong == 0, "Closing the window must clear undo history");
        return 0;
    } catch (const std::exception& error) {
        GiaiPhongStackUndo(undoStack);
        qCritical("%s", error.what());
        return 1;
    }
}

