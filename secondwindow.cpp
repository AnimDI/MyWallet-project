#include "secondwindow.h"
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <QLineEdit>
#include <QStatusBar>
#include <QSqlQuery>
#include <QSqlError>
#include <QColor>
#include <QDate>
#include <QDebug>
#include <QProgressBar>
#include <QCheckBox>
#include <QTimeEdit>
#include <QTimer>
#include <QTime>
#include <QSystemTrayIcon>
#include <QIcon>
#include <QStyle>
#include <QClipboard>
#include <QGuiApplication>
#include <QUuid>
#include <QVariant>

secondwindow::secondwindow(int userId, QString userLogin, QWidget* parent)
    : QMainWindow(parent), m_userId(userId), m_walletId(0), m_userLogin(userLogin)
{
    setWindowTitle("Мой кошелёк");
    resize(1010, 691);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout* rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    QWidget* sidebar = new QWidget;
    sidebar->setFixedWidth(80);
    sidebar->setStyleSheet("background-color: #2e7d5e;");
    QVBoxLayout* sideLayout = new QVBoxLayout(sidebar);

    mainPage_button = new QPushButton("Траты");
    limitPage_button = new QPushButton("Лимиты");
    reminderPage_button = new QPushButton("Напом.");
    familyPage_button = new QPushButton("Семья");
    mainPage_button->setFixedHeight(50);
    limitPage_button->setFixedHeight(50);
    reminderPage_button->setFixedHeight(50);
    familyPage_button->setFixedHeight(50);
    mainPage_button->setStyleSheet("color: white; background: transparent; border: none; font-weight: bold;");
    limitPage_button->setStyleSheet("color: white; background: transparent; border: none; font-weight: bold;");
    reminderPage_button->setStyleSheet("color: white; background: transparent; border: none; font-weight: bold;");
    familyPage_button->setStyleSheet("color: white; background: transparent; border: none; font-weight: bold;");

    sideLayout->addWidget(mainPage_button);
    sideLayout->addWidget(limitPage_button);
    sideLayout->addWidget(reminderPage_button);
    sideLayout->addWidget(familyPage_button);
    sideLayout->addStretch();

    stackedWidget = new QStackedWidget(this);
    mainPage = new QWidget(this);
    QGridLayout* mainLayout = new QGridLayout(mainPage);

    QHBoxLayout* topLayout = new QHBoxLayout();

    QGridLayout* balanceLayout = new QGridLayout();
    balance = new QLabel("0");
    balance->setStyleSheet("color: #2e7d5e; font-size: 30px; font-weight: 800;");
    QLabel* balance_label = new QLabel("Баланс:");
    balance_label->setStyleSheet("color: #2e7d5e; font-size: 30px; font-weight: 800;");
    balanceLayout->addWidget(balance_label, 0, 0);
    balanceLayout->addWidget(balance, 0, 1);

    doxod = new QLabel("0");
    doxod->setStyleSheet("color: #2e7d5e; font-size: 18px; font-weight: 700;");
    QLabel* doxod_label = new QLabel("Доходы:");
    doxod_label->setStyleSheet("color: #2e7d5e; font-size: 17px; font-weight: 700;");
    rasxod = new QLabel("0");
    rasxod->setStyleSheet("color: #d14545; font-size: 18px; font-weight: 700;");
    QLabel* rasxod_label = new QLabel("Расходы:");
    rasxod_label->setStyleSheet("color: #2e7d5e; font-size: 17px; font-weight: 700;");

    balanceLayout->addWidget(doxod_label, 1, 0);
    balanceLayout->addWidget(doxod, 1, 1);
    balanceLayout->addWidget(rasxod_label, 2, 0);
    balanceLayout->addWidget(rasxod, 2, 1);

    activeWalletLabel = new QLabel("Личные траты");
    activeWalletLabel->setStyleSheet("color: #1a3b2e; font-size: 14px; font-weight: 600;");
    balanceLayout->addWidget(activeWalletLabel, 3, 0, 1, 2);
    topLayout->addLayout(balanceLayout);

    QGridLayout* formLayout = new QGridLayout();
    QLabel* dateLabel = new QLabel("Дата");
    dateLabel->setAlignment(Qt::AlignCenter);
    QLabel* summLabel = new QLabel("Сумма");
    summLabel->setAlignment(Qt::AlignCenter);
    QLabel* commentLabel = new QLabel("Комментарий");
    commentLabel->setAlignment(Qt::AlignCenter);
    QLabel* categoryLabel = new QLabel("Категория");
    categoryLabel->setAlignment(Qt::AlignCenter);
    enterDate = new QDateEdit();
    enterDate->setDate(QDate::currentDate());
    enterSumm = new QLineEdit();
    QDoubleValidator* summValidator = new QDoubleValidator(-999999999, 999999999, 2, this);
    summValidator->setNotation(QDoubleValidator::StandardNotation);
    summValidator->setLocale(QLocale::c());
    enterSumm->setValidator(summValidator);
    etnerText = new QLineEdit();

    formLayout->addWidget(dateLabel, 0, 0);
    formLayout->addWidget(summLabel, 1, 0);
    formLayout->addWidget(commentLabel, 2, 0);
    formLayout->addWidget(categoryLabel, 3, 0);
    formLayout->addWidget(enterDate, 0, 2);
    formLayout->addWidget(enterSumm, 1, 2);
    formLayout->addWidget(etnerText, 2, 2);

    topLayout->addLayout(formLayout);

    pushButton = new QPushButton("+");
    pushButton->setFixedSize(80, 80);
    pushButton->setStyleSheet("background-color: #2e7d5e; color: white; font-size: 70px; font-weight: bold; border-radius: 40px; text-align: center;");
    topLayout->addWidget(pushButton);

    mainLayout->addLayout(topLayout, 0, 0);

    QHBoxLayout* bottomLayout = new QHBoxLayout();

    reload_2 = new QPushButton("Удалить");
    reload_2->setFixedSize(80, 80);
    reload_2->setStyleSheet("background-color: #2e7d5e; color: white; font-size: 14px; font-weight: bold; border-radius: 40px; text-align: center;");

    list = new QListWidget();
    list->setMaximumSize(1000, 450);
    list->setFont(QFont("Arial", 14));
    list->setStyleSheet("background-color: white; border: 2px solid #2e7d5e; padding: 15px;");

    reload = new QPushButton("Обновить");
    reload->setFixedSize(80, 80);
    reload->setStyleSheet("background-color: #2e7d5e; color: white; font-size: 14px; font-weight: bold; border-radius: 40px; text-align: center;");

    searchButton = new QPushButton("Поиск");
    searchButton->setFixedSize(80, 80);
    searchButton->setStyleSheet("background-color: #2e7d5e; color: white; font-size: 14px; font-weight: bold; border-radius: 40px; text-align: center;");

    bottomLayout->addWidget(reload_2);
    bottomLayout->addWidget(list);
    bottomLayout->addWidget(reload);

    mainLayout->addLayout(bottomLayout, 1, 0);

    QHBoxLayout* searchLayout = new QHBoxLayout();

    enterSearch = new QLineEdit();
    enterSearch->setStyleSheet("QLineEdit { background-color: white; border: 1px solid #2e7d5e; border-radius: 18px; padding: 8px 15px; min-width: 200px; }");

    searchLayout->addWidget(enterSearch);
    searchLayout->addWidget(searchButton);

    mainLayout->addLayout(searchLayout, 2, 0, Qt::AlignCenter);

    status = new QLabel(this);
    status->setVisible(false);
    status->setAlignment(Qt::AlignCenter);
    status->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500; margin-top: 15px;");

    mainLayout->addWidget(status, 3, 0, Qt::AlignCenter);

    connect(pushButton, &QPushButton::clicked, this, &secondwindow::on_pushButton_clicked);
    connect(reload, &QPushButton::clicked, this, &secondwindow::on_reload_clicked);
    connect(reload_2, &QPushButton::clicked, this, &secondwindow::on_reload_2_clicked);
    connect(list, &QListWidget::itemDoubleClicked, this, &secondwindow::on_list_itemDoubleClicked);
    connect(searchButton, &QPushButton::clicked, this, &secondwindow::on_search_cliked);

    connect(mainPage_button, &QPushButton::clicked, this, [this]() { stackedWidget->setCurrentWidget(mainPage); });
    connect(limitPage_button, &QPushButton::clicked, this, [this]() { stackedWidget->setCurrentWidget(limitPage); on_reload_limits_clicked(); });
    connect(reminderPage_button, &QPushButton::clicked, this, [this]() { stackedWidget->setCurrentWidget(reminderPage); on_reload_reminder_clicked(); });
    connect(familyPage_button, &QPushButton::clicked, this, [this]() { stackedWidget->setCurrentWidget(familyPage); reloadFamilyWallets(); });

    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("./MyWalletDB.db");
    if (!db.open()) {
        qDebug() << "Ошибка открытия БД";
    }

    QSqlQuery query;
    query.exec("CREATE TABLE IF NOT EXISTS users(id INTEGER PRIMARY KEY AUTOINCREMENT, login TEXT, password TEXT, name TEXT);");
    query.exec("ALTER TABLE users ADD COLUMN name TEXT");
    query.exec("CREATE TABLE IF NOT EXISTS spending(id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER, summ DOUBLE, type BOOLEAN, date TEXT, comment TEXT, category TEXT, wallet_id INTEGER);");
    query.exec("ALTER TABLE spending ADD COLUMN wallet_id INTEGER");
    query.exec("CREATE TABLE IF NOT EXISTS categories("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "user_id INTEGER, "
        "name TEXT, "
        "code TEXT, "
        "UNIQUE(user_id, code));");
    query.exec("CREATE TABLE IF NOT EXISTS limits(id INTEGER PRIMARY KEY AUTOINCREMENT,user_id INTEGER,summ DOUBLE, category TEXT, UNIQUE(user_id,category))");
    query.exec("CREATE TABLE IF NOT EXISTS reminder(user_id INTEGER PRIMARY KEY, enabled INTEGER, remind_time TEXT);");
    query.exec("CREATE TABLE IF NOT EXISTS wallets("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT NOT NULL, "
        "owner_id INTEGER NOT NULL, "
        "invite_token TEXT NOT NULL UNIQUE);");
    query.exec("CREATE TABLE IF NOT EXISTS wallet_members("
        "wallet_id INTEGER NOT NULL, "
        "user_id INTEGER NOT NULL, "
        "UNIQUE(wallet_id, user_id));");

    query.exec("ALTER TABLE wallet_members ADD COLUMN role TEXT DEFAULT 'member'");
    query.exec("UPDATE wallet_members SET role = 'admin' WHERE EXISTS ("
        " SELECT 1 FROM wallets w WHERE w.id = wallet_members.wallet_id "
        " AND w.owner_id = wallet_members.user_id)");

    QSqlQuery seed;
    seed.prepare("SELECT COUNT(*) FROM categories WHERE user_id = ?");
    seed.addBindValue(m_userId);
    seed.exec();
    seed.next();
    if (seed.value(0).toInt() == 0) {
        QSqlQuery ins;
        ins.prepare("INSERT OR IGNORE INTO categories(user_id, name, code) VALUES(?, ?, ?)");
        const QList<QPair<QString, QString>> defaults = {
                                                         {"Еда", "food"},
                                                         {"Переводы", "translation"},
                                                         {"Супермаркеты", "shops"},
                                                         {"Цифровые товары", "digital_goods"},
                                                         {"Красота", "beauty"},
                                                         {"Транспорт", "transport"},
                                                         {"Остальное", "rest"},
        };
        for (const auto& p : defaults) {
            ins.addBindValue(m_userId);
            ins.addBindValue(p.first);
            ins.addBindValue(p.second);
            ins.exec();
        }
    }
    categoryBox = new QComboBox(this);
    categoryBox->setEditable(true);

    QSqlQuery catQuery;
    catQuery.prepare("SELECT name, code FROM categories WHERE user_id = ? ORDER BY id");
    catQuery.addBindValue(m_userId);
    catQuery.exec();
    while (catQuery.next()) {
        QString name = catQuery.value(0).toString();
        QString code = catQuery.value(1).toString();
        categoryBox->addItem(name, code);
    }
    formLayout->addWidget(categoryBox, 3, 2);
    on_reload_clicked();

    limitPage = new QWidget(this);

    QVBoxLayout* limitsLayout = new QVBoxLayout(limitPage);

    QLabel* limitsTitle = new QLabel("Лимиты по категориям", limitPage);
    limitsTitle->setStyleSheet("color: #2e7d5e; font-size: 22px; font-weight: 800;");
    limitsLayout->addWidget(limitsTitle);

    QHBoxLayout* formLayout2 = new QHBoxLayout();

    QLabel* categoryLabel2 = new QLabel("Категория:", limitPage);
    categoryBoxLimit = new QComboBox(limitPage);
    categoryBoxLimit->setEditable(true);
    categoryBoxLimit->setMinimumWidth(160);
    QSqlQuery catQuery2;
    catQuery2.prepare("SELECT name, code FROM categories WHERE user_id = ? ORDER BY id");
    catQuery2.addBindValue(m_userId);
    catQuery2.exec();
    while (catQuery2.next())
        categoryBoxLimit->addItem(catQuery2.value(0).toString(), catQuery2.value(1).toString());

    QLabel* summLabel2 = new QLabel("Лимит:", limitPage);
    enterSummLimit = new QLineEdit(limitPage);
    enterSummLimit->setPlaceholderText("Сумма в месяц");
    enterSummLimit->setMinimumWidth(140);
    QDoubleValidator* summValidator2 = new QDoubleValidator(0, 999999999, 2, this);
    summValidator2->setNotation(QDoubleValidator::StandardNotation);
    summValidator2->setLocale(QLocale::c());
    enterSummLimit->setValidator(summValidator2);

    saveLimitBtn = new QPushButton("Сохранить", limitPage);
    saveLimitBtn->setStyleSheet(
        "QPushButton { background-color: #2e7d5e; color: white; font-weight: bold; "
        "padding: 8px 18px; border-radius: 8px; } "
        "QPushButton:hover { background-color: #256b4f; } "
        "QPushButton:disabled { background-color: #bdbdbd; }");

    formLayout2->addWidget(categoryLabel2);
    formLayout2->addWidget(categoryBoxLimit);
    formLayout2->addWidget(summLabel2);
    formLayout2->addWidget(enterSummLimit);
    formLayout2->addWidget(saveLimitBtn);
    formLayout2->addStretch();

    limitsLayout->addLayout(formLayout2);

    limitsList = new QListWidget(limitPage);
    limitsList->setFont(QFont("Arial", 13));
    limitsList->setStyleSheet("background-color: white; border: 2px solid #2e7d5e; padding: 10px;");
    limitsLayout->addWidget(limitsList);

    limitsStatus = new QLabel(limitPage);
    limitsStatus->setVisible(false);
    limitsStatus->setAlignment(Qt::AlignCenter);
    limitsStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
    limitsLayout->addWidget(limitsStatus);

    connect(saveLimitBtn, &QPushButton::clicked, this, &secondwindow::on_save_limit_clicked);

    reminderPage = new QWidget(this);
    QVBoxLayout* reminderLayout = new QVBoxLayout(reminderPage);

    QLabel* reminderTitle = new QLabel("Напоминания о тратах", reminderPage);
    reminderTitle->setStyleSheet("color: #2e7d5e; font-size: 22px; font-weight: 800;");
    reminderLayout->addWidget(reminderTitle);

    reminderCheck = new QCheckBox("Включить напоминание о внесении трат", reminderPage);
    reminderCheck->setStyleSheet("QCheckBox { font-size: 15px; color: #2e7d5e; font-weight: 600; }");
    reminderLayout->addWidget(reminderCheck);

    QHBoxLayout* reminderTimeLayout = new QHBoxLayout();
    QLabel* reminderTimeLabel = new QLabel("Время напоминания:", reminderPage);
    reminderTimeLabel->setStyleSheet("font-size: 14px;");
    reminderTime = new QTimeEdit(reminderPage);
    reminderTime->setDisplayFormat("HH:mm");
    reminderTime->setTime(QTime(21, 0));
    reminderTime->setStyleSheet("QTimeEdit { background-color: white; border: 1px solid #2e7d5e; "
        "border-radius: 12px; padding: 4px 8px; min-width: 70px; }");
    reminderTimeLayout->addWidget(reminderTimeLabel);
    reminderTimeLayout->addWidget(reminderTime);
    reminderTimeLayout->addStretch();
    reminderLayout->addLayout(reminderTimeLayout);

    QHBoxLayout* reminderButtonsLayout = new QHBoxLayout();
    saveReminderBtn = new QPushButton("Сохранить", reminderPage);
    saveReminderBtn->setStyleSheet("background-color: #2e7d5e; color: white; "
        "font-size: 13px; font-weight: bold; border-radius: 12px; padding: 6px 16px;");
    reloadReminderBtn = new QPushButton("Обновить", reminderPage);
    reloadReminderBtn->setStyleSheet("background-color: #2e7d5e; color: white; "
        "font-size: 13px; font-weight: bold; border-radius: 12px; padding: 6px 16px;");
    reminderButtonsLayout->addWidget(saveReminderBtn);
    reminderButtonsLayout->addWidget(reloadReminderBtn);
    reminderButtonsLayout->addStretch();
    reminderLayout->addLayout(reminderButtonsLayout);

    reminderStatus = new QLabel(reminderPage);
    reminderStatus->setVisible(false);
    reminderStatus->setAlignment(Qt::AlignCenter);
    reminderStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
    reminderLayout->addWidget(reminderStatus);

    reminderLayout->addStretch();

    connect(saveReminderBtn, &QPushButton::clicked, this, &secondwindow::on_save_reminder_clicked);
    connect(reloadReminderBtn, &QPushButton::clicked, this, &secondwindow::on_reload_reminder_clicked);

    familyPage = new QWidget(this);
    QVBoxLayout* familyLayout = new QVBoxLayout(familyPage);
    familyLayout->setContentsMargins(16, 16, 16, 16);

    QLabel* familyTitle = new QLabel("Семейный кошелёк", familyPage);
    familyTitle->setStyleSheet("color: #2e7d5e; font-size: 22px; font-weight: 800;");
    familyLayout->addWidget(familyTitle);

    QLabel* familyHint = new QLabel("Создайте кошелёк и отправьте ссылку партнёру. "
        "Траты выбранного кошелька общие: оба видят один список и баланс.", familyPage);
    familyHint->setWordWrap(true);
    familyHint->setStyleSheet("color: #1a3b2e; font-size: 13px;");
    familyLayout->addWidget(familyHint);

    QHBoxLayout* createLayout = new QHBoxLayout();
    QLabel* walletNameLabel = new QLabel("Имя кошелька:", familyPage);
    walletNameEdit = new QLineEdit(familyPage);
    walletNameEdit->setPlaceholderText("Например, Семья");
    walletNameEdit->setMinimumWidth(180);
    walletNameEdit->setStyleSheet("QLineEdit { background-color: white; border: 1px solid #2e7d5e; "
        "border-radius: 12px; padding: 6px 10px; }");
    QPushButton* createWalletBtn = new QPushButton("Создать", familyPage);
    createWalletBtn->setStyleSheet("background-color: #2e7d5e; color: white; font-weight: bold; "
        "border-radius: 12px; padding: 6px 16px;");
    createLayout->addWidget(walletNameLabel);
    createLayout->addWidget(walletNameEdit);
    createLayout->addWidget(createWalletBtn);
    createLayout->addStretch();
    familyLayout->addLayout(createLayout);

    QHBoxLayout* linkLayout = new QHBoxLayout();
    QLabel* linkLabel = new QLabel("Ссылка:", familyPage);
    inviteLinkEdit = new QLineEdit(familyPage);
    inviteLinkEdit->setReadOnly(true);
    inviteLinkEdit->setPlaceholderText("Появится после создания кошелька");
    inviteLinkEdit->setStyleSheet("QLineEdit { background-color: white; border: 1px solid #2e7d5e; "
        "border-radius: 12px; padding: 6px 10px; }");
    QPushButton* copyLinkBtn = new QPushButton("Копировать", familyPage);
    copyLinkBtn->setStyleSheet("background-color: #2e7d5e; color: white; font-weight: bold; "
        "border-radius: 12px; padding: 6px 16px;");
    linkLayout->addWidget(linkLabel);
    linkLayout->addWidget(inviteLinkEdit, 1);
    linkLayout->addWidget(copyLinkBtn);
    familyLayout->addLayout(linkLayout);

    QHBoxLayout* joinLayout = new QHBoxLayout();
    QLabel* joinLabel = new QLabel("Присоединиться:", familyPage);
    joinLinkEdit = new QLineEdit(familyPage);
    joinLinkEdit->setPlaceholderText("Вставьте ссылку-приглашение");
    joinLinkEdit->setStyleSheet("QLineEdit { background-color: white; border: 1px solid #2e7d5e; "
        "border-radius: 12px; padding: 6px 10px; }");
    QPushButton* joinWalletBtn = new QPushButton("Войти по ссылке", familyPage);
    joinWalletBtn->setStyleSheet("background-color: #2e7d5e; color: white; font-weight: bold; "
        "border-radius: 12px; padding: 6px 16px;");
    joinLayout->addWidget(joinLabel);
    joinLayout->addWidget(joinLinkEdit, 1);
    joinLayout->addWidget(joinWalletBtn);
    familyLayout->addLayout(joinLayout);

    QLabel* walletsTitle = new QLabel("Мои кошельки", familyPage);
    walletsTitle->setStyleSheet("color: #2e7d5e; font-size: 16px; font-weight: 700;");
    familyLayout->addWidget(walletsTitle);

    walletList = new QListWidget(familyPage);
    walletList->setFont(QFont("Arial", 13));
    walletList->setStyleSheet("background-color: white; border: 2px solid #2e7d5e; padding: 8px;");
    familyLayout->addWidget(walletList, 1);

    membersTitle = new QLabel("Участники", familyPage);
    membersTitle->setStyleSheet("color: #2e7d5e; font-size: 16px; font-weight: 700;");
    familyLayout->addWidget(membersTitle);

    membersList = new QListWidget(familyPage);
    membersList->setFont(QFont("Arial", 13));
    membersList->setStyleSheet("background-color: white; border: 2px solid #2e7d5e; padding: 8px;");
    familyLayout->addWidget(membersList, 1);

    QHBoxLayout* manageLayout = new QHBoxLayout();
    makeAdminBtn = new QPushButton("Сделать админом", familyPage);
    makeAdminBtn->setStyleSheet("background-color: #2e7d5e; color: white; font-weight: bold; "
        "border-radius: 12px; padding: 6px 16px;");
    removeAdminBtn = new QPushButton("Снять админа", familyPage);
    removeAdminBtn->setStyleSheet("background-color: #e6a700; color: white; font-weight: bold; "
        "border-radius: 12px; padding: 6px 16px;");
    deleteWalletBtn = new QPushButton("Удалить кошелёк", familyPage);
    deleteWalletBtn->setStyleSheet("background-color: #d14545; color: white; font-weight: bold; "
        "border-radius: 12px; padding: 6px 16px;");
    manageLayout->addWidget(makeAdminBtn);
    manageLayout->addWidget(removeAdminBtn);
    manageLayout->addWidget(deleteWalletBtn);
    manageLayout->addStretch();
    familyLayout->addLayout(manageLayout);

    familyStatus = new QLabel(familyPage);
    familyStatus->setVisible(false);
    familyStatus->setWordWrap(true);
    familyStatus->setAlignment(Qt::AlignCenter);
    familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
    familyLayout->addWidget(familyStatus);

    connect(createWalletBtn, &QPushButton::clicked, this, &secondwindow::on_create_wallet_clicked);
    connect(copyLinkBtn, &QPushButton::clicked, this, &secondwindow::on_copy_invite_clicked);
    connect(joinWalletBtn, &QPushButton::clicked, this, &secondwindow::on_join_wallet_clicked);
    connect(walletList, &QListWidget::itemSelectionChanged, this, &secondwindow::on_wallet_selected);
    connect(makeAdminBtn, &QPushButton::clicked, this, &secondwindow::on_make_admin_clicked);
    connect(removeAdminBtn, &QPushButton::clicked, this, &secondwindow::on_remove_admin_clicked);
    connect(deleteWalletBtn, &QPushButton::clicked, this, &secondwindow::on_delete_wallet_clicked);

    stackedWidget->addWidget(mainPage);
    stackedWidget->addWidget(limitPage);
    stackedWidget->addWidget(reminderPage);
    stackedWidget->addWidget(familyPage);
    rootLayout->addWidget(sidebar);
    rootLayout->addWidget(stackedWidget, 1);

    on_reload_limits_clicked();

    m_reminderEnabled = false;
    m_reminderTimeValue = QTime(21, 0);
    m_lastReminderDate = QDate();

    QSqlQuery remQuery;
    remQuery.prepare("SELECT enabled, remind_time FROM reminder WHERE user_id = ?");
    remQuery.addBindValue(m_userId);
    remQuery.exec();
    if (remQuery.next()) {
        m_reminderEnabled = remQuery.value(0).toInt() == 1;
        m_reminderTimeValue = QTime::fromString(remQuery.value(1).toString(), "HH:mm");
        if (!m_reminderTimeValue.isValid())
            m_reminderTimeValue = QTime(21, 0);
    }

    reminderCheck->setChecked(m_reminderEnabled);
    reminderTime->setTime(m_reminderTimeValue);

    trayIcon = new QSystemTrayIcon(this);
    trayIcon->setIcon(style()->standardIcon(QStyle::SP_MessageBoxInformation));
    trayIcon->setToolTip("Мой кошелёк");
    trayIcon->show();

    connect(trayIcon, &QSystemTrayIcon::messageClicked, this, [this]() {
        this->showNormal();
        this->raise();
        this->activateWindow();
        });

    reminderTimer = new QTimer(this);
    connect(reminderTimer, &QTimer::timeout, this, &secondwindow::checkReminder);
    reminderTimer->start(60 * 1000);

    reloadFamilyWallets();
}

bool secondwindow::isWalletAdmin(int walletId) const
{
    if (walletId <= 0)
        return true;
    QSqlQuery q;
    q.prepare("SELECT role FROM wallet_members WHERE wallet_id = ? AND user_id = ?");
    q.addBindValue(walletId);
    q.addBindValue(m_userId);
    if (q.exec() && q.next())
        return q.value(0).toString() == "admin";
    return false;
}

bool secondwindow::currentUserIsAdmin() const
{
    return isWalletAdmin(m_walletId);
}

void secondwindow::updateRoleButtons()
{
    bool admin = currentUserIsAdmin();
    if (saveLimitBtn)    saveLimitBtn->setEnabled(admin);
    if (makeAdminBtn)    makeAdminBtn->setEnabled(admin && m_walletId > 0);
    if (removeAdminBtn)  removeAdminBtn->setEnabled(admin && m_walletId > 0);
    if (deleteWalletBtn) deleteWalletBtn->setEnabled(admin && m_walletId > 0);
}

void secondwindow::on_make_admin_clicked()
{
    if (m_walletId <= 0) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Выберите кошелёк");
        familyStatus->setVisible(true);
        return;
    }
    if (!currentUserIsAdmin()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ошибка 403: назначать админа может только админ");
        familyStatus->setVisible(true);
        return;
    }

    QListWidgetItem* item = membersList->currentItem();
    if (!item) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Выберите участника в списке");
        familyStatus->setVisible(true);
        return;
    }

    int targetUserId = item->data(Qt::UserRole).toInt();
    if (targetUserId == m_userId) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Вы уже админ");
        familyStatus->setVisible(true);
        return;
    }

    QSqlQuery q;
    q.prepare("UPDATE wallet_members SET role = 'admin' WHERE wallet_id = ? AND user_id = ?");
    q.addBindValue(m_walletId);
    q.addBindValue(targetUserId);
    if (q.exec()) {
        familyStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Участник назначен админом");
        familyStatus->setVisible(true);
        on_wallet_selected();
    }
    else {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ошибка: " + q.lastError().text());
        familyStatus->setVisible(true);
    }
}

void secondwindow::on_remove_admin_clicked()
{
    if (m_walletId <= 0) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Выберите кошелёк");
        familyStatus->setVisible(true);
        return;
    }
    if (!currentUserIsAdmin()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ошибка 403: снимать админа может только админ");
        familyStatus->setVisible(true);
        return;
    }

    QListWidgetItem* item = membersList->currentItem();
    if (!item) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Выберите участника в списке");
        familyStatus->setVisible(true);
        return;
    }

    int targetUserId = item->data(Qt::UserRole).toInt();
    if (targetUserId == m_userId) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Нельзя снять права с самого себя");
        familyStatus->setVisible(true);
        return;
    }

    QSqlQuery ownerQ;
    ownerQ.prepare("SELECT owner_id FROM wallets WHERE id = ?");
    ownerQ.addBindValue(m_walletId);
    ownerQ.exec();
    if (ownerQ.next() && ownerQ.value(0).toInt() == targetUserId) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Нельзя снять права с создателя кошелька");
        familyStatus->setVisible(true);
        return;
    }

    QSqlQuery q;
    q.prepare("UPDATE wallet_members SET role = 'member' WHERE wallet_id = ? AND user_id = ?");
    q.addBindValue(m_walletId);
    q.addBindValue(targetUserId);
    if (q.exec()) {
        familyStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Права админа сняты");
        familyStatus->setVisible(true);
        on_wallet_selected();
    }
    else {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ошибка: " + q.lastError().text());
        familyStatus->setVisible(true);
    }
}

void secondwindow::on_delete_wallet_clicked()
{
    if (m_walletId <= 0) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Выберите кошелёк");
        familyStatus->setVisible(true);
        return;
    }
    if (!currentUserIsAdmin()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ошибка 403: удалять кошелёк может только админ");
        familyStatus->setVisible(true);
        return;
    }
    if (QMessageBox::question(this, "Удаление",
        "Удалить кошелёк «" + m_walletName + "» со всеми тратами?",
        QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
        return;

    QSqlQuery q;
    q.prepare("DELETE FROM spending WHERE wallet_id = ?");
    q.addBindValue(m_walletId); q.exec();
    q.prepare("DELETE FROM wallet_members WHERE wallet_id = ?");
    q.addBindValue(m_walletId); q.exec();
    q.prepare("DELETE FROM wallets WHERE id = ?");
    q.addBindValue(m_walletId); q.exec();

    m_walletId = 0;
    m_walletName.clear();
    updateActiveWalletLabel();
    reloadFamilyWallets();
    on_reload_clicked();

    familyStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
    familyStatus->setText("Кошелёк удалён");
    familyStatus->setVisible(true);
}

void secondwindow::on_create_wallet_clicked()
{
    QString name = walletNameEdit->text().trimmed();
    if (name.isEmpty()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Введите имя кошелька");
        familyStatus->setVisible(true);
        return;
    }

    QString token = QUuid::createUuid().toString();
    token.remove('{');
    token.remove('}');

    QSqlQuery query;
    query.prepare("INSERT INTO wallets(name, owner_id, invite_token) VALUES(?, ?, ?)");
    query.addBindValue(name);
    query.addBindValue(m_userId);
    query.addBindValue(token);
    if (!query.exec()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ошибка: " + query.lastError().text());
        familyStatus->setVisible(true);
        return;
    }

    int walletId = query.lastInsertId().toInt();
    QSqlQuery member;
    member.prepare("INSERT INTO wallet_members(wallet_id, user_id, role) VALUES(?, ?, 'admin')");
    member.addBindValue(walletId);
    member.addBindValue(m_userId);
    if (!member.exec()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ошибка: " + member.lastError().text());
        familyStatus->setVisible(true);
        return;
    }

    walletNameEdit->clear();
    attachPersonalSpending(walletId);
    inviteLinkEdit->setText("mywallet://join/" + token);
    familyStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
    familyStatus->setText("Кошелёк создан. Траты теперь общие. Отправьте ссылку партнёру");
    familyStatus->setVisible(true);
    reloadFamilyWallets(walletId);
}

void secondwindow::on_join_wallet_clicked()
{
    QString token = extractInviteToken(joinLinkEdit->text());
    if (token.isEmpty()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Вставьте ссылку-приглашение");
        familyStatus->setVisible(true);
        return;
    }

    QSqlQuery query;
    query.prepare("SELECT id, name FROM wallets WHERE invite_token = ?");
    query.addBindValue(token);
    if (!query.exec() || !query.next()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ссылка недействительна");
        familyStatus->setVisible(true);
        return;
    }

    int walletId = query.value(0).toInt();
    QString walletName = query.value(1).toString();

    QSqlQuery exists;
    exists.prepare("SELECT 1 FROM wallet_members WHERE wallet_id = ? AND user_id = ?");
    exists.addBindValue(walletId);
    exists.addBindValue(m_userId);
    exists.exec();
    if (exists.next()) {
        familyStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Вы уже участник этого кошелька");
        familyStatus->setVisible(true);
        reloadFamilyWallets(walletId);
        return;
    }

    QSqlQuery member;
    member.prepare("INSERT INTO wallet_members(wallet_id, user_id, role) VALUES(?, ?, 'member')");
    member.addBindValue(walletId);
    member.addBindValue(m_userId);
    if (!member.exec()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Ошибка: " + member.lastError().text());
        familyStatus->setVisible(true);
        return;
    }

    joinLinkEdit->clear();
    attachPersonalSpending(walletId);
    familyStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
    familyStatus->setText("Вы присоединились к кошельку «" + walletName + "». Траты общие");
    familyStatus->setVisible(true);
    reloadFamilyWallets(walletId);
}

void secondwindow::on_copy_invite_clicked()
{
    QString link = inviteLinkEdit->text().trimmed();
    if (link.isEmpty()) {
        familyStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        familyStatus->setText("Сначала создайте кошелёк или выберите его в списке");
        familyStatus->setVisible(true);
        return;
    }

    QGuiApplication::clipboard()->setText(link);
    familyStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
    familyStatus->setText("Ссылка скопирована");
    familyStatus->setVisible(true);
}

void secondwindow::on_wallet_selected()
{
    QListWidgetItem* item = walletList->currentItem();
    membersList->clear();
    if (!item) {
        membersTitle->setText("Участники");
        updateRoleButtons();
        return;
    }

    int walletId = item->data(Qt::UserRole).toInt();
    QString token = item->data(Qt::UserRole + 1).toString();
    int ownerId = item->data(Qt::UserRole + 2).toInt();
    QString walletName = item->data(Qt::UserRole + 3).toString();
    inviteLinkEdit->setText("mywallet://join/" + token);
    if (m_walletId != walletId || m_walletName != walletName) {
        m_walletId = walletId;
        m_walletName = walletName;
        updateActiveWalletLabel();
        on_reload_clicked();
        if (limitsList)
            on_reload_limits_clicked();
    }

    QSqlQuery query;
    query.prepare("SELECT u.id, u.login, IFNULL(u.name, ''), IFNULL(m.role, 'member') "
        "FROM wallet_members m "
        "JOIN users u ON u.id = m.user_id WHERE m.wallet_id = ? ORDER BY u.id");
    query.addBindValue(walletId);
    query.exec();

    int count = 0;
    while (query.next()) {
        int id = query.value(0).toInt();
        QString login = query.value(1).toString();
        QString name = query.value(2).toString().trimmed();
        QString role = query.value(3).toString();
        if (name.isEmpty())
            name = login;
        QString text = name + " (" + login + ")";
        if (id == ownerId)
            text += " — создатель";
        if (role == "admin")
            text += " [админ]";
        else
            text += " [участник]";
        QListWidgetItem* it = new QListWidgetItem(text);
        it->setData(Qt::UserRole, id);
        membersList->addItem(it);
        ++count;
    }
    membersTitle->setText(QString("Участники (%1)").arg(count));
    updateRoleButtons();
}

void secondwindow::reloadFamilyWallets(int selectId)
{
    if (selectId < 0)
        selectId = m_walletId;

    walletList->blockSignals(true);
    walletList->clear();

    QSqlQuery query;
    query.prepare("SELECT w.id, w.name, w.invite_token, w.owner_id, "
        "(SELECT COUNT(*) FROM wallet_members wm WHERE wm.wallet_id = w.id) "
        "FROM wallets w "
        "JOIN wallet_members m ON m.wallet_id = w.id "
        "WHERE m.user_id = ? ORDER BY w.id");
    query.addBindValue(m_userId);
    query.exec();

    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        QString token = query.value(2).toString();
        int ownerId = query.value(3).toInt();
        int count = query.value(4).toInt();

        QListWidgetItem* item = new QListWidgetItem(QString("%1  —  %2 чел.").arg(name).arg(count));
        item->setData(Qt::UserRole, id);
        item->setData(Qt::UserRole + 1, token);
        item->setData(Qt::UserRole + 2, ownerId);
        item->setData(Qt::UserRole + 3, name);
        walletList->addItem(item);
        if (id == selectId)
            walletList->setCurrentItem(item);
    }

    if (!walletList->currentItem() && walletList->count() > 0)
        walletList->setCurrentRow(0);

    walletList->blockSignals(false);

    if (walletList->count() == 0) {
        membersList->clear();
        inviteLinkEdit->clear();
        membersTitle->setText("Участники");
        m_walletId = 0;
        m_walletName.clear();
        updateActiveWalletLabel();
        updateRoleButtons();
        on_reload_clicked();
        return;
    }
    on_wallet_selected();
}

QString secondwindow::extractInviteToken(const QString& input) const
{
    QString text = input.trimmed();
    const QString marker = "mywallet://join/";
    int pos = text.indexOf(marker, 0, Qt::CaseInsensitive);
    if (pos >= 0)
        text = text.mid(pos + marker.size());

    int end = text.indexOf('/');
    if (end < 0)
        end = text.indexOf('?');
    if (end < 0)
        end = text.indexOf('#');
    if (end < 0)
        end = text.indexOf(' ');
    if (end >= 0)
        text = text.left(end);
    return text.trimmed();
}

QString secondwindow::spendingWhere(const QString& alias) const
{
    const QString column = alias.isEmpty() ? QString() : alias + ".";
    if (m_walletId > 0)
        return column + "wallet_id = ?";
    return "(" + column + "wallet_id IS NULL OR " + column + "wallet_id = 0) AND " + column + "user_id = ?";
}

void secondwindow::bindSpendingScope(QSqlQuery& query) const
{
    query.addBindValue(m_walletId > 0 ? m_walletId : m_userId);
}

void secondwindow::updateActiveWalletLabel()
{
    if (!activeWalletLabel)
        return;
    if (m_walletId > 0)
        activeWalletLabel->setText("Общий кошелёк: " + m_walletName);
    else
        activeWalletLabel->setText("Личные траты");
}

void secondwindow::attachPersonalSpending(int walletId)
{
    QSqlQuery query;
    query.prepare("UPDATE spending SET wallet_id = ? WHERE user_id = ? AND (wallet_id IS NULL OR wallet_id = 0)");
    query.addBindValue(walletId);
    query.addBindValue(m_userId);
    query.exec();
}

void secondwindow::on_save_limit_clicked()
{
    if (m_walletId > 0 && !currentUserIsAdmin()) {
        limitsStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        limitsStatus->setText("Ошибка 403: изменять лимиты может только админ кошелька");
        limitsStatus->setVisible(true);
        return;
    }

    QSqlQuery query;
    double summ = enterSummLimit->text().toDouble();
    QString category = categoryBoxLimit->currentData().toString();

    if (summ == 0) {
        limitsStatus->setText("Заполните все поля");
        limitsStatus->setVisible(true);
        return;
    }
    query.prepare("INSERT INTO limits(user_id,summ,category) VALUES(?,?,?) ON CONFLICT(user_id, category) DO UPDATE SET summ = excluded.summ");
    query.addBindValue(m_userId);
    query.addBindValue(summ);
    query.addBindValue(category);
    if (query.exec()) {
        limitsStatus->setText("Лимит добавлен");
        limitsStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
        limitsStatus->setVisible(true);
    }
    else {
        limitsStatus->setText("Ошибка:" + query.lastError().text());
        limitsStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        limitsStatus->setVisible(true);
    }
    enterSummLimit->clear();
    on_reload_limits_clicked();
}
void secondwindow::on_reload_limits_clicked()
{
    limitsList->clear();
    QSqlQuery query;

    if (m_walletId > 0) {
        query.prepare(
            "SELECT l.id, l.summ, l.category, l.user_id "
            "FROM limits l "
            "JOIN wallet_members wm ON wm.user_id = l.user_id "
            "WHERE wm.wallet_id = ? "
            "ORDER BY l.id");
        query.addBindValue(m_walletId);
    }
    else {
        query.prepare("SELECT id, summ, category, user_id FROM limits WHERE user_id = ?");
        query.addBindValue(m_userId);
    }
    query.exec();

    while (query.next()) {
        int id = query.value(0).toInt();
        double summ = query.value(1).toDouble();
        QString code = query.value(2).toString();
        int limitOwnerId = query.value(3).toInt();
        QString categoryName = returnCategory(code);

        QProgressBar* progresBar = new QProgressBar();
        QSqlQuery query2;
        query2.prepare("SELECT COALESCE(SUM(ABS(summ)), 0) FROM spending WHERE " + spendingWhere() +
            " AND category = ? AND date LIKE ? AND type = 0");
        bindSpendingScope(query2);
        query2.addBindValue(code);
        query2.addBindValue(QDate::currentDate().toString("yyyy-MM") + "-%");
        query2.exec();
        double allSumm = 0;
        if (query2.next())
            allSumm = query2.value(0).toDouble();

        int procent = (summ > 0) ? qRound(allSumm / summ * 100.0) : 0;
        progresBar->setRange(0, 100);
        progresBar->setValue(qMin(procent, 100));
        progresBar->setTextVisible(true);

        QString color;
        if (procent >= 100) color = "#d14545";
        else if (procent >= 80) color = "#e6a700";
        else color = "#2e7d5e";

        progresBar->setStyleSheet(QString(
            "QProgressBar { border: 1px solid #ccc; border-radius: 6px; background: #f0f0f0;"
            " text-align: center; color: %1; font-weight: bold; }"
            "QProgressBar::chunk { background-color: %1; border-radius: 6px; }").arg(color));

        QListWidgetItem* item = new QListWidgetItem(limitsList);

        QString text = QString("%1: %2 / %3  (%4%)")
            .arg(categoryName)
            .arg(allSumm, 0, 'f', 2)
            .arg(summ, 0, 'f', 2)
            .arg(procent);

        if (m_walletId > 0 && limitOwnerId != m_userId) {
            QSqlQuery uq;
            uq.prepare("SELECT IFNULL(NULLIF(name,''), login) FROM users WHERE id = ?");
            uq.addBindValue(limitOwnerId);
            if (uq.exec() && uq.next())
                text += "  — " + uq.value(0).toString();
        }

        QLabel* label = new QLabel(text);
        item->setData(Qt::UserRole, id);
        QWidget* row = new QWidget(limitsList);
        QVBoxLayout* rowLayout = new QVBoxLayout(row);
        rowLayout->addWidget(label);
        rowLayout->addWidget(progresBar);

        item->setSizeHint(row->sizeHint());
        limitsList->addItem(item);
        limitsList->setItemWidget(item, row);
    }
}

QString secondwindow::returnCategory(QString category)
{
    for (int i = 0; i < categoryBox->count(); i++) {
        if (category == categoryBox->itemData(i).toString()) {
            return categoryBox->itemText(i);
        }
    }
    return category;
}

secondwindow::~secondwindow()
{
}

void secondwindow::on_pushButton_clicked()
{
    QSqlQuery query;
    double summ = enterSumm->text().toDouble();
    QString coment = etnerText->text();
    QString date = enterDate->date().toString("yyyy-MM-dd");

    QString category = categoryBox->currentData().toString();
    if (category.isEmpty()) {
        category = categoryBox->currentText().trimmed();
    }

    if (summ == 0 || coment.isEmpty()) {
        status->setText("Заполните все поля");
        status->setVisible(true);
        return;
    }

    QString categoryCode = categoryBox->currentData().toString();
    QString categoryName = categoryBox->currentText().trimmed();

    if (categoryCode.isEmpty()) {
        QSqlQuery findCat;
        findCat.prepare("SELECT code FROM categories WHERE user_id = ? AND name = ?");
        findCat.addBindValue(m_userId);
        findCat.addBindValue(categoryName);
        if (findCat.exec() && findCat.next()) {
            categoryCode = findCat.value(0).toString();
        }
        else {
            categoryCode = categoryName;
            QSqlQuery insertCat;
            insertCat.prepare("INSERT INTO categories(user_id, name, code) VALUES(?, ?, ?)");
            insertCat.addBindValue(m_userId);
            insertCat.addBindValue(categoryName);
            insertCat.addBindValue(categoryCode);
            if (!insertCat.exec()) {
                qDebug() << "Ошибка добавления категории:" << insertCat.lastError().text();
            }
        }
    }

    qDebug() << "CategoryCode:" << categoryCode;

    QSqlQuery limitQuery;
    limitQuery.prepare("SELECT summ FROM limits WHERE user_id = ? AND category = ?");
    limitQuery.addBindValue(m_userId);
    limitQuery.addBindValue(categoryCode);

    double Summ = 0;
    if (limitQuery.exec() && limitQuery.next()) {
        Summ = limitQuery.value(0).toDouble();
    }
    else {
        qDebug() << "Ошибка или запись не найдена:" << limitQuery.lastError().text();
    }

    QSqlQuery query3;
    query3.prepare("SELECT COALESCE(SUM(ABS(summ)), 0) FROM spending WHERE " + spendingWhere() +
        " AND category = ? AND date LIKE ? AND type = 0");
    bindSpendingScope(query3);
    query3.addBindValue(categoryCode);
    query3.addBindValue(QDate::currentDate().toString("yyyy-MM") + "-%");
    query3.exec();

    double allSumm = 0;
    if (query3.next())
        allSumm = query3.value(0).toDouble();

    if (Summ > 0 && (allSumm + qAbs(summ)) > Summ) {
        QMessageBox::warning(this, "Лимит", "Лимит превышен");
    }
    query.prepare("INSERT INTO spending (user_id, wallet_id, summ, type, date, comment, category) VALUES (?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(m_userId);
    if (m_walletId > 0)
        query.addBindValue(m_walletId);
    else
        query.addBindValue(QVariant());
    query.addBindValue(summ);
    query.addBindValue(summ > 0 ? 1 : 0);
    query.addBindValue(date);
    query.addBindValue(coment);
    query.addBindValue(categoryCode);
    if (query.exec()) {
        status->setText("Операция добавлена");
        status->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500; margin-top: 15px;");
        status->setVisible(true);
        enterSumm->clear();
        etnerText->clear();
        enterDate->setDate(QDate::currentDate());
        on_reload_clicked();

        categoryBox->clear();
        QSqlQuery reloadCats;
        reloadCats.prepare("SELECT name, code FROM categories WHERE user_id = ? ORDER BY id");
        reloadCats.addBindValue(m_userId);
        reloadCats.exec();
        while (reloadCats.next()) {
            categoryBox->addItem(reloadCats.value(0).toString(), reloadCats.value(1).toString());
        }

        int idx = categoryBox->findData(categoryCode);
        if (idx != -1) categoryBox->setCurrentIndex(idx);
    }
    else {
        status->setText("Ошибка: " + query.lastError().text());
        status->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500; margin-top: 15px;");
        status->setVisible(true);
    }
}

void secondwindow::on_reload_clicked()
{
    list->clear();
    QSqlQuery query;
    query.prepare("SELECT s.id, s.date, s.summ, s.comment, s.type, s.category, IFNULL(u.name, ''), u.login "
        "FROM spending s LEFT JOIN users u ON u.id = s.user_id WHERE " + spendingWhere("s") +
        " ORDER BY s.date DESC");
    bindSpendingScope(query);
    query.exec();

    QSqlQuery query2;
    query2.prepare("SELECT id, date, summ, comment, type, category FROM spending WHERE " + spendingWhere() +
        " AND date LIKE ?");

    bindSpendingScope(query2);
    query2.addBindValue(QDate::currentDate().toString("yyyy-MM") + "-%");
    query2.exec();

    double endSumm = 0, doxodSum = 0, rasxodSum = 0;

    while (query.next()) {
        int id = query.value(0).toInt();
        QString date = query.value(1).toString();
        double summ = query.value(2).toDouble();
        QString comment = query.value(3).toString();
        int type = query.value(4).toInt();
        QString category = returnCategory(query.value(5).toString());
        QString who = query.value(6).toString().trimmed();
        if (who.isEmpty())
            who = query.value(7).toString();

        QListWidgetItem* item = new QListWidgetItem();
        item->setData(Qt::UserRole, id);
        QString text = "Дата: " + date + " Сумма: " + QString::number(summ) +
            " Комментарий: " + comment + " Категория: " + category;
        if (m_walletId > 0 && !who.isEmpty())
            text += "  Кто: " + who;
        item->setText(text);

        if (type == 1) {
            item->setForeground(QColor(46, 125, 94));

        }
        else {
            item->setForeground(QColor(209, 69, 69));

        }

        list->addItem(item);
    }
    while (query2.next()) {
        double summ = query2.value(2).toDouble();
        int type = query2.value(4).toInt();

        endSumm += summ;
        if (type == 1) {
            doxodSum += summ;
        }
        else {
            rasxodSum += summ;
        }
    }

    balance->setText(QString::number(endSumm));
    rasxod->setText(QString::number(rasxodSum));
    doxod->setText(QString::number(doxodSum));
}

void secondwindow::on_search_cliked()
{
    status->setVisible(false);
    QString comment = enterSearch->text();
    if (comment.isEmpty()) {
        status->setText("Введите данные для поиска");
        status->setVisible(true);
        return;
    }
    list->clear();
    QSqlQuery query;
    query.prepare("SELECT s.id, s.date, s.summ, s.comment, s.type, s.category, IFNULL(u.name, ''), u.login "
        "FROM spending s LEFT JOIN users u ON u.id = s.user_id WHERE " + spendingWhere("s") +
        " AND (s.comment=? OR s.summ=?) ORDER BY s.date DESC");
    bindSpendingScope(query);
    query.addBindValue(comment);
    query.addBindValue(comment.toDouble());
    query.exec();
    double endSumm = 0, doxodSum = 0, rasxodSum = 0;
    bool found = false;
    while (query.next()) {
        int id = query.value(0).toInt();
        found = true;
        QString date = query.value(1).toString();
        double summ = query.value(2).toDouble();
        QString comment = query.value(3).toString();
        int type = query.value(4).toInt();

        QString category = returnCategory(query.value(5).toString());
        QString who = query.value(6).toString().trimmed();
        if (who.isEmpty())
            who = query.value(7).toString();

        endSumm += summ;

        QListWidgetItem* item = new QListWidgetItem();
        item->setData(Qt::UserRole, id);
        QString text = "Дата: " + date + " Сумма: " + QString::number(summ) + " Комментарий: " + comment + " Категория: " + category;
        if (m_walletId > 0 && !who.isEmpty())
            text += "  Кто: " + who;
        item->setText(text);

        if (type == 1) {
            item->setForeground(QColor(46, 125, 94));
            doxodSum += summ;
        }
        else {
            item->setForeground(QColor(209, 69, 69));
            rasxodSum += summ;
        }

        list->addItem(item);
    }

    if (found != true) {
        status->setText("Траты не найдены");
        status->setVisible(true);
    }

    balance->setText(QString::number(endSumm));
    rasxod->setText(QString::number(rasxodSum));
    doxod->setText(QString::number(doxodSum));
}

void secondwindow::on_reload_2_clicked()
{
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Подтверждение удаления", "Удалить выбраную запись?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (reply != QMessageBox::Yes) {
        return;
    }

    QListWidgetItem* currentItem = list->currentItem();
    if (!currentItem) {
        status->setText("не выбран элемент");
        status->setVisible(true);
        return;
    }

    int id = currentItem->data(Qt::UserRole).toInt();
    QSqlQuery query;
    if (m_walletId > 0) {
        query.prepare("DELETE FROM spending WHERE id = ? AND wallet_id = ?");
        query.addBindValue(id);
        query.addBindValue(m_walletId);
    }
    else {
        query.prepare("DELETE FROM spending WHERE id = ? AND user_id = ?");
        query.addBindValue(id);
        query.addBindValue(m_userId);
    }

    if (query.exec()) {
        status->setText("Удалено");
        status->setVisible(true);
        on_reload_clicked();
    }
    else {
        status->setText("Ошибка удаления" + query.lastError().text());
        status->setVisible(true);
    }
}

void secondwindow::on_list_itemDoubleClicked(QListWidgetItem* item)
{
    int id = item->data(Qt::UserRole).toInt();
    editor = new redactor(m_userId, id, m_walletId, this);
    connect(editor, &QDialog::accepted, this, &secondwindow::on_reload_clicked);
    editor->show();
}

void secondwindow::on_save_reminder_clicked()
{
    m_reminderEnabled = reminderCheck->isChecked();
    m_reminderTimeValue = reminderTime->time();

    QSqlQuery query;
    query.prepare("INSERT OR REPLACE INTO reminder (user_id, enabled, remind_time) VALUES (?, ?, ?)");
    query.addBindValue(m_userId);
    query.addBindValue(m_reminderEnabled ? 1 : 0);
    query.addBindValue(m_reminderTimeValue.toString("HH:mm"));

    if (query.exec()) {
        reminderStatus->setText(m_reminderEnabled
            ? "Напоминание включено на " + m_reminderTimeValue.toString("HH:mm")
            : "Напоминание отключено");
        reminderStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
        reminderStatus->setVisible(true);
    }
    else {
        reminderStatus->setText("Ошибка сохранения: " + query.lastError().text());
        reminderStatus->setStyleSheet("color: #d14545; font-size: 14px; font-weight: 500;");
        reminderStatus->setVisible(true);
    }
}

void secondwindow::on_reload_reminder_clicked()
{
    m_reminderEnabled = false;
    m_reminderTimeValue = QTime(21, 0);

    QSqlQuery query;
    query.prepare("SELECT enabled, remind_time FROM reminder WHERE user_id = ?");
    query.addBindValue(m_userId);
    query.exec();
    if (query.next()) {
        m_reminderEnabled = query.value(0).toInt() == 1;
        m_reminderTimeValue = QTime::fromString(query.value(1).toString(), "HH:mm");
        if (!m_reminderTimeValue.isValid())
            m_reminderTimeValue = QTime(21, 0);
    }

    reminderCheck->setChecked(m_reminderEnabled);
    reminderTime->setTime(m_reminderTimeValue);

    reminderStatus->setText(m_reminderEnabled
        ? "Напоминание включено на " + m_reminderTimeValue.toString("HH:mm")
        : "Напоминание отключено");
    reminderStatus->setStyleSheet("color: #2e7d5e; font-size: 14px; font-weight: 500;");
    reminderStatus->setVisible(true);
}

void secondwindow::checkReminder()
{
    if (!m_reminderEnabled)
        return;

    QTime now = QTime::currentTime();
    if (now.hour() != m_reminderTimeValue.hour() ||
        now.minute() != m_reminderTimeValue.minute())
        return;

    if (m_lastReminderDate == QDate::currentDate())
        return;

    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM spending WHERE " + spendingWhere() + " AND type = 0 AND date = ?");
    bindSpendingScope(query);
    query.addBindValue(QDate::currentDate().toString("yyyy-MM-dd"));
    query.exec();

    int count = 0;
    if (query.next())
        count = query.value(0).toInt();

    if (count == 0) {
        m_lastReminderDate = QDate::currentDate();
        trayIcon->showMessage(
            "Мой кошелёк",
            "Сегодня вы ещё не вносили траты.\nНе забудьте зафиксировать расходы!",
            QSystemTrayIcon::Information,
            10000);
    }
}