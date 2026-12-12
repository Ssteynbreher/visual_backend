#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QUrl>
#include <QQmlContext>
#include <QQuickStyle>
#include "rentalservice.h"
int main(int argc,char *argv[]){qputenv("QT_QUICK_CONTROLS_MATERIAL_THEME","Light");qputenv("QT_QUICK_CONTROLS_MATERIAL_ACCENT","#315efb");QQuickStyle::setStyle("Material");QGuiApplication app(argc,argv);app.setOrganizationName("Учебный проект");app.setApplicationName("Агентство аренды автомобилей");RentalService service;QQmlApplicationEngine engine;engine.rootContext()->setContextProperty("rentalService",&service);engine.load(QUrl(QStringLiteral("qrc:/CarRental/qml/Main.qml")));if(engine.rootObjects().isEmpty())return 1;return app.exec();}
