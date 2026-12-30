#pragma once

#include "KhaiBao.h"
#include "Widgets.h"

class CatalogPage : public Page {
public:
    enum Kind { Subject, CreditClass, Student };
    CatalogPage(PhienBanDuLieu& versions, Kind kind, DS_LOP& dsLop, DS_LTC& dsLTC, DS_MON_HOC& dsMonHoc,
    string& tenFileLopSinhVien, string& tenFileMonHoc,
    string& tenFileLopTinChi);
    ~CatalogPage() override;
    void refresh() override;
    void openAdd();
private:
    enum Entity { Course, Section, Class, Person };
    static constexpr int maxRecordColumns = 8;
    struct Record {
        QString id;
        QString cells[maxRecordColumns];
        int columnCount;
        bool cancelled = false;
    };
    void buildList(QWidget* view);
    void buildDetail(QWidget* view);
    void rebuild(bool detail, bool resetPage);
    void render(bool detail);
    int resultCount(Entity entity) const;
    Record formatRecord(Entity entity, int index) const;
    bool renderRegistrations();
    void openDetail(const QString& code);
    void openForm(Entity entity, const QString& code = {});
    void deleteRecord(Entity entity, const QString& code);
    void cancelUnderfilled();

    Kind kind_;
    DS_LOP& dsLop_;
    DS_LTC& dsLTC_;
    DS_MON_HOC& dsMonHoc_;
    string& tenFileLopSinhVien_;
    string& tenFileMonHoc_;
    string& tenFileLopTinChi_;
    PhienBanDuLieu& phienBan_;
    QStackedWidget* stack_ = nullptr;
    QLineEdit *search_, *detailSearch_ = nullptr;
    QComboBox *sort_ = nullptr, *detailSort_ = nullptr;
    QComboBox* filterBoxes_[3]{};
    QVariant filters_[3];
    int filterCount_ = 0;
    QLabel *range_, *detailRange_ = nullptr, *detailTitle_ = nullptr, *detailSubtitle_ = nullptr;
    Table *table_, *detailTable_ = nullptr;
    QHBoxLayout *pager_, *detailPager_ = nullptr;
    NotificationBanner *notice_, *detailNotice_ = nullptr;
    QTimer searchError_;
    int subjectCount_ = 0;
    treeMH* subjectRows_ = nullptr;
    int creditCount_ = 0;
    Loptinchi** creditRows_ = nullptr;
    int classCount_ = 0;
    Lop* classRows_ = nullptr;
    int studentCount_ = 0;
    PTRSV* studentRows_ = nullptr;
    QString submitted_, detailSubmitted_, detailCode_;
    int page_ = 1, detailPage_ = 1;
};

