#ifndef STATISTICSWIDGET_H
#define STATISTICSWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTableWidget>
QT_BEGIN_NAMESPACE
class QChartView;
QT_END_NAMESPACE

class StatisticsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StatisticsWidget(QWidget *parent = nullptr);
    void refreshStatistics();

private:
    void setupUI();
    void createCharts();
    void updatePatientStats();
    void updateDoctorStats();
    void updateAppointmentStats();
    
    QVBoxLayout *m_mainLayout;
    QHBoxLayout *m_chartsLayout;
    
    QLabel *m_totalPatientsLabel;
    QLabel *m_totalDoctorsLabel;
    QLabel *m_totalAppointmentsLabel;
    QLabel *m_todayAppointmentsLabel;
    
    QChartView *m_patientsByAgeChart;
    QChartView *m_appointmentsByDoctorChart;
    QChartView *m_specializationsChart;
};

#endif // STATISTICSWIDGET_H

