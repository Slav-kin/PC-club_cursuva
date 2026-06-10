#ifndef CLIENTDIALOG_H
#define CLIENTDIALOG_H

#include <QDialog>
#include "databasemanager.h"

class QLineEdit;
class QComboBox;

class ClientDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ClientDialog(QWidget *parent = nullptr);

    // Налаштувати під редагування. Якщо не викликати — режим "Додати".
    void setClient(const ClientInfo &c);

    // Зібрати дані з форми
    ClientInfo client() const;

private:
    QLineEdit *firstNameEdit  = nullptr;
    QLineEdit *lastNameEdit   = nullptr;
    QLineEdit *nicknameEdit   = nullptr;
    QLineEdit *phoneEdit      = nullptr;
    QLineEdit *emailEdit      = nullptr;
    QLineEdit *balanceEdit    = nullptr;
    QComboBox *statusCombo    = nullptr;

    int editingId = 0;   // 0 = режим "Додати"
};

#endif // CLIENTDIALOG_H
