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
        auto* view = navigate(window, "credit_class");
        check(table(view)->item(0, 2) && table(view)->item(0, 2)->text() == "Lập trình",
              "Credit class table did not display the subject name");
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
        findButton(view, "1")->click();
        check(table(view)->rowCount() == 12 && table(view)->item(0, 1)->text() == "INT101",
              "Returning to the first subject page failed");
        fieldAt(view, "Tìm theo mã hoặc tên môn học...")->setText("INT102");
        findButton(view, "Tìm kiếm")->click();
        check(table(view)->rowCount() == 1, "Subject search failed");
        findButton(view, "Thêm môn học")->click();
        fieldAt(view, "Ví dụ: INT101")->setText("INT103");
        fieldAt(view, "Nhập tên môn học")->setText("Mạng máy tính");
        findButton(view, "Lưu")->click();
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
        fieldAt(view, "Nhập tên môn học")->setText("Xác suất");
        findButton(view, "Lưu")->click();
        check(table(view)->item(0, 1)->text() == "INT102", "Renaming a subject did not reorder the list");
        subjectOrder->setCurrentIndex(2);
        check(table(view)->item(0, 1)->text() == "INT104", "Reversing the subject order failed after rename");

        auto* deleteCell = table(view)->cellWidget(0, 6);
        dialogChoice(true);
        find<QPushButton>(view, [deleteCell](auto* item) {
            return deleteCell->isAncestorOf(item) && item->toolTip() == "Xóa môn học";
        })->click();
        check(table(view)->item(0, 1)->text() != "INT104", "Deleting a subject left the sorted list stale");
        QPersistentModelIndex subjectBeforeOtherChanges(table(view)->model()->index(0, 1));

        view = navigate(window, "student");
        auto* classTable = table(view);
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

        view = navigate(window, "credit_class");
        emit table(view)->cellDoubleClicked(0, 0);
        check(table(view)->rowCount() == 2, "Credit class detail did not load");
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
                report->accept();
            });
            prompt->done(2);
        });
        findButton(view, "In bảng điểm")->click();
        check(printAskedToSave && printedSavedGrade, "Printing must prompt and use the saved grade after discard");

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

