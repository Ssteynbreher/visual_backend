#pragma once
#include <QObject>
#include <QDate>
class RentalModel;
class ReportManager : public QObject {
    Q_OBJECT
    Q_PROPERTY(double totalIncome READ totalIncome NOTIFY changed)
    Q_PROPERTY(int activeRentals READ activeRentals NOTIFY changed)
public: explicit ReportManager(QObject *parent=nullptr); void refresh(const RentalModel &rentals);
    double totalIncome() const; int activeRentals() const;
signals: void changed();
private: double m_income=0; int m_active=0;
};
