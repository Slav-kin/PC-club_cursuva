#ifndef TARIFDIALOG_H
#define TARIFDIALOG_H

#include <QDialog>
#include <QStringList>
#include "databasemanager.h"

class QLineEdit;
class QDoubleSpinBox;
class QVBoxLayout;
class QPushButton;

class TarifDialog : public QDialog
{
    Q_OBJECT
public:
    explicit TarifDialog(QWidget *parent = nullptr);
    void setTariff(const TariffInfo &t);  // режим редагування

    QString     keyName()     const;  // внутрішній ключ (тільки для нових)
    QString     displayName() const;
    double      price()       const;
    QStringList features()    const;  // список рядків

    bool isEditMode()  const { return m_editId > 0; }
    int  editTariffId() const { return m_editId; }

private slots:
    void addFeatureRow(const QString &text = {});
    void removeFeatureRow(QWidget *row);

private:
    QLineEdit       *keyEdit         = nullptr;
    QLineEdit       *displayNameEdit = nullptr;
    QDoubleSpinBox  *priceSpin       = nullptr;
    QVBoxLayout     *featuresLayout  = nullptr;
    QPushButton     *addFeatureBtn   = nullptr;
    QWidget         *featuresWidget  = nullptr;

    int m_editId = 0;
};

#endif // TARIFDIALOG_H
