#ifndef SECONDWINDOW_H
#define SECONDWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QStatusBar>
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QIntValidator>
#include <QComboBox>
#include <QMessageBox>
#include <redactor.h>
#include <QStackedWidget>
#include <QDateEdit>
#include <QCheckBox>
#include <QTimeEdit>
#include <QTimer>
#include <QTime>
#include <QDoubleValidator>
#include <QSystemTrayIcon>
#include <QIcon>

class secondwindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit secondwindow(int userId, QString userLogin, QWidget* parent = nullptr);
    ~secondwindow();

private slots:
    void on_pushButton_clicked();
    void on_reload_clicked();
    void on_reload_2_clicked();
    void on_list_itemDoubleClicked(QListWidgetItem* item);
    void on_search_cliked();
    void on_save_limit_clicked();
    void on_reload_limits_clicked();
    QString returnCategory(QString category);
    void on_save_reminder_clicked();
    void on_reload_reminder_clicked();
    void checkReminder();
    void on_create_wallet_clicked();
    void on_join_wallet_clicked();
    void on_copy_invite_clicked();
    void on_wallet_selected();
    void reloadFamilyWallets(int selectId = -1);
    QString extractInviteToken(const QString& input) const;
    QString spendingWhere(const QString& alias = QString()) const;
    void bindSpendingScope(QSqlQuery& query) const;
    void updateActiveWalletLabel();
    void attachPersonalSpending(int walletId);

    bool isWalletAdmin(int walletId) const;
    bool currentUserIsAdmin() const;
    void on_delete_wallet_clicked();
    void on_make_admin_clicked();
    void on_remove_admin_clicked();
    void updateRoleButtons();

private:
    int m_userId;
    int m_walletId;
    QString m_userLogin;
    QString m_walletName;
    QLabel* activeWalletLabel;

    QListWidget* list;
    QLineEdit* enterSumm;
    QLineEdit* etnerText;
    QDateEdit* enterDate;
    QPushButton* pushButton;
    QPushButton* reload;
    QPushButton* reload_2;
    QLabel* balance;
    QLabel* rasxod;
    QLabel* doxod;
    QStatusBar* statusbar;
    QLabel* status;
    redactor* editor;
    QSqlDatabase db;
    QLineEdit* enterSearch;
    QPushButton* searchButton;
    QComboBox* categoryBox;
    QMessageBox* messageBox;
    QStackedWidget* stackedWidget;
    QWidget* sidebar;

    QLineEdit* enterSummLimit;
    QComboBox* categoryBoxLimit;
    QListWidget* limitsList;
    QLabel* limitsStatus;
    QPushButton* saveLimitBtn;
    QPushButton* reloadLimitBtn;
    QWidget* mainPage;
    QWidget* limitPage;

    QPushButton* mainPage_button;
    QPushButton* limitPage_button;

    QWidget* reminderPage;
    QPushButton* reminderPage_button;
    QCheckBox* reminderCheck;
    QTimeEdit* reminderTime;
    QPushButton* saveReminderBtn;
    QPushButton* reloadReminderBtn;
    QLabel* reminderStatus;
    QTimer* reminderTimer;
    bool m_reminderEnabled;
    QTime m_reminderTimeValue;
    QDate m_lastReminderDate;

    QSystemTrayIcon* trayIcon;

    QWidget* familyPage;
    QPushButton* familyPage_button;
    QLineEdit* walletNameEdit;
    QLineEdit* inviteLinkEdit;
    QLineEdit* joinLinkEdit;
    QListWidget* walletList;
    QListWidget* membersList;
    QLabel* membersTitle;
    QLabel* familyStatus;

    QPushButton* makeAdminBtn;
    QPushButton* removeAdminBtn;
    QPushButton* deleteWalletBtn;
};

#endif // SECONDWINDOW_H