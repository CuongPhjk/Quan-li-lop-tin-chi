#pragma once

namespace PageStyles {
inline constexpr const char* dashboard = R"qss(
            QWidget#dashboardPage, QWidget#dashboardRight, QWidget#dashboardContent {
                background-color: #f3f9fd; color: #0f172a; font-family: "Segoe UI";
            }
            QScrollArea#dashboardScroll { background: transparent; border: none; }
            QScrollArea#dashboardScroll > QWidget > QWidget { background: #f3f9fd; }
            QFrame#dashboardSidebar { background: transparent; border: none; }
            QLabel#brandSubtitle { color: #7dd3fc; font-size: 12px; font-weight: 600; }
            QLabel#topbarTitle { color: #0f2b4c; font-size: 17px; font-weight: 700; }
            QLabel#dashboardTerm { color: #4f6f9c; font-size: 18px; }
            QFrame#statCard, QFrame#dashboardCard {
                background: white; border: 1px solid #d8e2ef; border-radius: 9px; padding: 0;
            }
            QLabel#statValue { font-size: 34px; font-weight: 700; }
            QLabel#statCaption { color: #365b8d; font-size: 17px; }
            QLabel#sectionTitle { color: #0f2b4c; font-size: 18px; font-weight: 700; }
            QPushButton#viewAllButton {
                background: transparent; border: none; color: #087cf0; font-size: 14px; padding: 6px 2px;
            }
            QPushButton#viewAllButton:hover { color: #075bbf; }
            QTableWidget {
                background: white; alternate-background-color: #f8fafc; border: 1px solid #d8e2ef;
                border-radius: 7px; gridline-color: #e2e8f0; color: #0f2b4c; font-size: 13px;
            }
            QTableWidget::item { padding: 4px 7px; }
            QHeaderView::section {
                background: #eef4f9; color: #0f2b4c; font-size: 13px; font-weight: 700;
                padding: 10px 8px; border: none; border-right: 1px solid #d8e2ef;
                border-bottom: 1px solid #d8e2ef;
            }
            QLabel#emptyTableLabel { color: #94a3b8; font-size: 15px; background: white; }
            QPushButton#quickActionButton {
                min-height: 42px; border-radius: 7px; text-align: left;
                padding: 7px 14px; font-size: 15px; font-weight: 700;
            }
            QPushButton#quickActionButton[theme="green"] { color: #047857; background: #e8fbf5; border: 1px solid #a8ead5; }
            QPushButton#quickActionButton[theme="blue"] { color: #087cf0; background: #edf6ff; border: 1px solid #acd2ff; }
            QPushButton#quickActionButton:hover { border-width: 2px; }
        )qss";

inline constexpr const char* subject = R"qss(
            QWidget#subjectPage, QWidget#subjectRight, QWidget#subjectContent {
                background: #f3f9fd; color: #0f2b4c; font-family: "Segoe UI";
            }
            QScrollArea#subjectScroll { background: transparent; border: none; }
            QScrollArea#subjectScroll > QWidget > QWidget { background: #f3f9fd; }
            QFrame#subjectSidebar { background: transparent; border: none; }
            QLabel#brandSubtitle { color: #7dd3fc; font-size: 12px; font-weight: 600; }
            QLabel#topbarTitle { color: #0f2b4c; font-size: 17px; font-weight: 700; }
            QFrame#subjectCard { background: white; border: 1px solid #d8e2ef; border-radius: 9px; }
            QLabel#filterLabel { color: #0f2b4c; font-size: 14px; }
            QLineEdit, QComboBox { min-height: 24px; font-size: 13px; }
            QLineEdit#subjectSearchInput[invalid="true"] {
                border: 2px solid #ef233c; border-radius: 5px;
                background: #fff5f5;
            }
            QPushButton#primaryButton {
                min-height: 26px; padding: 5px 12px; color: white; background: #087cf0;
                border: 1px solid #087cf0; border-radius: 6px; font-size: 14px;
            }
            QPushButton#primaryButton:hover { background: #076bd0; }
            QLabel#sectionTitle { color: #0f2b4c; font-size: 17px; font-weight: 700; }
            QTableWidget { border: 1px solid #d8e2ef; gridline-color: #d8e2ef; color: #0f2b4c; }
            QTableWidget::item { padding: 4px 7px; }
            QHeaderView::section {
                background: #eef4f9; color: #0f2b4c; font-size: 13px; font-weight: 700;
                padding: 7px 6px; border: none; border-right: 1px solid #d8e2ef;
                border-bottom: 1px solid #d8e2ef;
            }
            QLabel#subjectEmptyLabel { color: #94a3b8; font-size: 15px; background: white; }
            QPushButton#tableActionButton { background: transparent; border: none; padding: 5px; }
            QPushButton#tableActionButton:hover { background: #edf6ff; }
            QFrame#infoBanner { background: #edf7ff; border: 1px solid #abd8ff; border-radius: 6px; }
            QFrame#infoBanner QLabel { color: #076bd0; font-size: 12px; }
            QLabel#rangeLabel { color: #244f82; font-size: 13px; }
            QPushButton#pageButton {
                min-width: 29px; min-height: 25px; padding: 2px; color: #244f82;
                background: white; border: 1px solid #d8e2ef; border-radius: 5px;
            }
            QPushButton#pageButton:checked { color: white; background: #087cf0; border-color: #087cf0; }
            QPushButton#pageButton:disabled { color: #a4b2c3; background: #f8fafc; }
        

QComboBox { padding-right: 28px; }
QComboBox::drop-down { subcontrol-origin: padding; subcontrol-position: top right; width: 27px; border: none; }
QComboBox::down-arrow { image: url(":/ptit/icons/chevron_down.svg"); width: 20px; height: 14px; }
)qss";

inline constexpr const char* catalog_buttons = R"qss(
            QPushButton#secondaryButton {
                min-height: 26px; padding: 5px 12px; color: #087cf0;
                background: white; border: 1px solid #87bff5;
                border-radius: 6px; font-size: 14px;
            }
            QPushButton#secondaryButton:hover { background: #edf6ff; }
        )qss";

inline constexpr const char* score = R"qss(
            QLineEdit#scoreEditor {
                min-height: 20px; margin: 2px 10px; padding: 2px 8px;
                color: #0f2b4c; background: #fff;
                border: 1px solid #9fb7d1; border-radius: 5px;
                font-size: 14px; font-weight: 600;
            }
            QLineEdit#scoreEditor:focus {
                border: 2px solid #087cf0; background: #f5fbff;
            }
            QPushButton#successButton {
                min-height: 32px; padding: 7px 24px; color: white;
                background: #059669; border: 1px solid #059669;
                border-radius: 6px; font-size: 14px; font-weight: 600;
            }
            QPushButton#successButton:hover { background: #047857; }
            QPushButton#successButton:disabled {
                background: #a7c7ba; border-color: #a7c7ba;
            }
        )qss";

inline constexpr const char* registration = R"qss(
            QFrame#studentInfoCard {
                background: #edf7ff; border: 1px solid #b9ddfb;
                border-radius: 7px;
            }
            QLabel#studentName { color: #0f2b4c; font-size: 17px; font-weight: 700; }
            QPushButton#successButton {
                min-height: 26px; padding: 5px 12px; color: white;
                background: #059669; border: 1px solid #059669;
                border-radius: 6px; font-size: 14px; font-weight: 600;
            }
            QPushButton#successButton:hover { background: #047857; }
            QPushButton#secondaryButton {
                min-height: 32px; min-width: 120px; padding: 7px 18px;
                color: #244f82; background: white;
                border: 1px solid #b9cce3; border-radius: 6px; font-size: 14px;
            }
            QPushButton#secondaryButton:hover { background: #f1f7fc; }
            QPushButton#registrationClearButton {
                padding: 5px 12px; color: #244f82; background: white;
                border: 1px solid #b9cce3; border-radius: 6px; font-size: 14px;
            }
            QPushButton#registrationClearButton:hover { background: #f1f7fc; }
        )qss";

inline constexpr const char* confirm_dialog = R"qss(
            QDialog#confirmDialog {
                background-color: #ffffff;
                border-radius: 10px;
            }

            QLabel#confirmIcon {
                font-size: 36px;
                color: #f59e0b;
                background: transparent;
            }

            QLabel#confirmMessage {
                color: #1e293b;
                font-size: 14px;
                background: transparent;
            }

            QPushButton {
                min-width: 110px;
                min-height: 38px;
                border-radius: 6px;
                font-size: 13px;
            }

            QPushButton#cancelButton {
                background-color: #eef2f7;
                color: #26384d;
                border: 1px solid #d3dde8;
                font-weight: 500;
            }

            QPushButton#cancelButton:hover {
                background-color: #e1e7ee;
                border-color: #c4d1df;
                color: #0f172a;
            }

            QPushButton#confirmButton {
                background-color: #ef4444;
                color: #ffffff;
                border: 1px solid #ef4444;
                font-weight: 600;
            }

            QPushButton#confirmButton:hover {
                background-color: #dc2626;
                border-color: #dc2626;
            }
        )qss";
inline constexpr const char* subject_form = R"qss(
            QWidget#subjectDialog { background: white; }
            QLabel#dialogTitle { color: #0f2b4c; font-size: 18px; font-weight: 700; }
            QLineEdit, QSpinBox { min-height: 28px; }
            QLineEdit[invalid="true"] { border: 1px solid #dc2626; }
            QLabel#fieldError { color: #dc2626; font-size: 12px; }
            QLabel#subjectInputHint { color: #64748b; font-size: 12px; }
            QLabel#dialogStatus[status="success"] {
                color: #15803d; background: #dcfce7; padding: 7px;
                border-radius: 5px; font-weight: 600;
            }
            QLabel#dialogStatus[status="error"] {
                color: #b91c1c; background: #fee2e2; padding: 7px;
                border-radius: 5px;
            }
            QPushButton#saveButton {
                color: white; background: #087cf0; border-color: #087cf0;
                min-width: 90px; font-weight: 600;
            }
            QPushButton#saveButton:hover { background: #076bd0; }
        )qss";
inline constexpr const char* student_form = R"qss(
            QWidget#subjectDialog { background: white; }
            QLabel#dialogTitle { color: #0f2b4c; font-size: 18px; font-weight: 700; }
            QLineEdit, QComboBox { min-height: 28px; }
            QLineEdit[invalid="true"], QComboBox[invalid="true"] {
                border: 1px solid #dc2626;
            }
            QLabel#fieldError { color: #dc2626; font-size: 12px; }
            QLabel#studentInputHint { color: #64748b; font-size: 12px; }
            QLabel#classInputHint { color: #64748b; font-size: 12px; }
            QLabel#dialogStatus[status="success"] {
                color: #15803d; background: #dcfce7; padding: 7px;
                border-radius: 5px; font-weight: 600;
            }
            QLabel#dialogStatus[status="error"] {
                color: #b91c1c; background: #fee2e2; padding: 7px;
                border-radius: 5px;
            }
            QPushButton#saveButton {
                color: white; background: #087cf0; border-color: #087cf0;
                min-width: 90px; font-weight: 600;
            }
            QPushButton#saveButton:hover { background: #076bd0; }
        )qss";
inline constexpr const char* credit_form = R"qss(
            QWidget#subjectDialog { background: white; }
            QLabel#dialogTitle { color: #0f2b4c; font-size: 18px; font-weight: 700; }
            QLineEdit, QComboBox, QSpinBox { min-height: 28px; }
            QLineEdit[invalid="true"], QComboBox[invalid="true"],
            QSpinBox[invalid="true"] {
                border: 1px solid #dc2626;
            }
            QLabel#fieldError { color: #dc2626; font-size: 12px; }
            QLabel#creditClassInputHint { color: #64748b; font-size: 12px; }
            QLabel#dialogStatus[status="success"] {
                color: #15803d; background: #dcfce7; padding: 7px;
                border-radius: 5px; font-weight: 600;
            }
            QLabel#dialogStatus[status="error"] {
                color: #b91c1c; background: #fee2e2; padding: 7px;
                border-radius: 5px;
            }
            QPushButton#saveButton {
                color: white; background: #087cf0; border-color: #087cf0;
                min-width: 90px; font-weight: 600;
            }
            QPushButton#saveButton:hover { background: #076bd0; }
        )qss";
inline constexpr const char* editor_form = R"qss(
            QWidget#subjectDialog { background: white; }
            QScrollArea, QScrollArea > QWidget > QWidget { background: white; border: none; }
            QLabel#dialogTitle { font-size: 18px; }
            QPushButton#panelCloseButton {
                border: none; background: transparent; color: #365b8d;
                padding: 0; min-width: 0; min-height: 0; font-size: 24px;
            }
            QPushButton#panelCloseButton:hover { background: #edf6ff; }
            QLineEdit, QComboBox, QSpinBox { min-height: 24px; font-size: 13px; }
        )qss";
}
