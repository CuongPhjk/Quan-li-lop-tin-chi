#pragma once

#include "KhaiBao.h"
#include "Widgets.h"

class DashboardPage : public Page {
public:
    DashboardPage(const PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC, int& soMonHoc);
    void refresh() override;
private:
    DS_LOP& dsLop_;
    DS_LTC& dsLTC_;
    int& soMonHoc_;
    QLabel* counters_[4];
    Table* attention_;
};

class ReportPage : public Page {
public:
    ReportPage(const PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC, treeMH& dsMonHoc, int& soMonHoc);
    ~ReportPage() override;
    void refresh() override;
private:
    void clearReport();
    void showReport(bool summary);
    DS_LOP& dsLop_;
    DS_LTC& dsLTC_;
    treeMH& dsMonHoc_;
    int& soMonHoc_;
    QComboBox* classes_;
    QPushButton* average_;
    QPushButton* summary_;
    QLabel* title_;
    QLabel* classLabel_;
    QLabel* count_;
    Table* table_;
    NotificationBanner* notice_;
    BaoCaoDiemLop report_;
    bool loaded_ = false;
};

class ScorePage : public Page {
public:
    ScorePage(PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC, treeMH& dsMonHoc,
    string& tenFileLopTinChi);
    void refresh() override;
    bool confirmLeave(bool closeDraft = false);
protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
private:
    struct Filter { QString year; int semester; QString subject; int group; bool valid() const; };
    Filter filter() const;
    void populate(int from);
    void loadSelected();
    void load(Filter filter, bool notifyEmpty);
    void printScores();
    bool commitScoreEditor(QLineEdit* entry);
    bool commitScoreEditors();
    bool hasPendingScoreEdits() const;
    bool save();
    DS_LOP& dsLop_;
    DS_LTC& dsLTC_;
    treeMH& dsMonHoc_;
    string& tenFileLopTinChi_;
    PhienBanDuLieu& phienBan_;
    QComboBox *years_, *semesters_, *courses_, *groups_;
    QPushButton* save_;
    NotificationBanner* notice_;
    InlineNotice* emptyNotice_;
    QLabel *classLabel_, *count_;
    Table* table_;
    Filter loaded_{};
};

class RegistrationPage : public Page {
public:
    RegistrationPage(PhienBanDuLieu& versions, DS_LOP& dsLop, DS_LTC& dsLTC, treeMH& dsMonHoc,
    string& tenFileLopTinChi);
    void refresh() override;
private:
    void findStudent();
    void showStudent(const Sinhvien& student, const string& classCode);
    void loadTerm();
    void clearStudent();
    void invalidateTerm();
    void clearTables();
    void fillTables();
    void updateTableCounts();
    void clearSelection();
    void registerStudent();
    void showNotice(const QString& text, NoticeKind kind = NoticeKind::Error);
    DS_LOP& dsLop_;
    DS_LTC& dsLTC_;
    treeMH& dsMonHoc_;
    string& tenFileLopTinChi_;
    PhienBanDuLieu& phienBan_;
    QLineEdit* studentInput_;
    QComboBox *years_, *semesters_;
    QLabel *studentName_, *studentCode_, *classCode_, *gender_, *phone_, *openCount_, *registeredCount_;
    NotificationBanner* notice_;
    Table *available_, *registered_;
    QButtonGroup* selections_;
    QString student_;
    int selectedClass_ = 0;
    bool termLoaded_ = false;
};

