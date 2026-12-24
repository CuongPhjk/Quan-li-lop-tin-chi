#include "CatalogPages.h"
#include "PageStyles.h"
#include <memory>

namespace {
QString q(const std::string& str) { return QString::fromStdString(str); }
QString n(int number) { return QString::number(number); }
ThuTuDanhSach selectedOrder(const QComboBox* combo) {
    if (combo->currentIndex() == 1) return ThuTuDanhSach::TangDan;
    if (combo->currentIndex() == 2) return ThuTuDanhSach::GiamDan;
    return ThuTuDanhSach::MacDinh;
}
QVBoxLayout* column(QWidget* parent, int margin = 12, int y = 10) {
    QVBoxLayout* result = new QVBoxLayout(parent);
    result->setContentsMargins(margin, y, margin, y);
    result->setSpacing(10);
    return result;
}
QHBoxLayout* toolbar(QWidget* frame) {
    QHBoxLayout* layout = new QHBoxLayout(frame);
    layout->setContentsMargins(12, 10, 12, 10);
    layout->setSpacing(10);
    return layout;
}
QFrame* info(const QString& message) {
    QFrame* result = card("infoBanner");
    QHBoxLayout* row = new QHBoxLayout(result);
    row->setContentsMargins(12, 7, 12, 7);
    row->addWidget(iconLabel("info.svg", "#278df0", 24));
    row->addWidget(label(message), 1);
    return result;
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
QWidget* divider() {
    QFrame* line = new QFrame;
    line->setFixedSize(1, 42);
    line->setStyleSheet("background: #d8e2ef; border: none;");
    return line;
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
    change->setIcon(QIcon(iconPixmap("edit.svg", "#27466f", 19)));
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
void fillOptions(QComboBox* combo, Add addOptions) {
    const QVariant selected = combo->currentData();
    const QSignalBlocker guard(combo);
    combo->clear();
    combo->addItem("Tất cả");
    addOptions(*combo);
    combo->setCurrentIndex(qMax(0, combo->findData(selected)));
}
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
    treeMH& dsMonHoc, int& soMonHoc, ThuTuMonHoc& thuTuMonHoc, string& tenFileLopSinhVien,
    string& tenFileMonHoc, string& tenFileLopTinChi)
    : Page(versions, kind == Subject ? Subjects : kind == Student ? Students : Subjects | CreditClasses),
      kind_(kind), dsLop_(dsLop),
      dsLTC_(dsLTC),
      dsMonHoc_(dsMonHoc),
      soMonHoc_(soMonHoc),
      thuTuMonHoc_(thuTuMonHoc),
      tenFileLopSinhVien_(tenFileLopSinhVien),
      tenFileMonHoc_(tenFileMonHoc),
      tenFileLopTinChi_(tenFileLopTinChi),
      phienBan_(versions) {
    if (kind != Subject) {
        setStyleSheet(styleSheet() + QString::fromUtf8(PageStyles::catalog_buttons));
        stack_ = new QStackedWidget;
        if (kind == CreditClass) {
            notice_ = new NotificationBanner;
            body->addWidget(notice_);
        }
    }
    QWidget* listView = new QWidget;
    buildList(listView);
    if (!stack_) body->addWidget(listView, 1);
    else {
        stack_->addWidget(listView);
        QWidget* detailView = kind_ == CreditClass ? static_cast<QWidget*>(card()) : new QWidget;
        buildDetail(detailView);
        stack_->addWidget(detailView);
        body->addWidget(stack_, 1);
    }
    refresh();
}

CatalogPage::~CatalogPage() {
    GiaiPhongMangKetQua(subjectRows_);
    GiaiPhongMangKetQua(creditRows_);
    GiaiPhongMangKetQua(classRows_);
    GiaiPhongMangKetQua(studentRows_);
    GiaiPhongMangKetQua(registrationsSnapshot_);
    GiaiPhongMangKetQua(filteredRegistrations_);
}

void CatalogPage::buildList(QWidget* view) {
    QVBoxLayout* layout = column(view, 0, 0);
    QFrame* filters = card();
    QHBoxLayout* controls = toolbar(filters);
    search_ = searchInput(kind_ == Subject ? "Tìm theo mã hoặc tên môn học..."
        : kind_ == CreditClass ? "Tìm mã lớp, mã hoặc tên môn..." : "Tìm theo mã lớp hoặc tên lớp...");
    QWidget* searchField = field("Tìm kiếm", search_);
    if (kind_ != Student) searchField->setMinimumWidth(170);
    controls->addWidget(searchField, kind_ == Student ? 1 : 2);
    QPushButton* searchButton = button("Tìm kiếm", "primaryButton", "search.svg");
    if (kind_ == Student) searchButton->setIconSize({16, 16});
    controls->addWidget(searchButton, 0, Qt::AlignBottom);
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
            combo->addItem("Tất cả");
            if (kind_ == Subject) for (int value = 0; value <= 10; ++value) combo->addItem(n(value), value);
            if (kind_ == CreditClass && i == 2) for (int value = 1; value <= 3; ++value) combo->addItem(n(value), value);
            filterBoxes_[i] = combo;
            controls->addWidget(field(labels[i], combo), 1);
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
    if (kind_ != CreditClass) {
        controls->addWidget(divider());
        QPushButton* add = addButton(kind_ == Subject ? "Thêm môn học" : "Thêm lớp");
        if (kind_ == Student) add->setIconSize({16, 16});
        controls->addWidget(add, 0, Qt::AlignBottom);
        connect(add, &QPushButton::clicked, this, &CatalogPage::openAdd);
    }
    layout->addWidget(filters);
    if (kind_ != CreditClass) {
        notice_ = new NotificationBanner;
        layout->addWidget(notice_);
    }
    QFrame* panel = card();
    QVBoxLayout* listing = column(panel);
    QHBoxLayout* heading = new QHBoxLayout;
    const QString headingText = kind_ == Subject ? "Danh sách môn học"
        : kind_ == CreditClass ? "Danh sách lớp tín chỉ" : "Danh sách lớp";
    heading->addWidget(label(headingText, "sectionTitle"));
    heading->addStretch();
    if (kind_ == Subject) {
        heading->addWidget(label("Thứ tự:"));
        sort_ = new QComboBox;
        sort_->addItems({"Mã môn A → Z", "Tên môn A → Z", "Tên môn Z → A"});
        heading->addWidget(sort_);
        connect(sort_, &QComboBox::currentIndexChanged, this, [this] { rebuild(false, true); });
        table_ = new Table({"STT", "Mã môn học", "Tên môn học", "Tín chỉ lý thuyết", "Tín chỉ thực hành", "Tổng tín chỉ", "Thao tác"}, "Chưa có dữ liệu");
        table_->fixedColumn(0, 65);
        table_->fixedColumn(1, 125);
        table_->fixedColumn(6, 135);
    } else if (kind_ == CreditClass) {
        QPushButton* cancel = button("Hủy lớp thiếu sĩ số", "secondaryButton");
        QPushButton* add = addButton("Mở lớp tín chỉ");
        heading->addWidget(cancel);
        heading->addWidget(add);
        connect(cancel, &QPushButton::clicked, this, &CatalogPage::cancelUnderfilled);
        connect(add, &QPushButton::clicked, this, &CatalogPage::openAdd);
        table_ = new Table({"Mã lớp tín chỉ", "Mã môn học", "Tên môn học", "Tối thiểu", "Tối đa", "Trạng thái", "Thao tác"}, "Chưa có dữ liệu");
        for (QPoint pair : {QPoint(0,104), QPoint(1,94), QPoint(3,66), QPoint(4,60), QPoint(5,118), QPoint(6,90)})
            table_->fixedColumn(pair.x(), pair.y());
    } else {
        table_ = new Table({"STT", "Mã lớp", "Tên lớp", "Số sinh viên", "Thao tác"}, "Chưa có dữ liệu");
        for (QPoint pair : {QPoint(0,65), QPoint(1,160), QPoint(3,140), QPoint(4,135)})
            table_->fixedColumn(pair.x(), pair.y());
    }
    listing->addLayout(heading);
    table_->setFocusPolicy(Qt::NoFocus);
    table_->setMinimumHeight(280);
    if (kind_ == Student) {
        table_->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        table_->fitPageRows(15, 37);
    }
    listing->addWidget(table_, 1);
    connect(table_, &QTableWidget::cellDoubleClicked, this, [this](int row, int col) {
        if (kind_ == Student && table_->item(row, 1)) openDetail(table_->item(row, 1)->text());
        if (kind_ == CreditClass && col != 6 && table_->item(row, 0)) openDetail(table_->item(row, 0)->text());
    });
    if (kind_ == Subject) listing->addWidget(info("<b>Lưu ý:</b> Không thể xóa môn học đã được sử dụng trong một lớp tín chỉ. Vui lòng kiểm tra trước khi thực hiện."));
    else if (kind_ == CreditClass) listing->addWidget(info("<b>Lưu ý:</b> Không thể xóa lớp tín chỉ đã có sinh viên đăng ký."));
    else listing->addWidget(label("Nhấp đúp vào một lớp để xem và quản lý sinh viên", "rangeLabel"));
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
    QVBoxLayout* layout = kind_ == Student ? column(view, 0, 0) : column(view);
    QPushButton* back = button(kind_ == Student ? "Quay lại danh sách lớp" : "Quay lại danh sách lớp tín chỉ", "secondaryButton");
    connect(back, &QPushButton::clicked, this, [this] {
        stack_->setCurrentIndex(0);
        if (kind_ == Student) {
            editor->closePanel(true);
        }
        detailCode_.clear();
        if (kind_ == Student) refresh();
        else {
            GiaiPhongMangKetQua(registrationsSnapshot_);
            GiaiPhongMangKetQua(filteredRegistrations_);
        }
    });
    detailTitle_ = label(kind_ == Student ? "Danh sách sinh viên" : "Danh sách sinh viên đăng ký", "sectionTitle");
    detailSubtitle_ = label({}, "rangeLabel");
    if (kind_ == CreditClass) detailSubtitle_->setWordWrap(true);
    QVBoxLayout* listing = layout;
    if (kind_ == Student) {
        QFrame* tools = card();
        QHBoxLayout* controls = toolbar(tools);
        controls->addWidget(back);
        QVBoxLayout* titles = new QVBoxLayout;
        titles->addWidget(detailTitle_);
        titles->addWidget(detailSubtitle_);
        controls->addLayout(titles);
        controls->addStretch();
        QPushButton* add = addButton("Thêm sinh viên");
        add->setIconSize({16, 16});
        controls->addWidget(add);
        connect(add, &QPushButton::clicked, this, [this] { openForm(Person); });
        layout->addWidget(tools);
        detailNotice_ = new NotificationBanner;
        layout->addWidget(detailNotice_);
        QFrame* panel = card();
        listing = column(panel);
        layout->addWidget(panel, 1);
    } else {
        QHBoxLayout* controls = new QHBoxLayout;
        controls->addWidget(back);
        controls->addStretch();
        layout->addLayout(controls);
        layout->addWidget(detailTitle_);
        layout->addWidget(detailSubtitle_);
    }
    QHBoxLayout* searchRow = new QHBoxLayout;
    if (kind_ == CreditClass) searchRow->setSpacing(10);
    detailSearch_ = searchInput("Tìm theo mã sinh viên hoặc tên...");
    searchRow->addWidget(detailSearch_, 1);
    QPushButton* find = button("Tìm kiếm", "primaryButton", "search.svg");
    searchRow->addWidget(find);
    connect(find, &QPushButton::clicked, this, [this] {
        detailSubmitted_ = detailSearch_->text().trimmed();
        rebuild(true, true);
    });
    if (kind_ == Student) {
        searchRow->addWidget(label("Thứ tự:"));
        detailSort_ = new QComboBox;
        detailSort_->addItems({"Tên A → Z", "Mã SV A → Z", "Mã SV Z → A"});
        detailSort_->setMinimumContentsLength(16);
        searchRow->addWidget(detailSort_);
        connect(detailSort_, &QComboBox::currentIndexChanged, this, [this] { rebuild(true, true); });
        detailTable_ = new Table({"STT", "Mã sinh viên", "Họ", "Tên", "Giới tính", "Số điện thoại", "Thao tác"});
        detailTable_->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        detailTable_->setMinimumHeight(280);
        detailTable_->setFocusPolicy(Qt::NoFocus);
        for (QPoint pair : {QPoint(0,58), QPoint(1,145), QPoint(3,100), QPoint(4,95), QPoint(5,145), QPoint(6,125)})
            detailTable_->fixedColumn(pair.x(), pair.y());
    } else {
        detailTable_ = new Table({"Mã sinh viên", "Họ tên", "Trạng thái"});
        detailTable_->fixedColumn(0, 160);
        detailTable_->fixedColumn(2, 160);
    }
    listing->addLayout(searchRow);
    listing->addWidget(detailTable_, 1);
    if (kind_ == Student) listing->addWidget(info("Chọn thứ tự theo tên hoặc mã sinh viên ở phía trên."));
    QHBoxLayout* footer = new QHBoxLayout;
    detailRange_ = label(kind_ == Student ? "Hiển thị 0 sinh viên" : "", "rangeLabel");
    footer->addWidget(detailRange_);
    footer->addStretch();
    if (kind_ == Student) {
        detailPager_ = new QHBoxLayout;
        detailPager_->setSpacing(5);
        footer->addLayout(detailPager_);
    }
    listing->addLayout(footer);
}

void CatalogPage::refresh() {
    if (kind_ == CreditClass && stack_->currentIndex() != 0) {
        stack_->setCurrentIndex(0);
        detailCode_.clear();
        GiaiPhongMangKetQua(registrationsSnapshot_);
        GiaiPhongMangKetQua(filteredRegistrations_);
    }
    if (!needsRefresh()) return;
    if (kind_ == CreditClass) {
        fillOptions(filterBoxes_[0], [this](QComboBox& box) {
            MangKetQua<string> years;
            LayNienKhoa(dsLTC_, years);
            for (int i = 0; i < years.size(); ++i) box.addItem(q(years[i]), q(years[i]));
            GiaiPhongMangKetQua(years);
        });
        fillOptions(filterBoxes_[1], [this](QComboBox& box) {
            MangKetQua<int> groups;
            LayNhom(dsLTC_, groups);
            for (int i = 0; i < groups.size(); ++i) box.addItem(n(groups[i]), groups[i]);
            GiaiPhongMangKetQua(groups);
        });
    }
    rebuild(false, false);
    if (stack_ && stack_->currentIndex() == 1 && kind_ == Student) rebuild(true, false);
    markRefreshed();
}

void CatalogPage::rebuild(bool detail, bool resetPage) {
    if (detail && kind_ == CreditClass) {
        rebuildRegistrations();
        render(true);
        return;
    }
    int& page = detail ? detailPage_ : page_;
    if (resetPage) page = 1;

    if (detail && kind_ == Student) {
        LocSinhVien(dsLop_, detailCode_.toStdString(), detailSubmitted_.toStdString(),
                              selectedOrder(detailSort_), studentRows_);
    } else if (kind_ == Subject) {
        const QVariant& theory = filters_[0];
        const QVariant& practice = filters_[1];
        LocMonHoc(dsMonHoc_, soMonHoc_, thuTuMonHoc_, subjectRows_, submitted_.toStdString(), theory.isValid() ? theory.toInt() : -1,
                            practice.isValid() ? practice.toInt() : -1, selectedOrder(sort_));
    } else if (kind_ == CreditClass) {
        LocLopTinChi(dsLTC_, dsMonHoc_, submitted_.toStdString(), filters_[0].toString().toStdString(),
                             filters_[1].toInt(), filters_[2].toInt(), creditRows_);
    } else {
        LocLop(dsLop_, classRows_, submitted_.toStdString());
    }
    render(detail);
}

void CatalogPage::rebuildRegistrations() {
    if (detailSubmitted_.isEmpty()) {
        GiaiPhongMangKetQua(filteredRegistrations_);
    } else {
        LocSinhVienDangKy(registrationsSnapshot_, detailSubmitted_.toStdString(),
                                         filteredRegistrations_);
    }
}

int CatalogPage::resultCount(Entity entity) const {
    switch (entity) {
    case Course: return subjectRows_.size();
    case Class: return classRows_.size();
    case Section: return creditRows_.size();
    case Person: return studentRows_.size();
    }
    return 0;
}

CatalogPage::Record CatalogPage::formatRecord(Entity entity, int index) const {
    switch (entity) {
    case Course: {
        const Monhoc& item = subjectRows_[index];
        const QString id = q(item.MAMH);
        return {id, {id, q(item.TENMH), n(item.STCLT), n(item.STCTH), n(item.tongTinChi())}, 5};
    }
    case Class: {
        const ThongTinLop& item = classRows_[index];
        const QString id = q(item.maLop);
        return {id, {id, q(item.tenLop), n(item.soSinhVien)}, 3};
    }
    case Section: {
        const ThongTinLopTinChi& item = creditRows_[index];
        const QString id = n(item.maLop);
        return {id, {id, q(item.maMon), q(item.tenMon), n(item.toiThieu), n(item.toiDa)}, 5, item.daHuy};
    }
    case Person: {
        const Sinhvien& item = studentRows_[index];
        const QString id = q(item.MASV);
        return {id, {id, q(item.HO), q(item.TEN), q(item.PHAI), q(item.SODT)}, 5};
    }
    }
    return {};
}

void CatalogPage::render(bool detail) {
    Table* table = detail ? detailTable_ : table_;
    QLabel* range = detail ? detailRange_ : range_;
    table->clearRows();
    if (detail && kind_ == CreditClass) {
        const MangKetQua<DongDangKy>& rows = detailSubmitted_.isEmpty() ? registrationsSnapshot_ : filteredRegistrations_;
        using Status = TrangThaiDangKy;
        for (int i = 0; i < rows.size(); ++i) {
            const DongDangKy& record = rows[i];
            const bool cancelled = record.trangThai != Status::DangDangKy;
            const QString status = record.trangThai == Status::DaHuyDangKy ? "Đã hủy"
                : record.trangThai == Status::LopDaHuy ? "Lớp đã hủy" : "Đang đăng ký";
            int row = table->addRow({q(record.maSV), q(record.hoTen), status}, {1});
            table->setCellWidget(row, 2, badge(status, cancelled ? "red" : "green", 90, true));
            table->setRowHeight(row, 42);
        }
        table->finishRows();
        range->setText(QString("Hiển thị %1 / %2 sinh viên").arg(table->rowCount()).arg(registrationsSnapshot_.size()));
        return;
    }
    const Entity entity = detail ? Person : kind_ == Subject ? Course : kind_ == CreditClass ? Section : Class;
    const int pageSize = kind_ == Student ? 15 : 12;
    int& page = detail ? detailPage_ : page_;
    const int count = resultCount(entity);
    const int pageCount = qMax(1, (count + pageSize - 1) / pageSize);
    page = qMin(page, pageCount);
    const int start = (page - 1) * pageSize;
    const int end = qMin(count, start + pageSize);
    const QString itemName = entity == Person ? "sinh viên" : entity == Course ? "môn học"
        : entity == Section ? "lớp tín chỉ" : "lớp";
    for (int i = start; i < end; ++i) {
        const Record item = formatRecord(entity, i);
        QString values[maxRecordColumns + 1];
        int columnCount = 0;
        if (entity != Section) values[columnCount++] = n(i + 1);
        for (int col = 0; col < item.columnCount; ++col) values[columnCount++] = item.cells[col];
        const int row = table->addRow(values, columnCount, {2});
        if (entity == Section) table->setCellWidget(row, 5, badge(item.cancelled ? "Đã hủy" : "Đang mở",
                                                                 item.cancelled ? "red" : "green", 90, true));
        table->setCellWidget(row, table->columnCount() - 1, rowActions(this,
            "Cập nhật " + itemName, "Xóa " + itemName, kind_ == Student ? 7 : kind_ == Subject ? 8 : 5,
            kind_ == Student ? 8 : kind_ == Subject ? 9 : 7,
            [this, entity, id = item.id] { openForm(entity, id); },
            [this, entity, id = item.id] { deleteRecord(entity, id); }));
    }
    if (kind_ == Student) table->fitPageRows(15, detail ? 36 : 37);
    table->finishRows();
    range->setText(count ? QString("Hiển thị %1 – %2 của %3 %4").arg(start + 1).arg(end).arg(count).arg(itemName)
        : QString("Hiển thị 0 %1").arg(itemName));
    pagination(this, detail ? detailPager_ : pager_, page, pageCount, [this, detail](int current) {
        int& selected = detail ? detailPage_ : page_;
        if (selected == current) return;
        selected = current;
        render(detail);
    });
}

void CatalogPage::openDetail(const QString& code) {
    const QString previousCode = detailCode_;
    detailCode_ = code;
    detailSubmitted_.clear();
    detailSearch_->clear();
    if (kind_ == Student) {
        Lop item;
        if (!TimThongTinLop(dsLop_, code.toStdString(), item)) { detailCode_ = previousCode; return; }
        detailTitle_->setText("Sinh viên lớp " + code);
        detailSubtitle_->setText(q(item.TENLOP));
        QSignalBlocker blocker(detailSort_);
        detailSort_->setCurrentIndex(0);
        rebuild(true, true);
    } else {
        Loptinchi item{};
        if (!TimThongTinLopTinChi(dsLTC_, code.toInt(), item)) { detailCode_ = previousCode; return; }
        std::string error;
        LaySinhVienDangKy(dsLTC_, dsLop_, code.toInt(), error, registrationsSnapshot_);
        if (!error.empty()) { notice_->message(q(error)); detailCode_ = previousCode; return; }
        rebuildRegistrations();
        detailSubtitle_->setText(QString("Lớp tín chỉ %1 • %2 • %3 • Học kỳ %4 • Nhóm %5")
                                 .arg(code, q(item.MAMH), q(item.NIENKHOA)).arg(item.HOCKY).arg(item.NHOM));
        render(true);
    }
    stack_->setCurrentIndex(1);
}

void CatalogPage::openAdd() {
    openForm(kind_ == Subject ? Course : kind_ == CreditClass ? Section : Class);
}

void CatalogPage::deleteRecord(Entity entity, const QString& id) {
    const QString name = entity == Course ? "môn học" : entity == Section ? "lớp tín chỉ"
        : entity == Class ? "lớp" : "sinh viên";
    if (confirm(this, "Xóa " + name, QString("Bạn có chắc muốn xóa %1 %2?").arg(name, id)) != QDialog::Accepted)
        return;
    std::string error;
    bool ok = false;
    switch (entity) {
    case Course: ok = XoaVaLuuMonHoc(dsMonHoc_, soMonHoc_, thuTuMonHoc_, tenFileMonHoc_, phienBan_, id.toStdString(), error); break;
    case Section: ok = XoaVaLuuLopTinChi(dsLTC_, dsMonHoc_, tenFileLopTinChi_, phienBan_, id.toInt(), error); break;
    case Class: ok = XoaVaLuuLop(dsLop_, tenFileLopSinhVien_, phienBan_, id.toStdString(), error); break;
    case Person: ok = XoaVaLuuSinhVien(dsLop_, dsLTC_, tenFileLopSinhVien_, phienBan_, id.toStdString(), error); break;
    }
    NotificationBanner* notice = entity == Person ? detailNotice_ : notice_;
    if (!ok) { notice->message(q(error)); return; }
    if (entity == Person) { notice->hide(); toast(this, "Đã xóa " + name + ".", NoticeKind::Success); }
    else notice->message("Đã xóa " + name + ".", NoticeKind::Success);
    refresh();
}

void CatalogPage::cancelUnderfilled() {
    const QString year = filterBoxes_[0]->currentData().toString();
    const int semester = filterBoxes_[2]->currentData().toInt();
    if (year.isEmpty() || semester <= 0) {
        notice_->message("Chọn một niên khóa và một học kỳ để hủy lớp.", NoticeKind::Warning);
        return;
    }
    MangKetQua<LopThieuSiSo> rows;
    LayLopThieuSiSo(dsLTC_, year.toStdString(), semester, rows);
    if (rows.empty()) {
        GiaiPhongMangKetQua(rows);
        notice_->message("Không có lớp thiếu sĩ số trong học kỳ đã chọn.", NoticeKind::Info);
        return;
    }
    Table* table = new Table({"Mã lớp", "Môn học", "Nhóm", "Đã đăng ký", "Tối thiểu"});
    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    std::unique_ptr<int[]> ids(new int[rows.size()]);
    int soLop = 0;
    for (int i = 0; i < rows.size(); ++i) {
        const LopThieuSiSo& row = rows[i];
        const Loptinchi& item = *row.lop;
        const QString code = q(item.MAMH);
        Monhoc monHoc;
        const QString name = TimThongTinMonHoc(dsMonHoc_, item.MAMH, monHoc) ? q(monHoc.TENMH) : QString();
        table->addRow({n(item.MALOPTC), name.isEmpty() ? code : code + " – " + name,
                       n(item.NHOM), n(row.soDangKy), n(item.SOSVMIN)});
        ids[soLop++] = item.MALOPTC;
    }
    GiaiPhongMangKetQua(rows);
    table->finishRows();
    if (confirm(this, "Hủy lớp tín chỉ thiếu sĩ số",
                QString("Niên khóa %1, học kỳ %2 có %3 lớp thiếu sĩ số.").arg(year).arg(semester).arg(soLop),
                QString("Hủy %1 lớp").arg(soLop), "Quay lại", QDialog::Rejected, table) != QDialog::Accepted)
        return;
    std::string error;
    if (!HuyVaLuuLopThieuSiSo(dsLTC_, tenFileLopTinChi_, phienBan_, year.toStdString(), semester, ids.get(), soLop, error)) {
        notice_->message(q(error));
        return;
    }
    refresh();
    notice_->message(QString("Đã hủy %1 lớp tín chỉ thiếu sĩ số.").arg(soLop), NoticeKind::Success);
}

namespace {
class Form : public QWidget {
public:
    Form(const QString& title, const char* style, EditorPanel& editor) {
        setObjectName("subjectDialog");
        setWindowTitle(title);
        setStyleSheet(QString::fromUtf8(style) + QString::fromUtf8(PageStyles::editor_form));
        QVBoxLayout* root = new QVBoxLayout(this);
        root->setContentsMargins(0, 0, 0, 0);
        root->setSpacing(0);
        QWidget* header = new QWidget;
        QHBoxLayout* heading = new QHBoxLayout(header);
        heading->setContentsMargins(18, 14, 12, 14);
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
        body_ = new QVBoxLayout(wrapper);
        body_->setContentsMargins(18, 8, 18, 18);
        body_->setSpacing(12);
        fields_ = new QFormLayout;
        fields_->setHorizontalSpacing(18);
        fields_->setVerticalSpacing(8);
        fields_->setRowWrapPolicy(QFormLayout::WrapAllRows);
        fields_->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        body_->addLayout(fields_);
        scroll->setWidget(wrapper);
        root->addWidget(scroll, 1);

        QWidget* footer = new QWidget;
        QVBoxLayout* footerLayout = new QVBoxLayout(footer);
        footerLayout->setContentsMargins(18, 12, 18, 16);
        buttons_ = new QDialogButtonBox(QDialogButtonBox::Cancel | QDialogButtonBox::Save);
        buttons_->button(QDialogButtonBox::Cancel)->setText("Hủy");
        buttons_->button(QDialogButtonBox::Save)->setText("Lưu");
        buttons_->button(QDialogButtonBox::Save)->setObjectName("saveButton");
        footerLayout->addWidget(buttons_);
        root->addWidget(footer);
        connect(close, &QPushButton::clicked, this, [&editor] { editor.closePanel(); });
        connect(buttons_, &QDialogButtonBox::rejected, this, [&editor] { editor.closePanel(); });
        QShortcut* escape = new QShortcut(QKeySequence(Qt::Key_Escape), this);
        escape->setContext(Qt::WidgetWithChildrenShortcut);
        connect(escape, &QShortcut::activated, this, [&editor] { editor.closePanel(); });
        for (Qt::Key key : {Qt::Key_Return, Qt::Key_Enter}) {
            QShortcut* enter = new QShortcut(QKeySequence(key), this);
            enter->setContext(Qt::WidgetWithChildrenShortcut);
            connect(enter, &QShortcut::activated, buttons_->button(QDialogButtonBox::Save), &QPushButton::click);
        }
        timer_.setSingleShot(true);
    }
    void addField(const QString& caption, QWidget* widget, bool validated = true) {
        if (!validated) { fields_->addRow(caption, widget); return; }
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
        fields_->addRow(caption, box);
        auto clear = [error, widget] { error->hide(); setInvalid(widget, false); };
        if (QLineEdit* item = qobject_cast<QLineEdit*>(widget)) connect(item, &QLineEdit::textEdited, this, clear);
        if (QComboBox* item = qobject_cast<QComboBox*>(widget)) connect(item, &QComboBox::currentIndexChanged, this, clear);
    }
    bool error(QWidget* field, const QString& text) {
        if (QLineEdit* input = qobject_cast<QLineEdit*>(field)) input->clear();
        if (QComboBox* input = qobject_cast<QComboBox*>(field)) input->setCurrentIndex(-1);
        if (QSpinBox* input = qobject_cast<QSpinBox*>(field)) input->clear();
        setInvalid(field, true);
        if (QLabel* message = errors_.value(field)) {
            message->setText(text);
            message->show();
            const int version = field->property("errorVersion").toInt() + 1;
            field->setProperty("errorVersion", version);
            QTimer::singleShot(1500, message, [message, field, version] {
                if (field->property("errorVersion").toInt() == version) { message->hide(); setInvalid(field, false); }
            });
        }
        return false;
    }
    void finish(const QString& hint, const char* style, std::function<void()> save) {
        if (!hint.isEmpty()) {
            QLabel* text = label(hint, style);
            text->setWordWrap(true);
            body_->addWidget(text);
        }
        status_ = label({}, "dialogStatus");
        status_->setAlignment(Qt::AlignCenter);
        status_->setWordWrap(true);
        status_->hide();
        body_->addWidget(status_);
        body_->addStretch();
        connect(buttons_, &QDialogButtonBox::accepted, this, std::move(save));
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
    QDialogButtonBox* buttons_;
    QLabel* status_ = nullptr;
    QHash<QWidget*, QLabel*> errors_;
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
    const QString item = entity == Course ? "môn học" : entity == Class ? "lớp"
        : entity == Section ? "lớp tín chỉ" : "sinh viên";
    const QString title = editing ? "Cập nhật " + item : (entity == Section ? QString("Mở ") : QString("Thêm ")) + item;
    const QString success = editing ? "Đã cập nhật " + item + "." :
        (entity == Section ? QString("Đã mở ") : QString("Đã thêm ")) + item + ".";
    const char* css = entity == Course ? PageStyles::subject_form :
        entity == Section ? PageStyles::credit_form : PageStyles::student_form;
    Form* form = new Form(title, css, *editor);
    auto complete = [this, form, editing, success, entity](bool ok, bool daThayDoi,
                                                          const std::string& error, QWidget* duplicateField) {
        if (!ok) {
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
            if (entity == Person) { toast(this, success, NoticeKind::Success); editor->closePanel(); }
            else {
                form->status(success, true, 750);
                QTimer::singleShot(850, form, [this, form] {
                    if (form->isVisible()) editor->closePanel();
                });
            }
        }
        return true;
    };

    if (entity == Course || entity == Class) {
        Monhoc course{};
        Lop group{};
        if (editing && !(entity == Course ? TimThongTinMonHoc(dsMonHoc_, id.toStdString(), course)
                                          : TimThongTinLop(dsLop_, id.toStdString(), group))) {
            delete form;
            notice_->message("Không tìm thấy " + item + " cần cập nhật.");
            return;
        }
        QLineEdit* code = editLine(entity == Course ? 10 : 15,
            entity == Course ? "Ví dụ: INT101" : "Ví dụ: D21CQCN01", id, editing);
        QLineEdit* name = editLine(50, "Nhập tên " + item,
            entity == Course ? q(course.TENMH) : q(group.TENLOP));
        form->addField("Mã " + item, code);
        form->addField("Tên " + item, name);
        QSpinBox* theory = nullptr;
        QSpinBox* practice = nullptr;
        if (entity == Course) {
            theory = spin(1, 20, editing ? course.STCLT : 3);
            practice = spin(0, 20, editing ? course.STCTH : 0);
            form->addField("Tín chỉ lý thuyết", theory, false);
            form->addField("Tín chỉ thực hành", practice, false);
        }
        const QString codeRule = entity == Course ? "Mã môn học chỉ được chứa chữ cái, chữ số." :
            "Mã lớp chỉ được chứa chữ cái, chữ số và ký tự -.";
        const QString hint = codeRule + "\nTên " + item +
            " chỉ được chứa chữ cái, chữ số, khoảng trắng và các ký tự + - . / ( ) & #.";
        form->finish(editing ? QString() : hint, entity == Course ? "subjectInputHint" : "classInputHint",
            [=] {
                bool valid = true;
                if (code->text().trimmed().isEmpty()) valid = form->error(code, "Vui lòng nhập mã " + item + ".");
                else if (!QRegularExpression(entity == Course ? "^[A-Za-z0-9]+$" : "^[A-Za-z0-9-]+$")
                    .match(code->text()).hasMatch()) valid = form->error(code, codeRule);
                const QString errorText = allowedText(name->text());
                if (name->text().trimmed().isEmpty()) valid = form->error(name, "Vui lòng nhập tên " + item + ".");
                else if (!errorText.isEmpty()) valid = form->error(name, "Tên " + item + " " + errorText + ".");
                if (!valid) return;
                std::string error;
                bool daThayDoi = true;
                bool ok;
                if (entity == Course) {
                    Monhoc value{code->text().toStdString(), name->text().toStdString(),
                                 theory->value(), practice->value()};
                    ok = editing ? CapNhatVaLuuMonHoc(dsMonHoc_, thuTuMonHoc_, tenFileMonHoc_, phienBan_, id.toStdString(), value, daThayDoi, error)
                                 : ThemVaLuuMonHoc(dsMonHoc_, soMonHoc_, dsLTC_, thuTuMonHoc_, tenFileMonHoc_, phienBan_, value, error);
                } else {
                    ok = editing ? CapNhatVaLuuLop(dsLop_, tenFileLopSinhVien_, phienBan_, id.toStdString(), name->text().toStdString(), daThayDoi, error)
                                 : ThemVaLuuLop(dsLop_, tenFileLopSinhVien_, phienBan_, Lop{code->text().toStdString(), name->text().toStdString()}, error);
                }
                if (complete(ok, daThayDoi, error, code) && !editing) {
                    code->clear(); name->clear();
                    if (theory) { theory->setValue(3); practice->setValue(0); }
                    code->setFocus();
                    form->status(success, true, 750);
                }
            });
    } else if (entity == Person) {
        const QString activeClass = detailCode_;
        Sinhvien old;
        std::string owner;
        if (editing && !TimThongTinSinhVien(dsLop_, id.toStdString(), old, owner)) {
            delete form;
            detailNotice_->message("Không tìm thấy sinh viên cần cập nhật.");
            return;
        }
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
        form->finish(editing ? QString() : QString(
            "Mã sinh viên chỉ được chứa chữ cái, chữ số.\nHọ và tên chỉ được chứa chữ cái.\n"
            "Số điện thoại chỉ được chứa chữ số, bắt đầu bằng 0 và dài từ 9 đến 11 số."),
            "studentInputHint", [=] {
                if (!editing && code->text().trimmed().isEmpty()) { editor->closePanel(); return; }
                bool valid = true;
                if (code->text().trimmed().isEmpty()) valid = form->error(code, "Vui lòng nhập mã sinh viên.");
                else if (!MaSinhVienHopLe(code->text().toStdString()))
                    valid = form->error(code, "Mã sinh viên chỉ được chứa chữ cái, chữ số.");
                for (QLineEdit* name : {surname, given}) {
                    const bool first = name == given;
                    const QString part = first ? "Tên" : "Họ";
                    if (name->text().trimmed().isEmpty()) {
                        valid = form->error(name, "Vui lòng nhập " + part.toLower() + " sinh viên.");
                        continue;
                    }
                    for (QChar ch : name->text()) if (!ch.isLetter() && (first || ch != ' ')) {
                        valid = form->error(name, part + " chỉ được chứa chữ cái" +
                            (first ? QString(".") : QString(" và khoảng trắng giữa các từ.")));
                        break;
                    }
                }
                if (phone->text().trimmed().isEmpty()) valid = form->error(phone, "Vui lòng nhập số điện thoại.");
                else if (!SoDienThoaiHopLe(phone->text().toStdString())) valid = form->error(phone,
                    "Số điện thoại không được chứa chữ; chỉ được chứa chữ số, bắt đầu bằng 0 và dài từ 9 đến 11 số.");
                if (!valid) return;
                Sinhvien value{code->text().toStdString(), surname->text().toStdString(), given->text().toStdString(),
                               gender->currentText().toStdString(), phone->text().toStdString()};
                std::string error;
                bool daThayDoi = true;
                bool ok = editing ? CapNhatVaLuuSinhVien(dsLop_, tenFileLopSinhVien_, phienBan_, id.toStdString(), value, daThayDoi, error)
                                  : ThemVaLuuSinhVien(dsLop_, tenFileLopSinhVien_, phienBan_, activeClass.toStdString(), value, error);
                if (complete(ok, daThayDoi, error, code) && !editing) {
                    code->clear(); surname->clear(); given->clear(); phone->clear();
                    gender->setCurrentIndex(0);
                    code->setFocus();
                    form->status(success, true, 750);
                }
            });
    } else {
        Loptinchi old{};
        if (editing && !TimThongTinLopTinChi(dsLTC_, id.toInt(), old)) {
            delete form;
            notice_->message("Không tìm thấy lớp tín chỉ cần cập nhật.");
            return;
        }
        QComboBox* course = new QComboBox;
        MangKetQua<Monhoc> monHoc;
        LocMonHoc(dsMonHoc_, soMonHoc_, thuTuMonHoc_, monHoc);
        for (int i = 0; i < monHoc.size(); ++i) {
            const Monhoc& item = monHoc[i];
            course->addItem(q(item.MAMH) + " - " + q(item.TENMH), q(item.MAMH));
        }
        GiaiPhongMangKetQua(monHoc);
        course->setPlaceholderText("Chọn mã môn học");
        course->setCurrentIndex(editing ? course->findData(q(old.MAMH)) : -1);
        QLineEdit* year = editLine(9, "Ví dụ: 2026-2027", q(old.NIENKHOA));
        QSpinBox* semester = spin(1, 3, editing ? old.HOCKY : 1);
        QSpinBox* group = spin(1, 999, editing ? old.NHOM : 1);
        QSpinBox* minimum = spin(1, 999, editing ? old.SOSVMIN : 20);
        QSpinBox* maximum = spin(1, 999, editing ? old.SOSVMAX : 50);
        form->addField("Mã môn học", course);
        form->addField("Niên khóa", year);
        form->addField("Học kỳ", semester, false);
        form->addField("Nhóm", group);
        form->addField("Sĩ số tối thiểu", minimum, false);
        form->addField("Sĩ số tối đa", maximum, false);
        const QString yearHint = "Niên khóa phải có dạng YYYY-YYYY và gồm hai năm liên tiếp.";
        form->finish(editing ? QString() : yearHint, "creditClassInputHint", [=] {
            const QString subjectCode = course->currentData().toString();
            const QString termYear = year->text().trimmed();
            if (subjectCode.isEmpty()) { form->error(course, "Vui lòng chọn môn học."); return; }
            if (group->text().trimmed().isEmpty()) { form->error(group, "Vui lòng nhập nhóm."); group->setFocus(); return; }
            static const QRegularExpression yearPattern("^[0-9]{4}-[0-9]{4}$");
            if (!yearPattern.match(termYear).hasMatch() || !NienKhoaHopLe(termYear.toStdString())) {
                form->error(year, yearHint); year->setFocus(); return;
            }
            const QString current = q(NienKhoaHienTai());
            if (termYear < current) {
                form->error(year, "Niên khóa không được cũ hơn niên khóa hiện tại " + current + ".");
                year->setFocus();
                return;
            }
            if (minimum->value() > maximum->value()) {
                QMessageBox::warning(form, "Sĩ số không hợp lệ", "Sĩ số tối thiểu không được lớn hơn sĩ số tối đa.");
                minimum->setFocus();
                return;
            }
            Loptinchi value{0, subjectCode.toStdString(), termYear.toStdString(), semester->value(), group->value(),
                             minimum->value(), maximum->value(), false, nullptr};
            std::string error;
            bool daThayDoi = true;
            bool ok = editing ? CapNhatVaLuuLopTinChi(dsLTC_, dsMonHoc_, tenFileLopTinChi_, phienBan_, id.toInt(), value, daThayDoi, error)
                              : ThemVaLuuLopTinChi(dsLTC_, dsMonHoc_, tenFileLopTinChi_, phienBan_, value, error);
            if (complete(ok, daThayDoi, error, group) && !editing) {
                course->setCurrentIndex(-1);
                year->clear();
                semester->setValue(1); group->setValue(1); minimum->setValue(20); maximum->setValue(50);
                course->setFocus();
                form->status(success, true, 750);
            }
        });
    }
    editor->open(form);
}

