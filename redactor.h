#ifndef REDACTOR_H
#define REDACTOR_H

#include <QDialog>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QComboBox>
#include <QDateEdit>
class redactor : public QDialog
{
    Q_OBJECT

public:
    explicit redactor(int userId, int recordId, int walletId = 0, QWidget *parent = nullptr);
    ~redactor();

private slots:
    void on_saveButton_clicked();

private:
    int m_userId;
    int m_recordId;
    int m_walletId;

    //QLineEdit *enterDate;
    QDateEdit *enterDate;
    QLineEdit *enterSumm;
    QLineEdit *etnerText;
    QPushButton *saveButton;
    QComboBox *categoryBox;
};

#endif // REDACTOR_H