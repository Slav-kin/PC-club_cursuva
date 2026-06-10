#ifndef BOOKINGDIALOG_H
#define BOOKINGDIALOG_H

#include <QDialog>

class QComboBox;
class QDateEdit;
class QTimeEdit;
class QSpinBox;

class BookingDialog : public QDialog
{
    Q_OBJECT
public:
    explicit BookingDialog(QWidget *parent = nullptr);

    int     selectedClientId()  const;
    int     selectedPlaceId()   const;
    QString bookDateTime()      const;  // "yyyy-MM-dd HH:mm:00"
    int     bookLengthMinutes() const;  // hours * 60

private:
    QComboBox *clientCombo = nullptr;
    QComboBox *placeCombo  = nullptr;
    QDateEdit *dateEdit    = nullptr;
    QTimeEdit *timeEdit    = nullptr;
    QSpinBox  *hoursSpin   = nullptr;
};

#endif // BOOKINGDIALOG_H
