#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QDateEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>

class PatientDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PatientDialog(QWidget *parent = nullptr);
    PatientDialog(int id, const QString& name, const QDate& birthDate,
                 const QString& phone, const QString& address,
                 QWidget *parent = nullptr);
    
    QString getName() const;
    QDate getBirthDate() const;
    QString getPhone() const;
    QString getAddress() const;
    bool isEditMode() const { return m_editMode; }

private slots:
    void accept() override;

private:
    void setupUI();
    
    QLineEdit *m_nameEdit;
    QDateEdit *m_birthDateEdit;
    QLineEdit *m_phoneEdit;
    QLineEdit *m_addressEdit;
    QPushButton *m_okButton;
    QPushButton *m_cancelButton;
    
    bool m_editMode;
    int m_patientId;
};

#endif // PATIENTDIALOG_H



