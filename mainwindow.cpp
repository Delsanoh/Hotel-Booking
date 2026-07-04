#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_model(new BookingModel(this))
    , m_settings(new QSettings("HotelBooking", "Settings", this))
    , m_modified(false)
    , m_dragging(false)
{
    setWindowFlags(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    setupUI();
    setupMenuBar();
    setupConnections();
    loadSettings();

    setWindowTitle("Бронирование гостиницы");
    resize(950, 700);
    setMinimumSize(850, 600);

    QGraphicsOpacityEffect *opacity = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(opacity);
    QPropertyAnimation *fade = new QPropertyAnimation(opacity, "opacity");
    fade->setDuration(400);
    fade->setStartValue(0.0);
    fade->setEndValue(1.0);
    fade->setEasingCurve(QEasingCurve::OutCubic);
    fade->start(QAbstractAnimation::DeleteWhenStopped);

    m_logEntries.clear();
    logAction("Приложение запущено");
    updateStatus("Готов");
}

MainWindow::~MainWindow()
{
    delete m_settings;
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && event->position().y() < 45) {
        m_dragging = true;
        m_dragStart = event->globalPosition().toPoint() - frameGeometry().topLeft();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging) {
        move(event->globalPosition().toPoint() - m_dragStart);
        saveSettings();
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    m_dragging = false;
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    saveSettings();
}

void MainWindow::setupUI()
{
    setStyleSheet(
        "QMainWindow { background: transparent; }"
        "QWidget#glassContainer {"
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "       stop:0 rgba(8, 18, 50, 0.97),"
        "       stop:1 rgba(3, 8, 30, 0.98));"
        "   border-radius: 24px;"
        "   border: 2px solid rgba(30, 144, 255, 0.25);"
        "}"
        "QLabel { color: rgba(180, 210, 255, 0.7); }"
        "QPushButton {"
        "   background: rgba(30, 144, 255, 0.15);"
        "   color: #64b5f6;"
        "   border: 1px solid rgba(30, 144, 255, 0.25);"
        "   border-radius: 8px;"
        "   padding: 6px 14px;"
        "   font-size: 12px;"
        "   font-weight: 500;"
        "}"
        "QPushButton:hover { background: rgba(30, 144, 255, 0.3); color: #90caf9; }"
        "QPushButton:pressed { background: rgba(30, 144, 255, 0.4); }"
        "QPushButton#addBtn { background: rgba(30, 144, 255, 0.25); color: #64b5f6; }"
        "QPushButton#addBtn:hover { background: rgba(30, 144, 255, 0.4); }"
        "QPushButton#dangerBtn {"
        "   background: rgba(255, 70, 70, 0.15);"
        "   color: #ff8a80;"
        "   border: 1px solid rgba(255, 70, 70, 0.2);"
        "}"
        "QPushButton#dangerBtn:hover { background: rgba(255, 70, 70, 0.3); }"
        "QLineEdit {"
        "   background: rgba(20, 40, 80, 0.5);"
        "   color: #e0ecff;"
        "   border: 1px solid rgba(30, 144, 255, 0.2);"
        "   border-radius: 8px;"
        "   padding: 6px 10px;"
        "   font-size: 12px;"
        "}"
        "QLineEdit:focus { border: 1px solid rgba(30, 144, 255, 0.6); }"
        "QLineEdit::placeholder { color: rgba(180, 210, 255, 0.2); }"
        "QSpinBox {"
        "   background: rgba(20, 40, 80, 0.5);"
        "   color: #e0ecff;"
        "   border: 1px solid rgba(30, 144, 255, 0.2);"
        "   border-radius: 8px;"
        "   padding: 4px 8px;"
        "   font-size: 12px;"
        "}"
        "QSpinBox:focus { border: 1px solid rgba(30, 144, 255, 0.6); }"
        "QSpinBox::up-button, QSpinBox::down-button {"
        "   background: rgba(30, 144, 255, 0.15);"
        "   border: none;"
        "   width: 16px;"
        "}"
        "QSpinBox::up-button:hover, QSpinBox::down-button:hover { background: rgba(30, 144, 255, 0.3); }"
        "QComboBox {"
        "   background: rgba(20, 40, 80, 0.5);"
        "   color: #e0ecff;"
        "   border: 1px solid rgba(30, 144, 255, 0.2);"
        "   border-radius: 8px;"
        "   padding: 4px 10px;"
        "   font-size: 12px;"
        "   min-width: 80px;"
        "}"
        "QComboBox:hover { background: rgba(30, 60, 100, 0.5); }"
        "QComboBox::drop-down { border: none; width: 20px; }"
        "QComboBox::down-arrow {"
        "   image: none;"
        "   border-left: 4px solid transparent;"
        "   border-right: 4px solid transparent;"
        "   border-top: 4px solid rgba(100, 180, 255, 0.4);"
        "}"
        "QComboBox QAbstractItemView {"
        "   background: #0a1a40;"
        "   color: #e0ecff;"
        "   border: 1px solid rgba(30, 144, 255, 0.3);"
        "   border-radius: 8px;"
        "   padding: 4px;"
        "   selection-background-color: rgba(30, 144, 255, 0.25);"
        "}"
        "QCheckBox {"
        "   color: #e0ecff;"
        "   font-size: 12px;"
        "}"
        "QCheckBox::indicator {"
        "   width: 16px; height: 16px;"
        "   border-radius: 4px;"
        "   border: 1px solid rgba(30, 144, 255, 0.4);"
        "   background: rgba(20, 40, 80, 0.3);"
        "}"
        "QCheckBox::indicator:checked { background: #1e90ff; border: 1px solid #1e90ff; }"
        "QGroupBox {"
        "   color: rgba(180, 210, 255, 0.7);"
        "   font-weight: 500;"
        "   border: 1px solid rgba(30, 144, 255, 0.12);"
        "   border-radius: 12px;"
        "   margin-top: 12px;"
        "   padding-top: 8px;"
        "}"
        "QGroupBox::title {"
        "   subcontrol-origin: margin;"
        "   left: 12px;"
        "   padding: 0 8px;"
        "}"
        "QListWidget {"
        "   background: rgba(10, 25, 60, 0.5);"
        "   color: #e0ecff;"
        "   border: 1px solid rgba(30, 144, 255, 0.12);"
        "   border-radius: 12px;"
        "   padding: 6px;"
        "   font-size: 12px;"
        "}"
        "QListWidget::item { padding: 8px 10px; border-radius: 6px; }"
        "QListWidget::item:selected { background: rgba(30, 144, 255, 0.25); }"
        "QListWidget::item:hover { background: rgba(30, 144, 255, 0.08); }"
        "QScrollBar:vertical {"
        "   background: rgba(20, 40, 80, 0.2);"
        "   border-radius: 8px; width: 8px;"
        "}"
        "QScrollBar::handle:vertical {"
        "   background: rgba(30, 144, 255, 0.4);"
        "   border-radius: 8px; min-height: 30px;"
        "}"
        "QScrollBar::handle:vertical:hover { background: rgba(30, 144, 255, 0.6); }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }"
        );

    QWidget *glass = new QWidget(this);
    glass->setObjectName("glassContainer");
    setCentralWidget(glass);

    QVBoxLayout *mainLayout = new QVBoxLayout(glass);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // ========== ЗАГОЛОВОК С МЕНЮ ==========
    QWidget *headerWidget = new QWidget();
    headerWidget->setStyleSheet(
        "background: rgba(8, 18, 50, 0.6);"
        "border-top-left-radius: 24px;"
        "border-top-right-radius: 24px;"
        "border-bottom: 1px solid rgba(30, 144, 255, 0.08);"
        );
    headerWidget->setFixedHeight(52);
    QHBoxLayout *headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setSpacing(8);
    headerLayout->setContentsMargins(16, 4, 12, 4);

    QLabel *icon = new QLabel("🏨");
    icon->setStyleSheet("font-size: 18px; background: transparent;");
    headerLayout->addWidget(icon);

    QLabel *title = new QLabel("Бронирование гостиницы");
    title->setStyleSheet("font-size: 14px; font-weight: 500; color: #e0ecff;");
    headerLayout->addWidget(title);

    headerLayout->addStretch();

    QPushButton *helpBtn = new QPushButton("❓");
    helpBtn->setFixedSize(28, 28);
    helpBtn->setCursor(Qt::PointingHandCursor);
    helpBtn->setStyleSheet(
        "background: rgba(30,144,255,0.12); border-radius: 14px; font-size: 13px;"
        "QPushButton:hover { background: rgba(30,144,255,0.25); }"
        );
    connect(helpBtn, &QPushButton::clicked, this, &MainWindow::showHelp);
    headerLayout->addWidget(helpBtn);

    QPushButton *minBtn = new QPushButton("−");
    minBtn->setFixedSize(28, 28);
    minBtn->setCursor(Qt::PointingHandCursor);
    minBtn->setStyleSheet(
        "background: rgba(30,144,255,0.12); border-radius: 14px; font-size: 18px;"
        "QPushButton:hover { background: rgba(30,144,255,0.25); }"
        );
    connect(minBtn, &QPushButton::clicked, this, &MainWindow::showMinimized);
    headerLayout->addWidget(minBtn);

    QPushButton *closeBtn = new QPushButton("✕");
    closeBtn->setFixedSize(28, 28);
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setStyleSheet(
        "background: rgba(255,70,70,0.12); border-radius: 14px; font-size: 13px;"
        "QPushButton:hover { background: #e06060; color: white; }"
        );
    connect(closeBtn, &QPushButton::clicked, this, &MainWindow::close);
    headerLayout->addWidget(closeBtn);

    mainLayout->addWidget(headerWidget);

    // ========== МЕНЮБАР ==========
    QMenuBar *menuBar = new QMenuBar(this);
    menuBar->setStyleSheet(
        "QMenuBar {"
        "   background: rgba(8, 18, 50, 0.4);"
        "   color: rgba(100, 180, 255, 0.6);"
        "   font-size: 12px;"
        "   padding: 2px 12px;"
        "   border-bottom: 1px solid rgba(30, 144, 255, 0.06);"
        "}"
        "QMenuBar::item {"
        "   padding: 4px 14px;"
        "   border-radius: 4px;"
        "}"
        "QMenuBar::item:selected {"
        "   background: rgba(30, 144, 255, 0.15);"
        "   color: #90caf9;"
        "}"
        "QMenuBar::item:pressed {"
        "   background: rgba(30, 144, 255, 0.25);"
        "}"
        "QMenu {"
        "   background: #0a1a40;"
        "   border: 1px solid rgba(30, 144, 255, 0.15);"
        "   border-radius: 8px;"
        "   padding: 6px;"
        "}"
        "QMenu::item {"
        "   color: #e0ecff;"
        "   padding: 6px 30px 6px 14px;"
        "   border-radius: 4px;"
        "}"
        "QMenu::item:selected {"
        "   background: rgba(30, 144, 255, 0.2);"
        "}"
        "QMenu::separator {"
        "   height: 1px;"
        "   background: rgba(30, 144, 255, 0.08);"
        "   margin: 4px 8px;"
        "}"
        );

    QMenu *fileMenu = menuBar->addMenu("Файл");

    QAction *saveTextAct = new QAction("Сохранить (текст)", this);
    saveTextAct->setShortcut(QKeySequence("Ctrl+T"));
    connect(saveTextAct, &QAction::triggered, this, &MainWindow::saveToText);
    fileMenu->addAction(saveTextAct);

    QAction *loadTextAct = new QAction("Загрузить (текст)", this);
    loadTextAct->setShortcut(QKeySequence("Ctrl+Shift+T"));
    connect(loadTextAct, &QAction::triggered, this, &MainWindow::loadFromText);
    fileMenu->addAction(loadTextAct);

    fileMenu->addSeparator();

    QAction *saveBinaryAct = new QAction("Сохранить (бинарный)", this);
    saveBinaryAct->setShortcut(QKeySequence("Ctrl+B"));
    connect(saveBinaryAct, &QAction::triggered, this, &MainWindow::saveToBinary);
    fileMenu->addAction(saveBinaryAct);

    QAction *loadBinaryAct = new QAction("Загрузить (бинарный)", this);
    loadBinaryAct->setShortcut(QKeySequence("Ctrl+Shift+B"));
    connect(loadBinaryAct, &QAction::triggered, this, &MainWindow::loadFromBinary);
    fileMenu->addAction(loadBinaryAct);

    fileMenu->addSeparator();

    QAction *exitAct = new QAction("Выход", this);
    exitAct->setShortcut(QKeySequence::Quit);
    connect(exitAct, &QAction::triggered, this, &MainWindow::close);
    fileMenu->addAction(exitAct);

    QMenu *editMenu = menuBar->addMenu("Правка");

    QAction *addAct = new QAction("Добавить", this);
    addAct->setShortcut(QKeySequence("Ctrl+N"));
    connect(addAct, &QAction::triggered, this, &MainWindow::addBooking);
    editMenu->addAction(addAct);

    QAction *editAct = new QAction("Изменить", this);
    editAct->setShortcut(QKeySequence("Ctrl+E"));
    connect(editAct, &QAction::triggered, this, &MainWindow::editBooking);
    editMenu->addAction(editAct);

    QAction *deleteAct = new QAction("Удалить", this);
    deleteAct->setShortcut(QKeySequence::Delete);
    connect(deleteAct, &QAction::triggered, this, &MainWindow::deleteBooking);
    editMenu->addAction(deleteAct);

    editMenu->addSeparator();

    QAction *clearAct = new QAction("Очистить всё", this);
    clearAct->setShortcut(QKeySequence("Ctrl+Shift+Delete"));
    connect(clearAct, &QAction::triggered, this, &MainWindow::clearAll);
    editMenu->addAction(clearAct);

    QMenu *viewMenu = menuBar->addMenu("Вид");

    QAction *highlightAct = new QAction("Подсветка записей", this);
    highlightAct->setCheckable(true);
    highlightAct->setChecked(false);
    highlightAct->setShortcut(QKeySequence("Ctrl+H"));
    connect(highlightAct, &QAction::toggled, this, &MainWindow::toggleHighlight);
    viewMenu->addAction(highlightAct);

    viewMenu->addSeparator();

    QAction *settingsAct = new QAction("Настройки", this);
    settingsAct->setShortcut(QKeySequence("Ctrl+,"));
    connect(settingsAct, &QAction::triggered, this, &MainWindow::showSettings);
    viewMenu->addAction(settingsAct);

    QMenu *helpMenu = menuBar->addMenu("Справка");

    QAction *helpAct = new QAction("Справка", this);
    helpAct->setShortcut(QKeySequence::HelpContents);
    connect(helpAct, &QAction::triggered, this, &MainWindow::showHelp);
    helpMenu->addAction(helpAct);

    helpMenu->addSeparator();

    QAction *logAct = new QAction("Журнал действий", this);
    connect(logAct, &QAction::triggered, this, &MainWindow::showLog);
    helpMenu->addAction(logAct);

    helpMenu->addSeparator();

    QAction *aboutAct = new QAction("О программе", this);
    connect(aboutAct, &QAction::triggered, this, &MainWindow::showAbout);
    helpMenu->addAction(aboutAct);

    mainLayout->addWidget(menuBar);

    // ========== ОСНОВНОЕ СОДЕРЖИМОЕ ==========
    QWidget *contentWidget = new QWidget();
    contentWidget->setStyleSheet(
        "background: rgba(5, 10, 35, 0.3);"
        "border-bottom-left-radius: 24px;"
        "border-bottom-right-radius: 24px;"
        );
    QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setSpacing(8);
    contentLayout->setContentsMargins(16, 8, 16, 12);

    QHBoxLayout *mainContentLayout = new QHBoxLayout();
    mainContentLayout->setSpacing(12);

    // Левая панель
    QWidget *leftPanel = new QWidget();
    leftPanel->setFixedWidth(380);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setSpacing(8);

    QGroupBox *inputGroup = new QGroupBox("Данные бронирования");
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(8);
    formLayout->setContentsMargins(12, 16, 12, 12);

    m_nameEdit = new QLineEdit();
    m_nameEdit->setPlaceholderText("Иванов Иван Иванович");
    formLayout->addRow("ФИО гостя:", m_nameEdit);

    m_roomTypeCombo = new QComboBox();
    m_roomTypeCombo->addItems({"Стандарт", "Люкс", "Эконом", "Семейный", "Президентский"});
    formLayout->addRow("Тип номера:", m_roomTypeCombo);

    m_roomNumberSpin = new QSpinBox();
    m_roomNumberSpin->setRange(1, 500);
    m_roomNumberSpin->setValue(101);
    formLayout->addRow("Номер комнаты:", m_roomNumberSpin);

    m_nightsSpin = new QSpinBox();
    m_nightsSpin->setRange(1, 30);
    m_nightsSpin->setValue(2);
    formLayout->addRow("Кол-во ночей:", m_nightsSpin);

    m_breakfastCheck = new QCheckBox("Включить завтрак");
    m_breakfastCheck->setStyleSheet("margin-top: 4px;");
    formLayout->addRow("", m_breakfastCheck);

    inputGroup->setLayout(formLayout);
    leftLayout->addWidget(inputGroup);

    // Кнопки
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(6);

    QPushButton *addBtn = new QPushButton("+ Добавить");
    addBtn->setObjectName("addBtn");
    addBtn->setFixedHeight(30);
    addBtn->setFixedWidth(85);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::addBooking);

    QPushButton *editBtn = new QPushButton("✎ Изменить");
    editBtn->setFixedHeight(30);
    editBtn->setFixedWidth(85);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::editBooking);

    QPushButton *deleteBtn = new QPushButton("✕ Удалить");
    deleteBtn->setObjectName("dangerBtn");
    deleteBtn->setFixedHeight(30);
    deleteBtn->setFixedWidth(80);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::deleteBooking);

    QPushButton *clearBtn = new QPushButton("Очистить всё");
    clearBtn->setObjectName("dangerBtn");
    clearBtn->setFixedHeight(30);
    clearBtn->setFixedWidth(95);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::clearAll);

    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(editBtn);
    btnLayout->addWidget(deleteBtn);
    btnLayout->addWidget(clearBtn);
    leftLayout->addLayout(btnLayout);

    // Поиск
    QGroupBox *searchGroup = new QGroupBox("Поиск");
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->setSpacing(6);
    searchLayout->setContentsMargins(12, 12, 12, 12);

    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("Введите запрос...");
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &MainWindow::search);

    m_searchTypeCombo = new QComboBox();
    m_searchTypeCombo->addItems({"По ФИО", "По номеру комнаты"});
    m_searchTypeCombo->setFixedWidth(130);

    QPushButton *searchBtn = new QPushButton("🔍 Найти");
    searchBtn->setFixedHeight(28);
    connect(searchBtn, &QPushButton::clicked, this, &MainWindow::search);

    searchLayout->addWidget(m_searchEdit);
    searchLayout->addWidget(m_searchTypeCombo);
    searchLayout->addWidget(searchBtn);
    searchGroup->setLayout(searchLayout);
    leftLayout->addWidget(searchGroup);

    // Сортировка
    QGroupBox *sortGroup = new QGroupBox("Сортировка");
    QHBoxLayout *sortLayout = new QHBoxLayout();
    sortLayout->setSpacing(6);
    sortLayout->setContentsMargins(12, 12, 12, 12);

    QPushButton *sortNameBtn = new QPushButton("По ФИО");
    sortNameBtn->setFixedHeight(26);
    sortNameBtn->setStyleSheet("font-size: 11px;");
    connect(sortNameBtn, &QPushButton::clicked, this, &MainWindow::sortByName);

    QPushButton *sortRoomBtn = new QPushButton("По номеру");
    sortRoomBtn->setFixedHeight(26);
    sortRoomBtn->setStyleSheet("font-size: 11px;");
    connect(sortRoomBtn, &QPushButton::clicked, this, &MainWindow::sortByRoom);

    QPushButton *sortNightsBtn = new QPushButton("По ночам");
    sortNightsBtn->setFixedHeight(26);
    sortNightsBtn->setStyleSheet("font-size: 11px;");
    connect(sortNightsBtn, &QPushButton::clicked, this, &MainWindow::sortByNights);

    sortLayout->addWidget(sortNameBtn);
    sortLayout->addWidget(sortRoomBtn);
    sortLayout->addWidget(sortNightsBtn);
    sortLayout->addStretch();
    sortGroup->setLayout(sortLayout);
    leftLayout->addWidget(sortGroup);

    leftLayout->addStretch();

    // Правая панель - список
    QWidget *rightPanel = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setSpacing(6);

    QLabel *listLabel = new QLabel("Список бронирований:");
    listLabel->setStyleSheet("font-size: 12px; color: rgba(180,210,255,0.4);");
    rightLayout->addWidget(listLabel);

    m_listWidget = new QListWidget();
    connect(m_listWidget, &QListWidget::itemClicked, this, &MainWindow::loadSelectedBooking);
    rightLayout->addWidget(m_listWidget);

    QHBoxLayout *statsLayout = new QHBoxLayout();
    m_statsLabel = new QLabel("Всего: 0");
    m_statsLabel->setStyleSheet("color: rgba(180,210,255,0.3); font-size: 11px;");
    statsLayout->addWidget(m_statsLabel);
    statsLayout->addStretch();

    m_statusLabel = new QLabel("● Готов");
    m_statusLabel->setStyleSheet("color: rgba(180,210,255,0.2); font-size: 11px;");
    statsLayout->addWidget(m_statusLabel);

    rightLayout->addLayout(statsLayout);

    mainContentLayout->addWidget(leftPanel);
    mainContentLayout->addWidget(rightPanel);
    contentLayout->addLayout(mainContentLayout);

    mainLayout->addWidget(contentWidget);
}

void MainWindow::setupMenuBar()
{
    // Меню уже создано в setupUI()
}

void MainWindow::showLog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Журнал действий");
    dialog.setModal(true);
    dialog.setStyleSheet(
        "QDialog {"
        "   background: #0a1a40;"
        "   border-radius: 12px;"
        "   border: 2px solid rgba(30, 144, 255, 0.25);"
        "   min-width: 600px;"
        "   min-height: 400px;"
        "}"
        "QLabel { color: #e0ecff; }"
        "QListWidget {"
        "   background: rgba(10, 25, 60, 0.6);"
        "   color: #64b5f6;"
        "   border: 1px solid rgba(30, 144, 255, 0.12);"
        "   border-radius: 8px;"
        "   padding: 6px;"
        "   font-family: 'Consolas', monospace;"
        "   font-size: 11px;"
        "}"
        "QListWidget::item { padding: 2px 6px; }"
        "QPushButton {"
        "   background: rgba(30, 144, 255, 0.2);"
        "   color: #64b5f6;"
        "   border: 1px solid rgba(30, 144, 255, 0.3);"
        "   border-radius: 8px;"
        "   padding: 6px 20px;"
        "}"
        "QPushButton:hover { background: rgba(30, 144, 255, 0.35); }"
        );

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setSpacing(12);
    layout->setContentsMargins(20, 16, 20, 16);

    QLabel *title = new QLabel("📋 Журнал действий");
    title->setStyleSheet("font-size: 16px; font-weight: 600; color: #e0ecff;");
    layout->addWidget(title);

    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background: rgba(30, 144, 255, 0.1);");
    layout->addWidget(line);

    QListWidget *logList = new QListWidget();
    for (const QString &entry : m_logEntries) {
        logList->addItem(entry);
    }
    logList->scrollToBottom();
    layout->addWidget(logList);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();

    QPushButton *clearBtn = new QPushButton("Очистить лог");
    clearBtn->setStyleSheet("background: rgba(255,70,70,0.15); color: #ff8a80; border: 1px solid rgba(255,70,70,0.2);");
    connect(clearBtn, &QPushButton::clicked, [&]() {
        m_logEntries.clear();
        logList->clear();
    });
    btnLayout->addWidget(clearBtn);

    QPushButton *closeBtn = new QPushButton("Закрыть");
    connect(closeBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
    btnLayout->addWidget(closeBtn);

    layout->addLayout(btnLayout);
    dialog.exec();
}

void MainWindow::showSettings()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Настройки");
    dialog.setModal(true);
    dialog.setStyleSheet(
        "QDialog {"
        "   background: #0a1a40;"
        "   border-radius: 12px;"
        "   border: 2px solid rgba(30, 144, 255, 0.25);"
        "   min-width: 400px;"
        "}"
        "QLabel { color: #e0ecff; font-size: 12px; }"
        "QLineEdit {"
        "   background: rgba(20, 40, 80, 0.5);"
        "   color: #e0ecff;"
        "   border: 1px solid rgba(30, 144, 255, 0.2);"
        "   border-radius: 8px;"
        "   padding: 6px 10px;"
        "}"
        "QCheckBox { color: #e0ecff; }"
        "QPushButton {"
        "   background: rgba(30, 144, 255, 0.2);"
        "   color: #64b5f6;"
        "   border: 1px solid rgba(30, 144, 255, 0.3);"
        "   border-radius: 8px;"
        "   padding: 6px 20px;"
        "}"
        "QPushButton:hover { background: rgba(30, 144, 255, 0.35); }"
        "QPushButton#resetBtn {"
        "   background: rgba(255, 70, 70, 0.15);"
        "   color: #ff8a80;"
        "   border: 1px solid rgba(255, 70, 70, 0.2);"
        "}"
        "QPushButton#resetBtn:hover { background: rgba(255, 70, 70, 0.3); }"
        );

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setSpacing(16);
    layout->setContentsMargins(20, 20, 20, 20);

    QLabel *title = new QLabel("⚙️ Настройки");
    title->setStyleSheet("font-size: 16px; font-weight: 600; color: #e0ecff;");
    layout->addWidget(title);

    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background: rgba(30, 144, 255, 0.1);");
    layout->addWidget(line);

    QFormLayout *form = new QFormLayout();
    form->setSpacing(12);

    QLineEdit *lastFileEdit = new QLineEdit();
    lastFileEdit->setText(m_settings->value("lastFile").toString());
    lastFileEdit->setReadOnly(true);
    lastFileEdit->setStyleSheet("background: rgba(20,40,80,0.2);");
    form->addRow("Последний файл:", lastFileEdit);

    QCheckBox *autoSaveCheck = new QCheckBox("Автосохранение при закрытии");
    autoSaveCheck->setChecked(m_settings->value("autoSave", false).toBool());
    form->addRow("", autoSaveCheck);

    layout->addLayout(form);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();

    QPushButton *resetBtn = new QPushButton("Сбросить настройки");
    resetBtn->setObjectName("resetBtn");
    connect(resetBtn, &QPushButton::clicked, [&]() {
        m_settings->clear();
        lastFileEdit->clear();
        autoSaveCheck->setChecked(false);
        QMessageBox::information(&dialog, "Настройки", "Настройки сброшены");
    });
    btnLayout->addWidget(resetBtn);

    QPushButton *closeBtn = new QPushButton("Закрыть");
    connect(closeBtn, &QPushButton::clicked, [&]() {
        m_settings->setValue("autoSave", autoSaveCheck->isChecked());
        dialog.accept();
    });
    btnLayout->addWidget(closeBtn);

    layout->addLayout(btnLayout);
    dialog.exec();
}

void MainWindow::setupConnections()
{
    connect(m_model, &BookingModel::dataChanged, this, &MainWindow::onDataChanged);
}

void MainWindow::addBooking()
{
    if (!validateFields()) return;

    Booking b;
    b.guestName = m_nameEdit->text().trimmed();
    b.roomType = m_roomTypeCombo->currentText();
    b.roomNumber = m_roomNumberSpin->value();
    b.nights = m_nightsSpin->value();
    b.hasBreakfast = m_breakfastCheck->isChecked();

    m_model->addBooking(b);
    m_modified = true;
    clearFields();
    logAction("Добавлена бронь: " + b.guestName);
    updateStatus("Добавлено", "#64b5f6");
}

void MainWindow::editBooking()
{
    int index = m_listWidget->currentRow();
    if (index < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите запись для изменения");
        return;
    }

    if (!validateFields()) return;

    Booking b;
    b.guestName = m_nameEdit->text().trimmed();
    b.roomType = m_roomTypeCombo->currentText();
    b.roomNumber = m_roomNumberSpin->value();
    b.nights = m_nightsSpin->value();
    b.hasBreakfast = m_breakfastCheck->isChecked();

    m_model->updateBooking(index, b);
    m_modified = true;
    clearFields();
    logAction("Изменена бронь: " + b.guestName);
    updateStatus("Изменено", "#64b5f6");
}

void MainWindow::deleteBooking()
{
    int index = m_listWidget->currentRow();
    if (index < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите запись для удаления");
        return;
    }

    Booking b = m_model->getBookingAt(index);

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение",
                                  "Удалить бронь для " + b.guestName + "?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        m_model->removeBooking(index);
        m_modified = true;
        clearFields();
        logAction("Удалена бронь: " + b.guestName);
        updateStatus("Удалено", "#ff8a80");
    }
}

void MainWindow::clearAll()
{
    if (m_model->getCount() == 0) return;

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение",
                                  "Очистить все данные?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        m_model->clearAll();
        m_modified = true;
        clearFields();
        logAction("Очищены все данные");
        updateStatus("Очищено", "#ff8a80");
    }
}

bool MainWindow::validateFields()
{
    QString name = m_nameEdit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите ФИО гостя");
        m_nameEdit->setFocus();
        return false;
    }

    if (name.length() < 2) {
        QMessageBox::warning(this, "Ошибка", "ФИО должно содержать минимум 2 символа");
        m_nameEdit->setFocus();
        return false;
    }

    if (m_nightsSpin->value() < 1) {
        QMessageBox::warning(this, "Ошибка", "Количество ночей должно быть не менее 1");
        m_nightsSpin->setFocus();
        return false;
    }

    return true;
}

void MainWindow::saveToText()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Сохранить как текст",
                                                    m_settings->value("lastFile").toString(),
                                                    "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;

    if (m_model->saveToText(fileName)) {
        m_modified = false;
        m_settings->setValue("lastFile", fileName);
        logAction("Сохранено в текст: " + fileName);
        updateStatus("Сохранено (текст)", "#64b5f6");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл");
    }
}

void MainWindow::loadFromText()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "Загрузить из текста",
                                                    m_settings->value("lastFile").toString(),
                                                    "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;

    if (m_model->loadFromText(fileName)) {
        m_modified = false;
        m_settings->setValue("lastFile", fileName);
        logAction("Загружено из текста: " + fileName);
        updateStatus("Загружено (текст)", "#64b5f6");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось загрузить файл");
    }
}

void MainWindow::saveToBinary()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Сохранить как бинарный",
                                                    m_settings->value("lastFile").toString(),
                                                    "Binary Files (*.dat);;All Files (*)");
    if (fileName.isEmpty()) return;

    if (!fileName.endsWith(".dat", Qt::CaseInsensitive)) {
        fileName += ".dat";
    }

    if (m_model->saveToBinary(fileName)) {
        m_modified = false;
        m_settings->setValue("lastFile", fileName);
        logAction("Сохранено в бинарный: " + fileName);
        updateStatus("Сохранено (бинарный)", "#64b5f6");
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить бинарный файл");
    }
}

void MainWindow::loadFromBinary()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "Загрузить из бинарного",
                                                    m_settings->value("lastFile").toString(),
                                                    "Binary Files (*.dat);;All Files (*)");
    if (fileName.isEmpty()) return;

    if (m_model->loadFromBinary(fileName)) {
        m_modified = false;
        m_settings->setValue("lastFile", fileName);
        logAction("Загружено из бинарного: " + fileName);
        updateStatus("Загружено (бинарный)", "#64b5f6");
    } else {
        QMessageBox::critical(this, "Ошибка",
                              "Не удалось загрузить бинарный файл.\n"
                              "Возможные причины:\n"
                              "• Файл повреждён\n"
                              "• Неверный формат\n"
                              "• Файл создан другой версией приложения");
    }
}

void MainWindow::displayBookings()
{
    m_listWidget->clear();
    QList<Booking> bookings = m_model->getBookings();

    for (const Booking &b : bookings) {
        QString text = QString("%1 | Комната %2 | %3 ноч. | %4")
                           .arg(b.guestName, -20)
                           .arg(b.roomNumber, 3)
                           .arg(b.nights, 2)
                           .arg(b.roomType);
        if (b.hasBreakfast) text += " [+завтрак]";
        m_listWidget->addItem(text);
    }

    m_statsLabel->setText("Всего: " + QString::number(m_model->getCount()));
}

void MainWindow::clearFields()
{
    m_nameEdit->clear();
    m_roomNumberSpin->setValue(101);
    m_nightsSpin->setValue(2);
    m_breakfastCheck->setChecked(false);
    m_nameEdit->setFocus();
}

void MainWindow::loadSelectedBooking()
{
    int index = m_listWidget->currentRow();
    if (index < 0) return;

    Booking b = m_model->getBookingAt(index);
    m_nameEdit->setText(b.guestName);

    int idx = m_roomTypeCombo->findText(b.roomType);
    if (idx >= 0) m_roomTypeCombo->setCurrentIndex(idx);

    m_roomNumberSpin->setValue(b.roomNumber);
    m_nightsSpin->setValue(b.nights);
    m_breakfastCheck->setChecked(b.hasBreakfast);
}

void MainWindow::onDataChanged()
{
    displayBookings();
}

void MainWindow::search()
{
    QString query = m_searchEdit->text().trimmed();
    if (query.isEmpty()) {
        displayBookings();
        return;
    }

    QList<int> results;
    if (m_searchTypeCombo->currentText() == "По ФИО") {
        results = m_model->searchByName(query);
    } else {
        bool ok;
        int room = query.toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "Ошибка", "Введите номер комнаты числом");
            return;
        }
        results = m_model->searchByRoom(room);
    }

    m_listWidget->clear();
    for (int idx : results) {
        Booking b = m_model->getBookingAt(idx);
        QString text = QString("%1 | Комната %2 | %3 ноч. | %4")
                           .arg(b.guestName, -20)
                           .arg(b.roomNumber, 3)
                           .arg(b.nights, 2)
                           .arg(b.roomType);
        if (b.hasBreakfast) text += " [+завтрак]";
        m_listWidget->addItem(text);
    }

    updateStatus("Найдено: " + QString::number(results.size()), "#64b5f6");
    logAction("Поиск: " + query);
}

void MainWindow::sortByName()
{
    m_model->sortByName();
    logAction("Сортировка по ФИО");
    updateStatus("Отсортировано по ФИО", "#64b5f6");
}

void MainWindow::sortByRoom()
{
    m_model->sortByRoom();
    logAction("Сортировка по номеру комнаты");
    updateStatus("Отсортировано по номеру", "#64b5f6");
}

void MainWindow::sortByNights()
{
    m_model->sortByNights();
    logAction("Сортировка по количеству ночей");
    updateStatus("Отсортировано по ночам", "#64b5f6");
}

void MainWindow::updateStatus(const QString &text, const QString &color)
{
    m_statusLabel->setText("● " + text);
    m_statusLabel->setStyleSheet("color: " + color + "; font-size: 11px;");

    QString title = "Бронирование гостиницы";
    if (m_modified) title += " *";
    setWindowTitle(title);
}

void MainWindow::logAction(const QString &action)
{
    QString log = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") + " | " + action;
    m_logEntries.append(log);
    qDebug() << log;
}

void MainWindow::showAbout()
{
    QMessageBox::about(this, "О программе",
                       "Бронирование гостиницы\n"
                       "Версия 1.0\n\n"
                       "SDI-приложение для управления бронированиями.\n"
                       "Поддерживает текстовый и бинарный форматы.\n\n"
                       "© 2026");
}

void MainWindow::showHelp()
{
    QDialog dialog(this);
    dialog.setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    dialog.setWindowModality(Qt::ApplicationModal);
    dialog.setStyleSheet(
        "QDialog {"
        "   background: #0a1a40;"
        "   border-radius: 12px;"
        "   border: 2px solid rgba(30, 144, 255, 0.25);"
        "   min-width: 500px;"
        "   max-width: 600px;"
        "}"
        "QLabel { color: #e0ecff; }"
        "QTextEdit {"
        "   background: rgba(10, 25, 60, 0.6);"
        "   color: #e0ecff;"
        "   border: 1px solid rgba(30, 144, 255, 0.12);"
        "   border-radius: 10px;"
        "   padding: 12px;"
        "   font-size: 13px;"
        "   line-height: 1.6;"
        "   font-family: 'Consolas', monospace;"
        "}"
        "QPushButton {"
        "   background: rgba(30, 144, 255, 0.2);"
        "   color: #64b5f6;"
        "   border: 1px solid rgba(30, 144, 255, 0.3);"
        "   border-radius: 8px;"
        "   padding: 6px 20px;"
        "   font-size: 13px;"
        "   font-weight: 500;"
        "}"
        "QPushButton:hover { background: rgba(30, 144, 255, 0.35); }"
        );

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setSpacing(12);
    layout->setContentsMargins(20, 16, 20, 16);

    QHBoxLayout *header = new QHBoxLayout();
    QLabel *title = new QLabel("Справка");
    title->setStyleSheet("font-size: 16px; font-weight: 600; color: #e0ecff;");
    header->addWidget(title);
    header->addStretch();

    QPushButton *closeBtn = new QPushButton("✕");
    closeBtn->setFixedSize(28, 28);
    closeBtn->setStyleSheet("background: transparent; color: #64b5f6;");
    connect(closeBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    header->addWidget(closeBtn);
    layout->addLayout(header);

    QTextEdit *helpText = new QTextEdit();
    helpText->setReadOnly(true);
    helpText->setPlainText(
        "Управление:\n"
        "  Ctrl+N    добавить бронь\n"
        "  Ctrl+E    изменить\n"
        "  Delete    удалить\n"
        "  Ctrl+T    сохранить (текст)\n"
        "  Ctrl+Shift+T  загрузить (текст)\n"
        "  Ctrl+B    сохранить (бинарный)\n"
        "  Ctrl+Shift+B  загрузить (бинарный)\n"
        "  Ctrl+H    подсветка\n"
        "  Ctrl+,    настройки\n"
        "  F1        справка\n"
        "\n"
        "Поля:\n"
        "  ФИО гостя (обязательно, мин. 2 символа)\n"
        "  Тип номера: Стандарт, Люкс, Эконом, Семейный, Президентский\n"
        "  Номер комнаты: 1-500\n"
        "  Кол-во ночей: 1-30\n"
        "  Завтрак: да/нет\n"
        "\n"
        "Поиск: по ФИО или по номеру комнаты"
        );
    layout->addWidget(helpText);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    QPushButton *okBtn = new QPushButton("Закрыть");
    connect(okBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
    btnLayout->addWidget(okBtn);
    layout->addLayout(btnLayout);

    dialog.exec();
}

void MainWindow::toggleHighlight(bool enabled)
{
    if (enabled) {
        m_listWidget->setStyleSheet(
            "QListWidget {"
            "   background: rgba(10, 25, 60, 0.5);"
            "   color: #e0ecff;"
            "   border: 2px solid rgba(30, 144, 255, 0.4);"
            "   border-radius: 12px;"
            "   padding: 6px;"
            "   font-size: 12px;"
            "}"
            "QListWidget::item { padding: 8px 10px; border-radius: 6px; }"
            "QListWidget::item:selected { background: rgba(30, 144, 255, 0.35); }"
            "QListWidget::item:hover { background: rgba(30, 144, 255, 0.15); }"
            );
        updateStatus("Подсветка включена", "#64b5f6");
    } else {
        m_listWidget->setStyleSheet(
            "QListWidget {"
            "   background: rgba(10, 25, 60, 0.5);"
            "   color: #e0ecff;"
            "   border: 1px solid rgba(30, 144, 255, 0.12);"
            "   border-radius: 12px;"
            "   padding: 6px;"
            "   font-size: 12px;"
            "}"
            "QListWidget::item { padding: 8px 10px; border-radius: 6px; }"
            "QListWidget::item:selected { background: rgba(30, 144, 255, 0.2); }"
            "QListWidget::item:hover { background: rgba(30, 144, 255, 0.08); }"
            );
        updateStatus("Подсветка выключена", "rgba(180,210,255,0.2)");
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_modified) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Подтверждение",
                                      "Данные не сохранены. Выйти?",
                                      QMessageBox::Yes | QMessageBox::No);

        if (reply == QMessageBox::No) {
            event->ignore();
            return;
        }
    }

    saveSettings();
    event->accept();
}

void MainWindow::loadSettings()
{
    QPoint pos = m_settings->value("position", QPoint(100, 100)).toPoint();
    QSize size = m_settings->value("size", QSize(950, 700)).toSize();
    QString lastFile = m_settings->value("lastFile").toString();
    move(pos);
    resize(size);

    if (!lastFile.isEmpty()) {
        m_settings->setValue("lastFile", lastFile);
    }
}

void MainWindow::saveSettings()
{
    m_settings->setValue("position", pos());
    m_settings->setValue("size", size());
}