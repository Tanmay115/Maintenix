#include "maintenance.h"
#include <string.h>
Result addFault(Database *db, int id, const char *description) {
    if (!db || !validText(description, 150)) return INVALID;
    if (findEquipment(db,id)<0) return NOT_FOUND;
    if (db->faultCount>=LOG_CAP) return FULL;
    Fault f = {0}; f.id=(int)db->faultCount+1; f.equipmentId=id;
    strcpy(f.description,description); db->faults[db->faultCount++]=f; return OK;
}
Result resolveFault(Database *db, int faultId) {
    if (!db) return INVALID;
    for(size_t i=0;i<db->faultCount;++i) if(db->faults[i].id==faultId) {db->faults[i].resolved=1; return OK;}
    return NOT_FOUND;
}
Result addService(Database *db,int id,const char *description) {
    if (!db || !validText(description,150)) return INVALID;
    int i=findEquipment(db,id); if(i<0) return NOT_FOUND;
    if(db->serviceCount>=LOG_CAP) return FULL;
    Service s={0}; s.id=(int)db->serviceCount+1; s.equipmentId=id;
    strcpy(s.description,description); db->services[db->serviceCount++]=s;
    db->equipment[i].hours=0; db->equipment[i].measured=0; return OK;
}
int openFaults(const Database *db,int id) {
    int n=0; if(!db) return -1;
    for(size_t i=0;i<db->faultCount;++i) if(db->faults[i].equipmentId==id && !db->faults[i].resolved) ++n;
    return n;
}
