#pragma once
#include <QObject>
class Car; class Rental;
class ReturnObserver : public QObject {
    Q_OBJECT
public: explicit ReturnObserver(QObject *parent=nullptr); void observe(Car *car,Rental *rental);
signals: void vehicleReturned(const QString &carId);
};
