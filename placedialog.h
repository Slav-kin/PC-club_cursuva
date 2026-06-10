#ifndef PLACEDIALOG_H
#define PLACEDIALOG_H

#include <QDialog>
#include "databasemanager.h"

class QSpinBox;
class QComboBox;
class QLineEdit;
class QLabel;

class PlaceDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PlaceDialog(QWidget *parent = nullptr);

    // Заповнити поля для режиму редагування
    void setPlace(const PlaceFullInfo &p);

    // Отримати дані з форми
    int     placeNumber() const;
    int     tariffId()    const;
    QString placeStatus() const;
    QString cpu()         const;
    QString gpu()         const;
    QString ram()         const;
    QString storage()     const;

    bool isEditMode() const { return m_editPlaceId > 0; }
    int  editPlaceId() const { return m_editPlaceId; }

private slots:
    void onTariffChanged(int index);

private:
    QSpinBox  *numberSpin     = nullptr;
    QComboBox *tariffCombo    = nullptr;
    QComboBox *statusCombo    = nullptr;
    QLineEdit *cpuEdit        = nullptr;
    QLineEdit *gpuEdit        = nullptr;
    QLineEdit *ramEdit        = nullptr;
    QLineEdit *storageEdit    = nullptr;
    QLabel    *configHintLbl  = nullptr;

    int m_editPlaceId = 0;
};

#endif // PLACEDIALOG_H
