#include "StatisticsWidget.h"
#include "DatabaseManager.h"
#include <QSqlQuery>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QGroupBox>
#include <QGridLayout>
#include <QPainter>
#include <QDate>
#include <QDateTime>
#include <QMap>
#include <QStringList>

StatisticsWidget::StatisticsWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void StatisticsWidget::setupUI()
{
    m_mainLayout = new QVBoxLayout(this);

    QHBoxLayout *statsLayout = new QHBoxLayout();
    m_totalPatientsLabel = new QLabel("Пациентов: 0", this);
    m_totalDoctorsLabel = new QLabel("Врачей: 0", this);
    m_totalAppointmentsLabel = new QLabel("Записей: 0", this);
    m_todayAppointmentsLabel = new QLabel("Сегодня: 0", this);
    
    m_totalPatientsLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
    m_totalDoctorsLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
    m_totalAppointmentsLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
    m_todayAppointmentsLabel->setStyleSheet("font-size: 14px; font-weight: bold;");
    
    statsLayout->addWidget(m_totalPatientsLabel);
    statsLayout->addWidget(m_totalDoctorsLabel);
    statsLayout->addWidget(m_totalAppointmentsLabel);
    statsLayout->addWidget(m_todayAppointmentsLabel);
    statsLayout->addStretch();
    
    m_mainLayout->addLayout(statsLayout);
    
    // Графики
    m_chartsLayout = new QHBoxLayout();
    m_mainLayout->addLayout(m_chartsLayout);
    
    m_mainLayout->addStretch();
    
    // Не обновляем статистику при создании, только после подключения к БД
    // refreshStatistics();
}

void StatisticsWidget::refreshStatistics()
{
    DatabaseManager& db = DatabaseManager::getInstance();
    if (!db.isConnected()) {
        // Если БД не подключена, просто очищаем статистику
        m_totalPatientsLabel->setText("Пациентов: 0");
        m_totalDoctorsLabel->setText("Врачей: 0");
        m_totalAppointmentsLabel->setText("Записей: 0");
        m_todayAppointmentsLabel->setText("Сегодня: 0");
        return;
    }
    
    updatePatientStats();
    updateDoctorStats();
    updateAppointmentStats();
    createCharts();
}

void StatisticsWidget::updatePatientStats()
{
    DatabaseManager& db = DatabaseManager::getInstance();
    QSqlQuery query = db.getPatients();
    
    int count = 0;
    while (query.next()) {
        count++;
    }
    
    m_totalPatientsLabel->setText(QString("Пациентов: %1").arg(count));
}

void StatisticsWidget::updateDoctorStats()
{
    DatabaseManager& db = DatabaseManager::getInstance();
    QSqlQuery query = db.getDoctors();
    
    int count = 0;
    while (query.next()) {
        count++;
    }
    
    m_totalDoctorsLabel->setText(QString("Врачей: %1").arg(count));
}

void StatisticsWidget::updateAppointmentStats()
{
    DatabaseManager& db = DatabaseManager::getInstance();
    QSqlQuery query = db.getAppointments();
    
    int total = 0;
    int today = 0;
    QDate todayDate = QDate::currentDate();
    
    while (query.next()) {
        total++;
        QDateTime appointmentDate = query.value("appointment_date").toDateTime();
        if (appointmentDate.date() == todayDate) {
            today++;
        }
    }
    
    m_totalAppointmentsLabel->setText(QString("Записей: %1").arg(total));
    m_todayAppointmentsLabel->setText(QString("Сегодня: %1").arg(today));
}

void StatisticsWidget::createCharts()
{
    // Очистить старые графики
    QLayoutItem* item;
    while ((item = m_chartsLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    DatabaseManager& db = DatabaseManager::getInstance();
    
    // График записей по врачам
    QSqlQuery appointmentsQuery = db.getAppointments();
    QMap<QString, int> doctorAppointments;
    
    while (appointmentsQuery.next()) {
        QString doctorName = appointmentsQuery.value("doctor_name").toString();
        if (!doctorName.isEmpty()) {
            doctorAppointments[doctorName]++;
        }
    }
    
    if (!doctorAppointments.isEmpty()) {
        QBarSeries *series = new QBarSeries();
        QBarSet *set = new QBarSet("Записи");
        
        QStringList categories;
        for (auto it = doctorAppointments.begin(); it != doctorAppointments.end(); ++it) {
            *set << it.value();
            categories << it.key();
        }
        
        series->append(set);
        
        QChart *chart = new QChart();
        chart->addSeries(series);
        chart->setTitle("Записи по врачам");
        chart->setAnimationOptions(QChart::SeriesAnimations);
        
        QBarCategoryAxis *axisX = new QBarCategoryAxis();
        axisX->append(categories);
        chart->addAxis(axisX, Qt::AlignBottom);
        series->attachAxis(axisX);
        
        QValueAxis *axisY = new QValueAxis();
        chart->addAxis(axisY, Qt::AlignLeft);
        series->attachAxis(axisY);
        
        QChartView *chartView = new QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        chartView->setMinimumSize(400, 300);
        
        m_chartsLayout->addWidget(chartView);
    }
    
    // График специализаций
    QSqlQuery doctorsQuery = db.getDoctors();
    QMap<QString, int> specializations;
    
    while (doctorsQuery.next()) {
        QString spec = doctorsQuery.value("specialization").toString();
        specializations[spec]++;
    }
    
    if (!specializations.isEmpty()) {
        QPieSeries *pieSeries = new QPieSeries();
        
        for (auto it = specializations.begin(); it != specializations.end(); ++it) {
            QPieSlice *slice = pieSeries->append(it.key(), it.value());
            slice->setLabelVisible(true);
        }
        
        QChart *chart = new QChart();
        chart->addSeries(pieSeries);
        chart->setTitle("Врачи по специализациям");
        chart->setAnimationOptions(QChart::SeriesAnimations);
        chart->legend()->setAlignment(Qt::AlignRight);
        
        QChartView *chartView = new QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        chartView->setMinimumSize(400, 300);
        
        m_chartsLayout->addWidget(chartView);
    }
}

