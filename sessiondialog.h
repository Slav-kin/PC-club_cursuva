#ifndef SESSIONDIALOG_H
#define SESSIONDIALOG_H

#include <QDialog>

class QComboBox;
class QLabel;

class SessionDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SessionDialog(QWidget *parent = nullptr);

    int     selectedClientId()   const;
    int     selectedPlaceId()    const;
    int     selectedTariffId()   const;
    QString selectedGameAccount() const;  // "own" / "club"

private slots:
    void onPlaceChanged(int index);

private:
    QComboBox *clientCombo  = nullptr;
    QComboBox *placeCombo   = nullptr;
    QLabel    *tariffInfo   = nullptr;
    QComboBox *accountCombo = nullptr;
};

#endif // SESSIONDIALOG_H
