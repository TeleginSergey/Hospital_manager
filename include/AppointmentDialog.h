#ifndef APPOINTMENTDIALOG_H
#define APPOINTMENTDIALOG_H

#include <QDialog>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>

// Forward declarations
class IPatientRepository;
class IDoctorRepository;

class AppointmentDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AppointmentDialog(QWidget *parent = nullptr);
    AppointmentDialog(int id, int patientId, int doctorId,
                    const QDateTime& dateTime, const QString& reason,
                    QWidget *parent = nullptr);
    ~AppointmentDialog();
    
    int getPatientId() const;
    int getDoctorId() const;
    QDateTime getDateTime() const;
    QString getReason() const;
    bool isEditMode() const { return m_editMode; }

private slots:
    void accept() override;

private:
    void setupUI();
    void loadPatients();
    void loadDoctors();
    
    QComboBox *m_patientCombo;
    QComboBox *m_doctorCombo;
    QDateTimeEdit *m_dateTimeEdit;
    QTextEdit *m_reasonEdit;
    QPushButton *m_okButton;
    QPushButton *m_cancelButton;
    
    bool m_editMode;
    int m_appointmentId;
    
    IPatientRepository *m_patientRepository;
    IDoctorRepository *m_doctorRepository;
};

#endif // APPOINTMENTDIALOG_H



