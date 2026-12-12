#pragma once
#include <QObject>
#include <QSortFilterProxyModel>
#include "models.h"
#include "storagemanager.h"
#include "returnobserver.h"
#include "reportmanager.h"
class PricingStrategy { public: virtual ~PricingStrategy()=default; virtual double calculate(double dailyRate,int days)const=0; };
class DailyPricing : public PricingStrategy { public: double calculate(double rate,int days)const override; };
class RentalService : public QObject {
    Q_OBJECT
    Q_PROPERTY(CarModel* cars READ cars CONSTANT)
    Q_PROPERTY(RentalModel* rentals READ rentals CONSTANT)
    Q_PROPERTY(QSortFilterProxyModel* activeRentals READ activeRentals CONSTANT)
    Q_PROPERTY(ReportManager* reports READ reports CONSTANT)
    Q_PROPERTY(QString search READ search WRITE setSearch NOTIFY searchChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)
public: explicit RentalService(QObject *parent=nullptr); CarModel*cars(); RentalModel*rentals(); QSortFilterProxyModel*activeRentals(); ReportManager*reports(); QString search()const; void setSearch(const QString&); QString statusMessage()const;
    Q_INVOKABLE bool addCar(const QString&brand,const QString&model,const QString&plate,double rate);
    Q_INVOKABLE bool createRental(const QString&carId,const QString&client,const QString&phone,const QString&start,const QString&due);
    Q_INVOKABLE bool returnRental(const QString&rentalId,const QString&date);
    Q_INVOKABLE void exportData(const QString&path); Q_INVOKABLE void importData(const QString&path);
    Q_INVOKABLE QString carSearchText(const QString&brand,const QString&date,const QString&client)const;
    Q_INVOKABLE QString visibleRentalStatus(const QString&status)const;
    Q_INVOKABLE QString exportPath() const;
    Q_INVOKABLE bool importDefault();
    Q_INVOKABLE bool exportDefault();
signals: void searchChanged(); void statusMessageChanged(); void dataChanged();
private: void persist(); void message(const QString&); CarModel m_cars; RentalModel m_rentals; QSortFilterProxyModel m_activeRentals; StorageManager m_storage; ReturnObserver m_observer; ReportManager m_reports; DailyPricing m_pricing; QString m_search,m_message;
};
