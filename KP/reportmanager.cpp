#include "reportmanager.h"
#include "models.h"
ReportManager::ReportManager(QObject*p):QObject(p){} void ReportManager::refresh(const RentalModel&rs){m_income=0;m_active=0;for(auto*r:rs.items()){m_income+=r->cost()+r->fineAmount();if(r->status()=="Активна")++m_active;}emit changed();} double ReportManager::totalIncome()const{return m_income;} int ReportManager::activeRentals()const{return m_active;}
