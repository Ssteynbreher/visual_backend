#pragma once
#include <QAbstractListModel>
#include "domain.h"

class CarModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles { IdRole=Qt::UserRole+1, BrandRole, ModelRole, PlateRole, RateRole, StatusRole, LabelRole };
    explicit CarModel(QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent={}) const override;
    QVariant data(const QModelIndex &index,int role) const override;
    QHash<int,QByteArray> roleNames() const override;
    void add(Car *car); Car *find(const QString &id) const; QList<Car*> items() const;
    void clear(); void changed(Car *car);
private: QList<Car*> m_items;
};

class RentalModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles { IdRole=Qt::UserRole+1, ClientRole, CarRole, StartRole, DueRole, ReturnRole, CostRole, FineRole, StatusRole, LabelRole };
    explicit RentalModel(QObject *parent=nullptr);
    int rowCount(const QModelIndex &parent={}) const override;
    QVariant data(const QModelIndex &index,int role) const override;
    QHash<int,QByteArray> roleNames() const override;
    void add(Rental *rental); Rental *find(const QString &id) const; QList<Rental*> items() const; void clear();
private: QList<Rental*> m_items;
};
