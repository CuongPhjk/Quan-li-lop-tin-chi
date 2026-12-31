#include "CatalogPages.h"
#include "PageStyles.h"

#include <functional>
#include <utility>

using UiText::q;
using UiText::n;

namespace {
int selectedOrder(const QComboBox* combo) {
    int order = combo->currentIndex();
    if (order == THU_TU_TANG_DAN || order == THU_TU_GIAM_DAN) return order;
    return THU_TU_MAC_DINH;
}
QLineEdit* searchInput(const QString& hint) {
    QLineEdit* input = new QLineEdit;
    input->setObjectName("subjectSearchInput");
    input->setProperty("invalid", false);
    input->setPlaceholderText(hint);
    input->setClearButtonEnabled(true);
    applyTextValidator(input);
    return input;
}
QPushButton* addButton(const QString& caption) {
    QPushButton* result = button(caption, "primaryButton");
    result->setIcon(QIcon(iconPixmap("plus.svg", "#ffffff", 21)));
    result->setIconSize({21, 21});
    return result;
}
QWidget* rowActions(QWidget* parent, const QString& editText, const QString& deleteText, int margin, int spacing,
                    const std::function<void()>& edit, const std::function<void()>& remove) {
    QWidget* widget = new QWidget;
    QHBoxLayout* layout = new QHBoxLayout(widget);
    layout->setContentsMargins(margin, 2, margin, 2);
    layout->setSpacing(spacing);
    layout->addStretch();
    QPushButton* change = button({}, "tableActionButton");
    QPushButton* drop = button({}, "tableActionButton");
    change->setToolTip(editText);
    drop->setToolTip(deleteText);
    change->setIcon(QIcon(iconPixmap("edit.svg", "#0756db", 19)));
    drop->setIcon(QIcon(iconPixmap("delete.svg", "#ef233c", 19)));
    for (QPushButton* action : {change, drop}) {
        action->setFixedSize(28, 28);
        action->setIconSize({19, 19});
        layout->addWidget(action);
    }
    QObject::connect(change, &QPushButton::clicked, parent, edit);
    QObject::connect(drop, &QPushButton::clicked, parent, remove);
    layout->addStretch();
    return widget;
}
template<class Add>
void fillOptions(QComboBox* combo, QVariant& applied, const QString& prefix, Add addOptions) {
    const QVariant selected = combo->currentData();
    const QSignalBlocker guard(combo);
    combo->clear();
    combo->addItem(prefix + ": Tất cả");
    addOptions(*combo);
    combo->setCurrentIndex(qMax(0, combo->findData(selected)));
    if (applied.isValid() && combo->findData(applied) < 0) applied.clear();
}
class CreditClassTable : public Table {
public:
    CreditClassTable()
        : Table({"Mã LTC", "Mã MH", "Tên môn học", "Niên khóa", "Học kỳ", "Nhóm",
                 "Tối thiểu", "Tối đa", "Trạng thái", "Thao tác"}, "Chưa có dữ liệu") {
        setObjectName("creditClassTable");
        horizontalHeaderItem(2)->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        horizontalHeader()->setMinimumSectionSize(48);
        for (int col = 0; col < columnCount(); ++col) {
            if (col != 2) horizontalHeader()->setSectionResizeMode(col, QHeaderView::Fixed);
        }
        horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    }
protected:
    void resizeEvent(QResizeEvent* event) override {
        Table::resizeEvent(event);
        const int preferred[] = {90, 96, 0, 120, 100, 99, 100, 90, 120, 113};
        const int minimum[] = {62, 80, 0, 97, 88, 88, 76, 61, 92, 78};
        for (int col = 0; col < columnCount(); ++col) {
            if (col == 2) continue;
            int width = qMax(minimum[col], preferred[col] * viewport()->width() / 1310);
            if (columnWidth(col) != width) setColumnWidth(col, width);
        }
    }
};

void pagination(QWidget* parent, QHBoxLayout* layout, int page, int count, std::function<void(int)> select) {
    while (QLayoutItem* item = layout->takeAt(0)) {
        item->widget()->hide();
        item->widget()->deleteLater();
        delete item;
    }
    auto add = [&](const QString& caption, int target, bool enabled, bool checkable = false) {
        QPushButton* control = button(caption, "pageButton");
        control->setEnabled(enabled);
        control->setCheckable(checkable);
        control->setChecked(checkable && target == page);
        QObject::connect(control, &QPushButton::clicked, parent, [select, target] { select(target); });
        layout->addWidget(control);
    };
    add("‹", page - 1, page > 1);
    const int first = qMax(1, qMin(page - 3, count - 6));
    for (int i = first; i <= qMin(count, first + 6); ++i) add(n(i), i, true, true);
    add("›", page + 1, page < count);
}
}

CatalogPage::CatalogPage(PhienBanDuLieu& versions, Kind kind, DS_LOP& dsLop, DS_LTC& dsLTC,
    DS_MON_HOC& dsMonHoc, string& tenFileLopSinhVien,
    string& tenFileMonHoc, string& tenFileLopTinChi, StackUndo& undoStack)
    : Page(versions, kind == Subject ? Subjects : kind == Student ? ClassList | Students : Subjects | CreditClasses),
      kind_(kind), dsLop_(dsLop),
      dsLTC_(dsLTC),
      dsMonHoc_(dsMonHoc),
      tenFileLopSinhVien_(tenFileLopSinhVien),
      tenFileMonHoc_(tenFileMonHoc),
      tenFileLopTinChi_(tenFileLopTinChi),
      phienBan_(versions), undoStack_(undoStack) {
    undoButton_ = button("Hoàn tác", "undoButton", "undo.svg", "#0754d4");
    undoButton_->setToolTip("Hoàn tác thao tác gần nhất (Ctrl+Z)");
    topBar->addWidget(undoButton_);
    connect(undoButton_, &QPushButton::clicked, this, &CatalogPage::undo);
    if (kind != Subject) stack_ = new QStackedWidget;
    QWidget* listView = new QWidget;
    buildList(listView);
    if (!stack_) body->addWidget(listView, 1);
    else {
        stack_->addWidget(listView);
        QWidget* detailView = new QWidget;
        buildDetail(detailView);
        stack_->addWidget(detailView);
        connect(stack_, &QStackedWidget::currentChanged, this, [this](int index) {
            GiaiPhongStackUndo(undoStack_);
            undoButton_->setEnabled(false);
            undoButton_->setVisible(kind_ != CreditClass || index == 0);
            notice_->hide();
            detailNotice_->hide();
        });
        body->addWidget(stack_, 1);
    }
    refresh();
}

CatalogPage::~CatalogPage() {
    GiaiPhongMang(subjectRows_, subjectCount_);
    GiaiPhongMang(creditRows_, creditCount_);
    GiaiPhongMang(classRows_, classCount_);
    GiaiPhongMang(studentRows_, studentCount_);
}

void CatalogPage::buildList(QWidget* view) {
    const bool credit = kind_ == CreditClass;
    QVBoxLayout* layout = column(view, 0, 0, 8);
    QFrame* filters = card("toolbar");
    QHBoxLayout* controls = toolbar(filters);
    search_ = searchInput(kind_ == Subject ? "Tìm theo mã hoặc tên môn học..."
        : kind_ == CreditClass ? "Tìm mã lớp, mã hoặc tên môn..." : "Tìm theo mã lớp hoặc tên lớp...");
    search_->setMinimumWidth(credit ? 138 : 160);
    search_->addAction(QIcon(iconPixmap("search.svg", "#435570", 18)), QLineEdit::LeadingPosition);
    controls->addWidget(search_, 2);
    QPushButton* searchButton = button("Tìm kiếm", "primaryButton");
    controls->addWidget(searchButton);
    auto submit = [this] {
        const QString query = search_->text().trimmed();
        if (query.isEmpty()) {
            setInvalid(search_, true);
            searchError_.start(3000);
            search_->setFocus();
            return;
        }
        submitted_ = query;
        for (QVariant& filter : filters_) filter.clear();
        setInvalid(search_, false);
        rebuild(false, true);
    };
    searchError_.setSingleShot(true);
    connect(&searchError_, &QTimer::timeout, this, [this] { setInvalid(search_, false); });
    connect(search_, &QLineEdit::textChanged, this, [this](const QString& text) {
        searchError_.stop();
        setInvalid(search_, false);
        if (text.isEmpty() && !submitted_.isEmpty() && filterCount_ == 0) {
            submitted_.clear();
            rebuild(false, true);
        }
    });
    connect(searchButton, &QPushButton::clicked, this, submit);
    if (kind_ == Student) connect(search_, &QLineEdit::returnPressed, this, submit);

    if (kind_ != Student) {
        const QString subjectFilters[] = {"Tín chỉ LT", "Tín chỉ TH"};
        const QString classFilters[] = {"Niên khóa", "Nhóm", "Học kỳ"};
        const QString* labels = kind_ == Subject ? subjectFilters : classFilters;
        filterCount_ = kind_ == Subject ? 2 : 3;
        for (int i = 0; i < filterCount_; ++i) {
            QComboBox* combo = new QComboBox;
            combo->addItem(labels[i] + ": Tất cả");
            if (kind_ == Subject) {
                for (int value = i == 0 ? 1 : 0; value <= 20; ++value)
                    combo->addItem(labels[i] + ": " + n(value), value);
            }
            if (credit && i == 2) {
                for (int value = 1; value <= 3; ++value) combo->addItem("Học kỳ: " + n(value), value);
            }
            filterBoxes_[i] = combo;
            combo->setAccessibleName(labels[i]);
            combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
            const int creditWidths[] = {175, 148, 154};
            combo->setMinimumWidth(credit ? creditWidths[i] : 174);
            controls->addWidget(combo, 1);
        }
        QPushButton* apply = button("Lọc", "primaryButton");
        controls->addWidget(apply, 0, Qt::AlignBottom);
        connect(apply, &QPushButton::clicked, this, [this] {
            submitted_ = search_->text().trimmed();
            for (int i = 0; i < filterCount_; ++i) filters_[i] = filterBoxes_[i]->currentData();
            setInvalid(search_, false);
            rebuild(false, true);
        });
    }
    layout->addWidget(filters);
    if (kind_ != CreditClass) {
        notice_ = new NotificationBanner;
        layout->addWidget(notice_);
    }
    QFrame* panel = card("listPanel");
    QVBoxLayout* listing = column(panel, 0, 0, 6);
    QHBoxLayout* heading = new QHBoxLayout;
    const QString headingText = kind_ == Subject ? "Danh sách môn học"
        : kind_ == CreditClass ? "Danh sách lớp tín chỉ" : "Danh sách lớp";
    heading->addWidget(label(headingText, "pageTitle"));
    if (credit) notice_ = new NotificationBanner(heading);
    else heading->addStretch();
    if (kind_ == Subject) {
        sort_ = new QComboBox;
        sort_->setAccessibleName("Thứ tự");
        sort_->addItems({"Mã môn A → Z", "Tên môn A → Z", "Tên môn Z → A"});
        heading->addWidget(sort_);
        connect(sort_, &QComboBox::currentIndexChanged, this, [this] { rebuild(false, true); });
        QPushButton* add = addButton("Thêm môn học");
        heading->addWidget(add);
        connect(add, &QPushButton::clicked, this, &CatalogPage::openAdd);
        table_ = new Table({"STT", "Mã môn học", "Tên môn học", "TC lý thuyết", "TC thực hành", "Tổng TC", "Thao tác"}, "Chưa có dữ liệu");
        for (QPoint pair : {QPoint(0, 62), QPoint(1, 112), QPoint(3, 112),
                           QPoint(4, 114), QPoint(5, 88), QPoint(6, 100)}) {
            table_->fixedColumn(pair.x(), pair.y());
        }
        table_->horizontalHeaderItem(3)->setToolTip("Tín chỉ lý thuyết");
        table_->horizontalHeaderItem(4)->setToolTip("Tín chỉ thực hành");
        table_->horizontalHeaderItem(5)->setToolTip("Tổng số tín chỉ");
    } else if (kind_ == CreditClass) {
        QPushButton* cancel = button("Hủy lớp thiếu sĩ số", "secondaryButton");
        QPushButton* add = addButton("Mở lớp tín chỉ");
        heading->addWidget(cancel);
        heading->addWidget(add);
        connect(cancel, &QPushButton::clicked, this, &CatalogPage::cancelUnderfilled);
        connect(add, &QPushButton::clicked, this, &CatalogPage::openAdd);
        table_ = new CreditClassTable;
    } else {
        QPushButton* add = addButton("Thêm lớp");
        heading->addWidget(add);
        connect(add, &QPushButton::clicked, this, &CatalogPage::openAdd);
        table_ = new Table({"STT", "Mã lớp", "Tên lớp", "Số sinh viên", "Thao tác"}, "Chưa có dữ liệu");
        for (QPoint pair : {QPoint(0,65), QPoint(1,160), QPoint(3,140), QPoint(4,135)})
            table_->fixedColumn(pair.x(), pair.y());
    }
    layout->insertLayout(0, heading);
    table_->setFocusPolicy(Qt::NoFocus);
    table_->setMinimumHeight(280);
    listing->addWidget(table_, 1);
    connect(table_, &QTableWidget::cellDoubleClicked, this, [this](int row, int col) {
        if (kind_ == Student && table_->item(row, 1)) openDetail(table_->item(row, 1)->text());
        if (kind_ == CreditClass && col != table_->columnCount() - 1 && table_->item(row, 0)) openDetail(table_->item(row, 0)->text());
    });
    if (kind_ == Student) table_->setToolTip("Nhấp đúp vào một lớp để xem danh sách sinh viên.");
    QHBoxLayout* footer = new QHBoxLayout;
    range_ = label({}, "rangeLabel");
    footer->addWidget(range_);
    footer->addStretch();
    pager_ = new QHBoxLayout;
    pager_->setSpacing(5);
    footer->addLayout(pager_);
    listing->addLayout(footer);
    layout->addWidget(panel, 1);
}

void CatalogPage::buildDetail(QWidget* view) {
    QVBoxLayout* layout = column(view, 0, 0, 8);
    QHBoxLayout* heading = new QHBoxLayout;
    QVBoxLayout* titles = new QVBoxLayout;
    titles->setSpacing(3);
    detailTitle_ = label(kind_ == Student ? "Danh sách sinh viên" : "Danh sách sinh viên đăng ký", "pageTitle");
    detailTitle_->setWordWrap(true);
    detailSubtitle_ = label({}, "rangeLabel");
    detailSubtitle_->setWordWrap(true);
    titles->addWidget(detailTitle_);
    titles->addWidget(detailSubtitle_);
    heading->addLayout(titles, 1);
    if (kind_ == Student) {
        QPushButton* add = addButton("Thêm sinh viên");
        add->setIconSize({16, 16});
        heading->addWidget(add, 0, Qt::AlignTop);
        connect(add, &QPushButton::clicked, this, [this] { openForm(Person); });
    }
    if (kind_ == CreditClass) detailNotice_ = new NotificationBanner(heading);
    layout->addLayout(heading);
    if (kind_ == Student) {
        detailNotice_ = new NotificationBanner;
        layout->addWidget(detailNotice_);
    }

    QFrame* filters = card("toolbar");
    QHBoxLayout* searchRow = toolbar(filters, 10);
    QPushButton* back = button(kind_ == Student ? "Quay lại danh sách lớp" : "Quay lại danh sách lớp tín chỉ", "secondaryButton");
    connect(back, &QPushButton::clicked, this, [this] {
        stack_->setCurrentIndex(0);
        if (kind_ == Student) editor->closePanel(true);
        detailCode_.clear();
        refresh();
    });
    searchRow->addWidget(back);
    detailSearch_ = searchInput("Tìm theo mã sinh viên hoặc tên...");
    searchRow->addWidget(detailSearch_, 1);
    QPushButton* find = button("Tìm kiếm", "primaryButton", "search.svg");
    searchRow->addWidget(find);
    connect(find, &QPushButton::clicked, this, [this] {
        detailSubmitted_ = detailSearch_->text().trimmed();
        rebuild(true, true);
    });
    if (kind_ == Student) {
        searchRow->addWidget(label("Thứ tự", "filterLabel"));
        detailSort_ = new QComboBox;
        detailSort_->addItems({"Tên A → Z", "Mã SV A → Z", "Mã SV Z → A"});
        detailSort_->setMinimumContentsLength(16);
        searchRow->addWidget(detailSort_);
        connect(detailSort_, &QComboBox::currentIndexChanged, this, [this] { rebuild(true, true); });
        detailTable_ = new Table({"STT", "Mã sinh viên", "Họ", "Tên", "Giới tính", "Số điện thoại", "Thao tác"});
        detailTable_->setMinimumHeight(280);
        detailTable_->setFocusPolicy(Qt::NoFocus);
        for (QPoint pair : {QPoint(0,58), QPoint(1,145), QPoint(3,100), QPoint(4,95), QPoint(5,145), QPoint(6,125)})
            detailTable_->fixedColumn(pair.x(), pair.y());
    } else {
        detailTable_ = new Table({"Mã sinh viên", "Họ tên", "Trạng thái"});
        detailTable_->fixedColumn(0, 160);
        detailTable_->fixedColumn(2, 160);
    }
    layout->addWidget(filters);
    layout->addWidget(detailTable_, 1);
    QHBoxLayout* footer = new QHBoxLayout;
    detailRange_ = label(kind_ == Student ? "Hiển thị 0 sinh viên" : "", "rangeLabel");
    footer->addWidget(detailRange_);
    footer->addStretch();
    if (kind_ == Student) {
        detailPager_ = new QHBoxLayout;
        detailPager_->setSpacing(5);
        footer->addLayout(detailPager_);
    }
    layout->addLayout(footer);
}

void CatalogPage::keyPressEvent(QKeyEvent* event) {
    QWidget* focus = QApplication::focusWidget();
    if (event->matches(QKeySequence::Undo) && undoButton_->isEnabled()
        && !qobject_cast<QLineEdit*>(focus) && !qobject_cast<QAbstractSpinBox*>(focus)) {
        if (!event->isAutoRepeat()) undo();
        event->accept();
        return;
    }
    Page::keyPressEvent(event);
}

void CatalogPage::undo() {
    if (!undoStack_.top) return;
    const bool student = kind_ == Student && stack_->currentIndex() == 1;
    string error;
    bool ok;
    if (kind_ == Subject) {
        ok = HoanTacMonHoc(undoStack_, dsMonHoc_, dsLTC_, tenFileMonHoc_, phienBan_, error);
    } else if (student) {
        ok = HoanTacSinhVien(undoStack_, dsLop_, dsLTC_, detailCode_.toStdString(),
                              tenFileLopSinhVien_, phienBan_, error);
    } else if (kind_ == Student) {
        ok = HoanTacLop(undoStack_, dsLop_, tenFileLopSinhVien_, phienBan_, error);
    } else if (undoStack_.top->duLieu.loai == HUY_LOP) {
        ok = HoanTacHuyLop(undoStack_, dsLTC_, tenFileLopTinChi_, phienBan_, error);
    } else {
        ok = HoanTacLopTinChi(undoStack_, dsLTC_, dsMonHoc_.root, tenFileLopTinChi_, phienBan_, error);
    }
    if (ok) editor->closePanel(true);
    refresh();
    auto* notice = student ? detailNotice_ : notice_;
    if (ok) notice->message("Đã hoàn tác.", NoticeKind::Success);
    else notice->message(q(error));
}

void CatalogPage::refresh() {
    if (kind_ == CreditClass && stack_->currentIndex() != 0) {
        stack_->setCurrentIndex(0);
        detailCode_.clear();
    }
    undoButton_->setEnabled(undoStack_.top != nullptr);
    if (!needsRefresh()) return;
    if (kind_ == Student) {
        if (needsRefresh(ClassList)) rebuild(false, false);
        if (stack_->currentIndex() == 1 && needsRefresh(Students)) rebuild(true, false);
        markRefreshed();
        return;
    }
    if (kind_ == CreditClass) {
        fillOptions(filterBoxes_[0], filters_[0], "Niên khóa", [this](QComboBox& box) {
            int yearCount = 0;
            string* years = LayNienKhoa(dsLTC_, yearCount);
            for (int i = 0; i < yearCount; ++i) box.addItem("Niên khóa: " + q(years[i]), q(years[i]));
            GiaiPhongMang(years, yearCount);
        });
        fillOptions(filterBoxes_[1], filters_[1], "Nhóm", [this](QComboBox& box) {
            int groupCount = 0;
            int* groups = LayNhom(dsLTC_, groupCount);
            for (int i = 0; i < groupCount; ++i) box.addItem("Nhóm: " + soNhom(groups[i]), groups[i]);
            GiaiPhongMang(groups, groupCount);
        });
    }
    rebuild(false, false);
    markRefreshed();
}

void CatalogPage::rebuild(bool detail, bool resetPage) {
    if (detail && kind_ == CreditClass) {
        renderRegistrations();
        return;
    }
    int& page = detail ? detailPage_ : page_;
    if (resetPage) page = 1;

    if (detail && kind_ == Student) {
        GiaiPhongMang(studentRows_, studentCount_);
        studentRows_ = LocSinhVien(dsLop_, detailCode_.toStdString(), detailSubmitted_.toStdString(),
                              selectedOrder(detailSort_), studentCount_);
    } else if (kind_ == Subject) {
        const QVariant& theory = filters_[0];
        const QVariant& practice = filters_[1];
        GiaiPhongMang(subjectRows_, subjectCount_);
        subjectRows_ = LocMonHoc(dsMonHoc_, subjectCount_, submitted_.toStdString(), theory.isValid() ? theory.toInt() : -1,
                  practice.isValid() ? practice.toInt() : -1, selectedOrder(sort_));
    } else if (kind_ == CreditClass) {
        GiaiPhongMang(creditRows_, creditCount_);
        creditRows_ = LocLopTinChi(dsLTC_, dsMonHoc_.root, submitted_.toStdString(), filters_[0].toString().toStdString(),
                             filters_[1].toInt(), filters_[2].toInt(), creditCount_);
    } else {
        GiaiPhongMang(classRows_, classCount_);
        classRows_ = LocLop(dsLop_, classCount_, submitted_.toStdString());
    }
    render(detail);
}

int CatalogPage::resultCount(Entity entity) const {
    switch (entity) {
    case Course: return subjectCount_;
    case Class: return classCount_;
    case Section: return creditCount_;
    case Person: return studentCount_;
    }
    return 0;
}

QString CatalogPage::entityName(Entity entity) const {
    switch (entity) {
    case Course: return "môn học";
    case Class: return "lớp";
    case Section: return "lớp tín chỉ";
    case Person: return "sinh viên";
    }
    return {};
}

int CatalogPage::appendRecord(Table& table, Entity entity, int index) const {
    switch (entity) {
    case Course: {
        const Monhoc& item = subjectRows_[index]->mh;
        return table.addRow({n(index + 1), q(item.MAMH), q(item.TENMH), n(item.STCLT),
                             n(item.STCTH), n(item.tongTinChi())}, {2});
    }
    case Class: {
        const Lop& item = classRows_[index];
        return table.addRow({n(index + 1), q(item.MALOP), q(item.TENLOP), n(item.soSinhVien)}, {2});
    }
    case Section: {
        const Loptinchi& item = *creditRows_[index];
        const QString tenMon = q(LayTenMonHoc(dsMonHoc_.root, item.MAMH));
        const int row = table.addRow({n(item.MALOPTC), q(item.MAMH), tenMon, q(item.NIENKHOA),
            "Học kỳ " + n(item.HOCKY), "Nhóm " + soNhom(item.NHOM), n(item.SOSVMIN), n(item.SOSVMAX)}, {2});
        table.item(row, 2)->setToolTip(tenMon);
        table.setStatus(row, 8, item.HUYLOP ? "Đã hủy" : "Đang mở", !item.HUYLOP);
        return row;
    }
    case Person: {
        const Sinhvien& item = studentRows_[index]->sv;
        return table.addRow({n(index + 1), q(item.MASV), q(item.HO), q(item.TEN), q(item.PHAI), q(item.SODT)}, {2});
    }
    }
    Q_UNREACHABLE();
}

bool CatalogPage::renderRegistrations() {
    NotificationBanner* notice = stack_->currentIndex() == 0 ? notice_ : detailNotice_;
    std::string error, maSV, hoTen, trangThai;
    std::string tuKhoa = detailSubmitted_.toStdString();
    int tongSo;
    bool lopDaHuy, conHieuLuc;
    PTRDK node = BatDauDanhSachDangKy(dsLTC_, detailCode_.toInt(), tuKhoa,
                                      tongSo, lopDaHuy, error);
    if (!error.empty()) {
        notice->message(q(error));
        return false;
    }

    detailTable_->clearRows();
    while (LayDongDangKyTiepTheo(dsLop_, node, tuKhoa, lopDaHuy,
                                 maSV, hoTen, trangThai, conHieuLuc, error)) {
        const QString status = q(trangThai);
        int row = detailTable_->addRow({q(maSV), q(hoTen)}, {1});
        detailTable_->setStatus(row, 2, status, conHieuLuc);
    }
    if (!error.empty()) {
        detailTable_->clearRows();
        detailTable_->finishRows();
        detailRange_->setText(QString("Hiển thị 0 / %1 sinh viên").arg(tongSo));
        notice->message(q(error));
        return false;
    }
    detailTable_->finishRows();
    detailRange_->setText(QString("Hiển thị %1 / %2 sinh viên").arg(detailTable_->rowCount()).arg(tongSo));
    return true;
}

void CatalogPage::render(bool detail) {
    Table* table = detail ? detailTable_ : table_;
    QLabel* range = detail ? detailRange_ : range_;
    table->clearRows();
    const Entity entity = detail ? Person : kind_ == Subject ? Course : kind_ == CreditClass ? Section : Class;
    const int pageSize = 20;
    int& page = detail ? detailPage_ : page_;
    const int count = resultCount(entity);
    const int pageCount = qMax(1, (count + pageSize - 1) / pageSize);
    page = qMin(page, pageCount);
    const int start = (page - 1) * pageSize;
    const int end = qMin(count, start + pageSize);
    const QString itemName = entityName(entity);
    for (int i = start; i < end; ++i) {
        const int row = appendRecord(*table, entity, i);
        const QString id = table->item(row, entity == Section ? 0 : 1)->text();
        table->setCellWidget(row, table->columnCount() - 1, rowActions(this,
            "Cập nhật " + itemName, "Xóa " + itemName, kind_ == Student ? 7 : kind_ == Subject ? 8 : 5,
            kind_ == Student ? 8 : kind_ == Subject ? 9 : 7,
            [this, entity, id] { openForm(entity, id); },
            [this, entity, id] { deleteRecord(entity, id); }));
    }
    table->finishRows();
    if (entity == Section && count) {
        range->setText(QString("Hiển thị %1–%2 / %3 lớp").arg(start + 1).arg(end).arg(count));
    } else {
        range->setText(count ? QString("Hiển thị %1 – %2 của %3 %4").arg(start + 1).arg(end).arg(count).arg(itemName)
            : QString("Hiển thị 0 %1").arg(itemName));
    }
    pagination(this, detail ? detailPager_ : pager_, page, pageCount, [this, detail](int current) {
        int& selected = detail ? detailPage_ : page_;
        if (selected == current) return;
        selected = current;
        if (kind_ == Student ? needsRefresh(detail ? Students : ClassList) : needsRefresh()) {
            refresh();
            return;
        }
        render(detail);
    });
}

void CatalogPage::openDetail(const QString& code) {
    const QString previousCode = detailCode_;
    detailCode_ = code;
    detailSubmitted_.clear();
    detailSearch_->clear();
    if (kind_ == Student) {
        Lop* lop = TimLop(dsLop_, code.toStdString());
        if (lop == nullptr) { detailCode_ = previousCode; return; }
        editor->closePanel(true);
        detailTitle_->setText("Sinh viên lớp " + code);
        detailSubtitle_->setText(q(lop->TENLOP));
        QSignalBlocker blocker(detailSort_);
        detailSort_->setCurrentIndex(0);
        rebuild(true, true);
    } else {
        Loptinchi* lop = TimLopTinChiTheoMa(dsLTC_, code.toInt());
        if (lop == nullptr) { detailCode_ = previousCode; return; }
        if (!renderRegistrations()) { detailCode_ = previousCode; return; }
        notice_->hide();
        detailSubtitle_->setText(QString("Lớp tín chỉ %1 • %2 • %3 • Học kỳ %4 • Nhóm %5")
                                 .arg(code, q(lop->MAMH), q(lop->NIENKHOA)).arg(lop->HOCKY).arg(soNhom(lop->NHOM)));
    }
    stack_->setCurrentIndex(1);
}

void CatalogPage::openAdd() {
    if (stack_ && stack_->currentIndex() != 0) {
        stack_->setCurrentIndex(0);
        detailCode_.clear();
    }
    openForm(kind_ == Subject ? Course : kind_ == CreditClass ? Section : Class);
}

void CatalogPage::deleteRecord(Entity entity, const QString& id) {
    const QString name = entityName(entity);
    if (confirm(this, "Xóa " + name, QString("Bạn có chắc muốn xóa %1 %2?").arg(name, id), true, "Xóa") != QDialog::Accepted)
        return;
    std::string error;
    bool ok = false;
    switch (entity) {
    case Course: ok = XoaVaLuuMonHoc(dsMonHoc_, tenFileMonHoc_, phienBan_, id.toStdString(), undoStack_, error); break;
    case Section: ok = XoaVaLuuLopTinChi(dsLTC_, dsMonHoc_.root, tenFileLopTinChi_, phienBan_, id.toInt(), undoStack_, error); break;
    case Class: ok = XoaVaLuuLop(dsLop_, tenFileLopSinhVien_, phienBan_, id.toStdString(), undoStack_, error); break;
    case Person: ok = XoaVaLuuSinhVien(dsLop_, dsLTC_, tenFileLopSinhVien_, phienBan_, id.toStdString(), undoStack_, error); break;
    }
    NotificationBanner* notice = entity == Person ? detailNotice_ : notice_;
    if (!ok) {
        refresh();
        notice->message(q(error));
        return;
    }
    notice->message("Đã xóa " + name + ".", NoticeKind::Success);
    refresh();
}

void CatalogPage::cancelUnderfilled() {
    const QString year = filterBoxes_[0]->currentData().toString();
    const int semester = filterBoxes_[2]->currentData().toInt();
    if (year.isEmpty() || semester <= 0) {
        const QString prompt = year.isEmpty()
            ? (semester <= 0 ? "Chọn niên khóa và học kỳ." : "Chọn niên khóa.")
            : "Chọn học kỳ.";
        notice_->message(prompt, NoticeKind::Warning);
        return;
    }
    int rowCount = 0;
    Loptinchi** rows = LayLopThieuSiSo(dsLTC_, year.toStdString(), semester, rowCount);
    if (rowCount == 0) {
        GiaiPhongMang(rows, rowCount);
        notice_->message("Không có lớp thiếu sĩ số trong học kỳ đã chọn.", NoticeKind::Info);
        return;
    }
    Table* table = new Table({"Mã lớp", "Môn học", "Nhóm", "Đã đăng ký", "Tối thiểu"});
    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    int soLop = rowCount;
    for (int i = 0; i < rowCount; ++i) {
        const Loptinchi& item = *rows[i];
        const QString code = q(item.MAMH);
        treeMH monHoc = TimMonHoc(dsMonHoc_.root, ChuanHoaMa(item.MAMH));
        const QString name = monHoc != nullptr ? q(monHoc->mh.TENMH) : QString();
        table->addRow({n(item.MALOPTC), name.isEmpty() ? code : code + " – " + name,
                       "Nhóm " + soNhom(item.NHOM), n(item.soDangKyHieuLuc), n(item.SOSVMIN)});
    }
    table->finishRows();
    if (confirm(this, "Hủy lớp tín chỉ thiếu sĩ số",
                QString("Niên khóa %1, học kỳ %2 có %3 lớp thiếu sĩ số.").arg(year).arg(semester).arg(soLop),
                true, QString("Hủy %1 lớp").arg(soLop), "Quay lại", QDialog::Rejected, table) != QDialog::Accepted) {
        GiaiPhongMang(rows, rowCount);
        return;
    }
    std::string error;
    bool ok = HuyVaLuuLopThieuSiSo(dsLTC_, tenFileLopTinChi_, phienBan_, rows, rowCount, undoStack_, error);
    GiaiPhongMang(rows, rowCount);
    if (!ok) {
        refresh();
        notice_->message(q(error));
        return;
    }
    refresh();
    notice_->message(QString("Đã hủy %1 lớp tín chỉ thiếu sĩ số.").arg(soLop), NoticeKind::Success);
}

namespace {
class Form : public QWidget {
public:
    Form(const QString& title, EditorPanel& editor) {
        setObjectName("subjectDialog");
        setWindowTitle(title);
        setStyleSheet(QString::fromUtf8(PageStyles::editor_form));
        QVBoxLayout* root = new QVBoxLayout(this);
        root->setContentsMargins(0, 0, 0, 0);
        root->setSpacing(0);
        QFrame* header = new QFrame;
        header->setObjectName("editorHeading");
        QHBoxLayout* heading = new QHBoxLayout(header);
        heading->setContentsMargins(16, 11, 12, 11);
        QLabel* caption = label(title, "dialogTitle");
        caption->setWordWrap(true);
        heading->addWidget(caption, 1);
        QPushButton* close = button("×", "panelCloseButton");
        close->setAccessibleName("Đóng biểu mẫu");
        close->setToolTip("Đóng (Esc)");
        close->setFixedSize(30, 30);
        heading->addWidget(close);
        root->addWidget(header);

        QScrollArea* scroll = new QScrollArea;
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setWidgetResizable(true);
        QWidget* wrapper = new QWidget;
        wrapper->setObjectName("editorFields");
        body_ = new QVBoxLayout(wrapper);
        body_->setContentsMargins(16, 12, 16, 16);
        body_->setSpacing(12);
        fields_ = new QFormLayout;
        fields_->setVerticalSpacing(6);
        fields_->setRowWrapPolicy(QFormLayout::WrapAllRows);
        fields_->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        body_->addLayout(fields_);
        scroll->setWidget(wrapper);
        root->addWidget(scroll, 1);

        QFrame* footer = new QFrame;
        footer->setObjectName("editorFooter");
        QVBoxLayout* footerLayout = new QVBoxLayout(footer);
        footerLayout->setContentsMargins(16, 10, 16, 12);
        QHBoxLayout* actions = new QHBoxLayout;
        actions->addStretch();
        QPushButton* cancel = button("Hủy", "secondaryButton");
        save_ = button("Lưu", "primaryButton");
        actions->addWidget(cancel);
        actions->addWidget(save_);
        footerLayout->addLayout(actions);
        status_ = label({}, "dialogStatus");
        status_->setAlignment(Qt::AlignCenter);
        status_->setWordWrap(true);
        status_->hide();
        footerLayout->insertWidget(0, status_);
        root->addWidget(footer);
        connect(close, &QPushButton::clicked, this, [&editor] { editor.closePanel(); });
        connect(cancel, &QPushButton::clicked, this, [&editor] { editor.closePanel(); });
        QShortcut* escape = new QShortcut(QKeySequence(Qt::Key_Escape), this);
        escape->setContext(Qt::WidgetWithChildrenShortcut);
        connect(escape, &QShortcut::activated, this, [&editor] { editor.closePanel(); });
        for (Qt::Key key : {Qt::Key_Return, Qt::Key_Enter}) {
            QShortcut* enter = new QShortcut(QKeySequence(key), this);
            enter->setContext(Qt::WidgetWithChildrenShortcut);
            connect(enter, &QShortcut::activated, save_, &QPushButton::click);
        }
        timer_.setSingleShot(true);
    }
    void addField(const QString& caption, QWidget* widget, bool validated = true) {
        QLabel* fieldLabel = label(caption, "editorFieldLabel");
        fieldLabel->setBuddy(widget);
        if (!validated) { fields_->addRow(fieldLabel, widget); return; }
        QWidget* box = new QWidget;
        QVBoxLayout* layout = new QVBoxLayout(box);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(4);
        layout->addWidget(widget);
        QLabel* error = label({}, "fieldError");
        error->hide();
        error->setWordWrap(true);
        layout->addWidget(error);
        errors_.insert(widget, error);
        fields_->addRow(fieldLabel, box);
        auto changed = [this, widget] {
            if (widget->property("invalid").toBool()) validate(widget);
        };
        if (auto* input = qobject_cast<QLineEdit*>(widget)) connect(input, &QLineEdit::textChanged, this, changed);
        if (auto* combo = qobject_cast<QComboBox*>(widget)) connect(combo, &QComboBox::currentIndexChanged, this, changed);
        if (auto* spin = qobject_cast<QSpinBox*>(widget)) connect(spin, &QSpinBox::valueChanged, this, changed);
    }
    void rule(QWidget* field, std::function<QString()> check) {
        rules_.insert(field, std::move(check));
    }
    bool validate(QWidget* field) {
        const auto rule = rules_.constFind(field);
        const QString text = rule == rules_.constEnd() ? QString() : rule.value()();
        if (!text.isEmpty()) return error(field, text);
        setInvalid(field, false);
        errors_.value(field)->hide();
        return true;
    }
    bool error(QWidget* field, const QString& text) {
        setInvalid(field, true);
        QLabel* message = errors_.value(field);
        message->setText(text);
        message->show();
        return false;
    }
    void finish(const QString& hint, std::function<void()> save) {
        if (!hint.isEmpty()) {
            QLabel* text = label(hint, "editorHint");
            text->setWordWrap(true);
            body_->addWidget(text);
        }

        body_->addStretch();
        connect(save_, &QPushButton::clicked, this, [this, save = std::move(save)] {
            status_->hide();
            save();
        });
        connect(&timer_, &QTimer::timeout, status_, &QWidget::hide);
    }
    void status(const QString& text, bool success, int duration) {
        status_->setText(text);
        status_->setProperty("status", success ? "success" : "error");
        status_->style()->unpolish(status_);
        status_->style()->polish(status_);
        status_->show();
        timer_.start(duration);
    }
private:
    QVBoxLayout* body_;
    QFormLayout* fields_;
    QPushButton* save_;
    QLabel* status_ = nullptr;
    QHash<QWidget*, QLabel*> errors_;
    QHash<QWidget*, std::function<QString()>> rules_;
    QTimer timer_;
};

QLineEdit* editLine(int length, const QString& placeholder, const QString& initial = {}, bool locked = false) {
    QLineEdit* edit = new QLineEdit;
    edit->setMaxLength(length);
    edit->setPlaceholderText(placeholder);
    applyTextValidator(edit);
    edit->setText(initial);
    edit->setReadOnly(locked);
    return edit;
}
QSpinBox* spin(int min, int max, int value) {
    QSpinBox* result = new QSpinBox;
    result->setRange(min, max);
    result->setValue(value);
    return result;
}
QString allowedText(const QString& text) {
    if (text.startsWith(' ')) return "không được bắt đầu bằng khoảng trắng";
    if (text.contains("  ")) return "không được chứa hai khoảng trắng liên tiếp";
    for (QChar ch : text) {
        if (ch.isLetterOrNumber() || ch.isMark() || ch == ' ' || QString("+-./()&#").contains(ch)) continue;
        return "chỉ được chứa chữ cái, chữ số, khoảng trắng và các ký tự + - . / ( ) & #";
    }
    return {};
}
bool duplicateMessage(const QString& error) {
    QString normalized;
    for (QChar ch : error.toCaseFolded().normalized(QString::NormalizationForm_D)) {
        if (!ch.isMark()) normalized.append(ch == QChar(0x111) ? QChar('d') : ch);
    }
    return normalized.contains("da ton tai") || normalized.contains("bi trung");
}
}

void CatalogPage::openForm(Entity entity, const QString& id) {
    const bool editing = !id.isEmpty();
    const QString item = entityName(entity);
    const QString title = editing ? "Cập nhật " + item : (entity == Section ? QString("Mở ") : QString("Thêm ")) + item;
    const QString success = editing ? "Đã cập nhật " + item + "." :
        (entity == Section ? QString("Đã mở ") : QString("Đã thêm ")) + item + ".";
    Form* form = new Form(title, *editor);
    auto complete = [this, form, editing, success](bool ok, bool daThayDoi,
                                                          const std::string& error, QWidget* duplicateField) {
        if (!ok) {
            refresh();
            if (!editing && duplicateField && duplicateMessage(q(error))) {
                form->error(duplicateField, q(error));
                duplicateField->setFocus();
            } else form->status(q(error), false, editing ? 4000 : 1500);
            return false;
        }
        if (!daThayDoi) {
            editor->closePanel();
            return true;
        }
        refresh();
        if (editing) {
            form->status(success, true, 3000);
            QTimer::singleShot(850, form, [this, form] {
                if (form->isVisible()) editor->closePanel();
            });
        }
        return true;
    };

    if (entity == Course || entity == Class) {
        treeMH course = nullptr;
        Lop* group = nullptr;
        if (editing && entity == Course) course = TimMonHoc(dsMonHoc_.root, ChuanHoaMa(id.toStdString()));
        if (editing && entity == Class) group = TimLop(dsLop_, id.toStdString());
        if (editing && !(entity == Course ? course != nullptr : group != nullptr)) {
            delete form;
            notice_->message("Không tìm thấy " + item + " cần cập nhật.");
            return;
        }
        QLineEdit* code = editLine(entity == Course ? 10 : 15,
            entity == Course ? "Ví dụ: INT101" : "Ví dụ: D21CQCN01", id, editing);
        QString initialName;
        if (group != nullptr) initialName = q(group->TENLOP);
        if (course != nullptr) initialName = q(course->mh.TENMH);
        QLineEdit* name = editLine(50, "Nhập tên " + item, initialName);
        form->addField("Mã " + item, code);
        form->addField("Tên " + item, name);
        QSpinBox* theory = nullptr;
        QSpinBox* practice = nullptr;
        if (entity == Course) {
            theory = spin(1, 20, editing ? course->mh.STCLT : 3);
            practice = spin(0, 20, editing ? course->mh.STCTH : 0);
            form->addField("Tín chỉ lý thuyết", theory, false);
            form->addField("Tín chỉ thực hành", practice, false);
        }
        const QString codeRule = entity == Course ? "Mã môn học chỉ được chứa chữ cái, chữ số." :
            "Mã lớp chỉ được chứa chữ cái, chữ số và ký tự -.";
        const QString hint = codeRule + "\nTên " + item +
            " chỉ được chứa chữ cái, chữ số, khoảng trắng và các ký tự + - . / ( ) & #.";
        form->rule(code, [=]() -> QString {
            if (code->text().trimmed().isEmpty()) return "Vui lòng nhập mã " + item + ".";
            if (!QRegularExpression(entity == Course ? "^[A-Za-z0-9]+$" : "^[A-Za-z0-9-]+$")
                .match(code->text()).hasMatch()) return codeRule;
            return {};
        });
        form->rule(name, [=]() -> QString {
            if (name->text().trimmed().isEmpty()) return "Vui lòng nhập tên " + item + ".";
            const QString problem = allowedText(name->text());
            return problem.isEmpty() ? QString() : "Tên " + item + " " + problem + ".";
        });
        form->finish(editing ? QString() : hint,
            [=] {
                const bool validCode = form->validate(code);
                if (!form->validate(name) || !validCode) return;
                std::string error;
                bool daThayDoi = true;
                bool ok;
                if (entity == Course) {
                    Monhoc value{code->text().toStdString(), name->text().toStdString(),
                                 theory->value(), practice->value()};
                    ok = editing ? CapNhatVaLuuMonHoc(dsMonHoc_, tenFileMonHoc_, phienBan_, id.toStdString(), value, daThayDoi, undoStack_, error)
                                 : ThemVaLuuMonHoc(dsMonHoc_, dsLTC_, tenFileMonHoc_, phienBan_, value, undoStack_, error);
                } else {
                    ok = editing ? CapNhatVaLuuLop(dsLop_, tenFileLopSinhVien_, phienBan_, id.toStdString(), name->text().toStdString(), daThayDoi, undoStack_, error)
                                 : ThemVaLuuLop(dsLop_, tenFileLopSinhVien_, phienBan_, Lop{code->text().toStdString(), name->text().toStdString()}, undoStack_, error);
                }
                if (complete(ok, daThayDoi, error, code) && !editing) {
                    code->clear(); name->clear();
                    if (theory) { theory->setValue(3); practice->setValue(0); }
                    code->setFocus();
                    form->status(success, true, 3000);
                }
            });
    } else if (entity == Person) {
        const QString activeClass = detailCode_;
        const nodeSV* student = editing ? TimSinhVienTheoMa(dsLop_, id.toStdString()) : nullptr;
        if (editing && !student) {
            delete form;
            detailNotice_->message("Không tìm thấy sinh viên cần cập nhật.");
            return;
        }
        const Sinhvien old = student ? student->sv : Sinhvien{};
        QLineEdit* code = editLine(15, "Ví dụ: N21DCCN001", id, editing);
        QLineEdit* surname = editLine(40, "Họ và tên đệm", q(old.HO));
        QLineEdit* given = editLine(15, "Tên", q(old.TEN));
        QComboBox* gender = new QComboBox;
        gender->addItems({"Nam", "Nữ"});
        if (editing) gender->setCurrentText(q(old.PHAI));
        QLineEdit* phone = editLine(11, "Số điện thoại từ 9 đến 11 chữ số", q(old.SODT));
        form->addField("Mã sinh viên", code);
        form->addField("Họ", surname);
        form->addField("Tên", given);
        form->addField("Giới tính", gender, false);
        form->addField("Số điện thoại", phone);
        form->rule(code, [=]() -> QString {
            if (code->text().trimmed().isEmpty()) return "Vui lòng nhập mã sinh viên.";
            if (!MaSinhVienHopLe(code->text().toStdString())) return "Mã sinh viên chỉ được chứa chữ cái, chữ số.";
            return {};
        });
        for (QLineEdit* name : {surname, given}) {
            form->rule(name, [=]() -> QString {
                const bool first = name == given;
                const QString part = first ? "Tên" : "Họ";
                if (name->text().trimmed().isEmpty()) return "Vui lòng nhập " + part.toLower() + " sinh viên.";
                for (QChar ch : name->text()) if (!ch.isLetter() && (first || ch != ' '))
                    return part + " chỉ được chứa chữ cái" + (first ? QString(".") : QString(" và khoảng trắng giữa các từ."));
                return {};
            });
        }
        form->rule(phone, [=]() -> QString {
            if (phone->text().trimmed().isEmpty()) return "Vui lòng nhập số điện thoại.";
            if (!SoDienThoaiHopLe(phone->text().toStdString()))
                return "Số điện thoại không được chứa chữ; chỉ được chứa chữ số, bắt đầu bằng 0 và dài từ 9 đến 11 số.";
            return {};
        });
        form->finish(editing ? QString() : QString(
            "Mã sinh viên chỉ được chứa chữ cái, chữ số.\nHọ và tên chỉ được chứa chữ cái.\n"
            "Số điện thoại chỉ được chứa chữ số, bắt đầu bằng 0 và dài từ 9 đến 11 số."),
            [=] {
                if (!editing && code->text().trimmed().isEmpty()) { editor->closePanel(); return; }
                bool valid = true;
                for (auto* field : {code, surname, given, phone}) if (!form->validate(field)) valid = false;
                if (!valid) return;
                Sinhvien value{code->text().toStdString(), surname->text().toStdString(), given->text().toStdString(),
                               gender->currentText().toStdString(), phone->text().toStdString()};
                std::string error;
                bool daThayDoi = true;
                bool ok = editing ? CapNhatVaLuuSinhVien(dsLop_, tenFileLopSinhVien_, phienBan_, id.toStdString(), value, daThayDoi, undoStack_, error)
                                  : ThemVaLuuSinhVien(dsLop_, tenFileLopSinhVien_, phienBan_, activeClass.toStdString(), value, undoStack_, error);
                if (complete(ok, daThayDoi, error, code) && !editing) {
                    code->clear(); surname->clear(); given->clear(); phone->clear();
                    gender->setCurrentIndex(0);
                    code->setFocus();
                    form->status(success, true, 3000);
                }
            });
    } else {
        Loptinchi* old = editing ? TimLopTinChiTheoMa(dsLTC_, id.toInt()) : nullptr;
        if (editing && old == nullptr) {
            delete form;
            notice_->message("Không tìm thấy lớp tín chỉ cần cập nhật.");
            return;
        }
        QComboBox* course = new QComboBox;
        int soMonHoc = 0;
        treeMH* monHoc = LocMonHoc(dsMonHoc_, soMonHoc);
        for (int i = 0; i < soMonHoc; ++i) {
            const Monhoc& item = monHoc[i]->mh;
            course->addItem(q(item.MAMH) + " - " + q(item.TENMH), q(item.MAMH));
        }
        GiaiPhongMang(monHoc, soMonHoc);
        course->setPlaceholderText("Chọn mã môn học");
        course->setCurrentIndex(editing ? course->findData(q(old->MAMH)) : -1);
        QLineEdit* year = editLine(9, "Ví dụ: 2026-2027", editing ? q(old->NIENKHOA) : QString());
        QSpinBox* semester = spin(1, 3, editing ? old->HOCKY : 1);
        QSpinBox* group = spin(1, 999, editing ? old->NHOM : 1);
        QSpinBox* minimum = spin(1, 999, editing ? old->SOSVMIN : 20);
        QSpinBox* maximum = spin(1, 999, editing ? old->SOSVMAX : 50);
        form->addField("Mã môn học", course);
        form->addField("Niên khóa", year);
        form->addField("Học kỳ", semester, false);
        form->addField("Nhóm", group);
        form->addField("Sĩ số tối thiểu", minimum);
        form->addField("Sĩ số tối đa", maximum, false);
        const QString yearHint = "Niên khóa phải có dạng YYYY-YYYY và gồm hai năm liên tiếp.";
        form->rule(course, [=]() -> QString {
            return course->currentData().toString().isEmpty() ? "Vui lòng chọn môn học." : QString();
        });
        form->rule(group, [=]() -> QString {
            return group->text().trimmed().isEmpty() ? "Vui lòng nhập nhóm." : QString();
        });
        form->rule(year, [=]() -> QString {
            const QString term = year->text().trimmed();
            if (!NienKhoaHopLe(term.toStdString())) return yearHint;
            const QString current = q(NienKhoaHienTai());
            if (term < current) return "Niên khóa không được cũ hơn niên khóa hiện tại " + current + ".";
            return {};
        });
        form->rule(minimum, [=]() -> QString {
            return minimum->value() > maximum->value() ? "Sĩ số tối thiểu không được lớn hơn sĩ số tối đa." : QString();
        });
        connect(maximum, &QSpinBox::valueChanged, form, [=] {
            if (minimum->property("invalid").toBool()) form->validate(minimum);
        });
        form->finish(editing ? QString() : yearHint, [=] {
            for (QWidget* field : std::initializer_list<QWidget*>{course, year, group, minimum}) {
                if (!form->validate(field)) { field->setFocus(); return; }
            }
            const QString subjectCode = course->currentData().toString();
            const QString termYear = year->text().trimmed();
            Loptinchi value{0, subjectCode.toStdString(), termYear.toStdString(), semester->value(), group->value(),
                             minimum->value(), maximum->value(), false, nullptr};
            std::string error;
            bool daThayDoi = true;
            bool ok = editing ? CapNhatVaLuuLopTinChi(dsLTC_, dsMonHoc_.root, tenFileLopTinChi_, phienBan_, id.toInt(), value, daThayDoi, undoStack_, error)
                              : ThemVaLuuLopTinChi(dsLTC_, dsMonHoc_.root, tenFileLopTinChi_, phienBan_, value, undoStack_, error);
            if (complete(ok, daThayDoi, error, group) && !editing) {
                course->setCurrentIndex(-1);
                year->clear();
                semester->setValue(1); group->setValue(1); minimum->setValue(20); maximum->setValue(50);
                course->setFocus();
                form->status(success, true, 3000);
            }
        });
    }
    editor->open(form);
}

