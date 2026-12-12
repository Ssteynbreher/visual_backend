#pragma once
#include <QObject>
#include <QString>
class CarModel; class RentalModel;
class StorageManager : public QObject {
    Q_OBJECT
public: explicit StorageManager(QObject *parent=nullptr); QString filePath() const;
    bool save(const CarModel &cars,const RentalModel &rentals,QString *error=nullptr) const;
    bool load(CarModel &cars,RentalModel &rentals,QString *error=nullptr) const;
    bool exportFile(const CarModel &cars,const RentalModel &rentals,const QString &path,QString *error=nullptr) const;
    bool importFile(CarModel &cars,RentalModel &rentals,const QString &path,QString *error=nullptr) const;
private: QString m_path;
};
