#include "returnobserver.h"
#include "domain.h"
ReturnObserver::ReturnObserver(QObject*p):QObject(p){}
void ReturnObserver::observe(Car*car,Rental*rental){if(car&&rental){car->setStatus("Доступен");emit vehicleReturned(car->id());}}
