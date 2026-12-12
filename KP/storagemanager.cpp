#include "storagemanager.h"
#include "models.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QSet>
static QJsonObject pack(const CarModel&cars,const RentalModel&rentals){QJsonArray ca,ra;for(auto*c:cars.items())ca.append(c->toJson());for(auto*r:rentals.items())ra.append(r->toJson());return {{"version",1},{"cars",ca},{"rentals",ra}};}
static bool writeJson(const QJsonObject&o,const QString&path,QString*error){QSaveFile f(path);if(!f.open(QIODevice::WriteOnly)){if(error)*error=f.errorString();return false;}f.write(QJsonDocument(o).toJson(QJsonDocument::Indented));if(!f.commit()){if(error)*error=f.errorString();return false;}return true;}
static bool readJson(const QString&path,QJsonObject*out,QString*error){QFile f(path);if(!f.open(QIODevice::ReadOnly)){if(error)*error=f.errorString();return false;}QJsonParseError pe;auto doc=QJsonDocument::fromJson(f.readAll(),&pe);if(pe.error!=QJsonParseError::NoError||!doc.isObject()){if(error)*error="Некорректный JSON: "+pe.errorString();return false;}*out=doc.object();if(!out->value("cars").isArray()||!out->value("rentals").isArray()){if(error)*error="Файл не содержит списки cars и rentals";return false;}return true;}
StorageManager::StorageManager(QObject*p):QObject(p){QString d=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);QDir().mkpath(d);m_path=d+"/rentals.json";} QString StorageManager::filePath()const{return m_path;}
bool StorageManager::save(const CarModel&c,const RentalModel&r,QString*e)const{return writeJson(pack(c,r),m_path,e);} bool StorageManager::load(CarModel&cars,RentalModel&rentals,QString*e)const{if(!QFile::exists(m_path))return true;return importFile(cars,rentals,m_path,e);} bool StorageManager::exportFile(const CarModel&c,const RentalModel&r,const QString&p,QString*e)const{return writeJson(pack(c,r),p,e);}
bool StorageManager::importFile(CarModel&cars,RentalModel&rentals,const QString&p,QString*e)const{
    QJsonObject o;if(!readJson(p,&o,e))return false;
    QSet<QString> carIds,plates,rentalIds;QList<Car*> parsedCars;QList<Rental*> parsedRentals;
    auto fail=[&](const QString&why){qDeleteAll(parsedCars);qDeleteAll(parsedRentals);if(e)*e=why;return false;};
    for(auto v:o["cars"].toArray()){
        auto x=v.toObject();QString id=x["id"].toString(),plate=x["plate"].toString().trimmed();double rate=x["dailyRate"].toDouble();
        if(!v.isObject()||id.isEmpty()||x["brand"].toString().trimmed().isEmpty()||x["model"].toString().trimmed().isEmpty()||plate.isEmpty()||rate<=0||carIds.contains(id)||plates.contains(plate.toCaseFolded()))return fail("Некорректная или повторяющаяся запись автомобиля");
        carIds.insert(id);plates.insert(plate.toCaseFolded());parsedCars.append(Car::fromJson(x));
    }
    for(auto v:o["rentals"].toArray()){
        auto x=v.toObject();QString id=x["id"].toString(),carId=x["carId"].toString(),status=x["status"].toString("Активна");QDate start=QDate::fromString(x["start"].toString(),Qt::ISODate),due=QDate::fromString(x["due"].toString(),Qt::ISODate);QString returned=x["return"].toString();
        if(!v.isObject()||id.isEmpty()||rentalIds.contains(id)||!carIds.contains(carId)||x["clientName"].toString().trimmed().isEmpty()||!start.isValid()||!due.isValid()||due<start||(status!="Активна"&&status!="Завершена")||(status=="Завершена"&&!QDate::fromString(returned,Qt::ISODate).isValid()))return fail("Некорректная запись аренды или ссылка на автомобиль");
        rentalIds.insert(id);parsedRentals.append(Rental::fromJson(x));
    }
    cars.clear();rentals.clear();for(auto*c:parsedCars)cars.add(c);for(auto*r:parsedRentals)rentals.add(r);return true;
}
