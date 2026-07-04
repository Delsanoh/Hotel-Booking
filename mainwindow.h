#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QTextEdit>
#include <QMenuBar>
#include <QAction>
#include <QMessageBox>
#include <QFileDialog>
#include <QCloseEvent>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include "BookingModel.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void addBooking();
    void editBooking();
    void deleteBooking();
    void clearAll();
    void saveToText();
    void loadFromText();
    void saveToBinary();
    void loadFromBinary();
    void search();
    void sortByName();
    void sortByRoom();
    void sortByNights();
    void displayBookings();
    void clearFields();
    void loadSelectedBooking();
    void onDataChanged();
    void showAbout();
    void showHelp();
    void showSettings();
    void showLog();
    void toggleHighlight(bool enabled);

private:
    void setupUI();
    void setupMenuBar();
    void setupConnections();
    void updateStatus(const QString &text, const QString &color = "#64b5f6");
    bool validateFields();
    void logAction(const QString &action);
    void loadSettings();
    void saveSettings();

    BookingModel *m_model;
    QSettings *m_settings;

    QListWidget *m_listWidget;
    QLineEdit *m_nameEdit;
    QComboBox *m_roomTypeCombo;
    QSpinBox *m_roomNumberSpin;
    QSpinBox *m_nightsSpin;
    QCheckBox *m_breakfastCheck;
    QLineEdit *m_searchEdit;
    QComboBox *m_searchTypeCombo;
    QLabel *m_statusLabel;
    QLabel *m_statsLabel;

    QStringList m_logEntries;
    bool m_modified;
    bool m_dragging;
    QPoint m_dragStart;
};

#endif // MAINWINDOW_H