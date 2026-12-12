#pragma once
#include <QObject>
#include <QDate>
#include <QJsonObject>

class Car : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString id READ id CONSTANT)
    Q_PROPERTY(QString brand READ brand CONSTANT)
    Q_PROPERTY(QString model READ model CONSTANT)
    Q_PROPERTY(QString plate READ plate CONSTANT)
    Q_PROPERTY(double dailyRate READ dailyRate CONSTANT)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
public:
    Car(QString id, QString brand, QString model, QString plate, double dailyRate, QObject *parent=nullptr);
    QString id() const; QString brand() const; QString model() const; QString plate() const;
    double dailyRate() const; QString status() const;
    void setStatus(const QString &status);
    QJsonObject toJson() const; static Car *fromJson(const QJsonObject &o);
signals: void statusChanged();
private: QString m_id,m_brand,m_model,m_plate,m_status="Доступен"; double m_dailyRate;
};

class User : public QObject {
    Q_OBJECT
public:
    User(QString name, QString phone, QString role, QObject *parent=nullptr);
    QString name() const; QString phone() const; QString role() const;
    QJsonObject toJson() const; static User *fromJson(const QJsonObject &o);
private: QString m_name,m_phone,m_role;
};

class Fine : public QObject {
    Q_OBJECT
    Q_PROPERTY(double amount READ amount CONSTANT)
    Q_PROPERTY(int overdueDays READ overdueDays CONSTANT)
public:
    Fine(int overdueDays, double amount, QObject *parent=nullptr);
    int overdueDays() const; double amount() const;
    QJsonObject toJson() const; static Fine *fromJson(const QJsonObject &o);
private: int m_days; double m_amount;
};

class Rental : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString id READ id CONSTANT)
    Q_PROPERTY(QString clientName READ clientName CONSTANT)
    Q_PROPERTY(QString carLabel READ carLabel CONSTANT)
    Q_PROPERTY(QString startDate READ startDate CONSTANT)
    Q_PROPERTY(QString dueDate READ dueDate CONSTANT)
    Q_PROPERTY(QString returnDate READ returnDate CONSTANT)
    Q_PROPERTY(double cost READ cost CONSTANT)
    Q_PROPERTY(double fineAmount READ fineAmount CONSTANT)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
public:
    Rental(QString id, QString carId, QString carLabel, QString clientName, QString phone,
           QDate start, QDate due, double cost, QObject *parent=nullptr);
    QString id() const; QString carId() const; QString carLabel() const; QString clientName() const;
    QString phone() const; QString startDate() const; QString dueDate() const; QString returnDate() const;
    double cost() const; double fineAmount() const; QString status() const;
    void close(const QDate &date, double fine); QJsonObject toJson() const;
    static Rental *fromJson(const QJsonObject &o);
signals:
    void statusChanged();
private:
    QString m_id,m_carId,m_carLabel,m_client,m_phone,m_returnDate,m_status="Активна";
    QDate m_start,m_due; double m_cost=0,m_fine=0;
};
