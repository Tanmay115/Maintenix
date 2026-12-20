#include "storage.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
Result saveDatabase(const Database *db,const char *path) {
    if(!db || !path) return INVALID;
    char tmp[512]; int n=snprintf(tmp,sizeof tmp,"%s.tmp",path);
    if(n<0 || (size_t)n>=sizeof tmp) return INVALID;
    FILE *f=fopen(tmp,"w"); if(!f) return IO_ERROR;
    int ok=1;
    for(size_t i=0;i<db->count;++i) {const Equipment *e=&db->equipment[i]; if(fprintf(f,"E,%d,%s,%.17g,%.17g,%.17g,%d\n",e->id,e->name,e->temperature,e->vibration,e->hours,e->measured)<0) ok=0;}
    for(size_t i=0;i<db->faultCount;++i) {const Fault *x=&db->faults[i]; if(fprintf(f,"F,%d,%d,%d,%s\n",x->id,x->equipmentId,x->resolved,x->description)<0) ok=0;}
    for(size_t i=0;i<db->serviceCount;++i) {const Service *x=&db->services[i]; if(fprintf(f,"S,%d,%d,%s\n",x->id,x->equipmentId,x->description)<0) ok=0;}
    if(fclose(f)!=0) ok=0;
    if(!ok || rename(tmp,path)!=0) {remove(tmp); return IO_ERROR;} return OK;
}
Result loadDatabase(Database *db,const char *path) {
    if(!db || !path) return INVALID;
    FILE *f=fopen(path,"r"); if(!f) {if(errno==ENOENT){memset(db,0,sizeof *db);return OK;}return IO_ERROR;}
    Database d={0}; char line[512]; Result r=OK;
    while(fgets(line,sizeof line,f)) {
        size_t len=strlen(line); if(!len || line[len-1]!='\n'){r=INVALID;break;} line[len-1]=0;
        Equipment e={0}; Fault x={0}; Service s={0}; int end=0;
        if(line[0]=='E' && sscanf(line,"E,%d,%49[^,],%lf,%lf,%lf,%d%n",&e.id,e.name,&e.temperature,&e.vibration,&e.hours,&e.measured,&end)==6 && line[end]==0) r=addEquipment(&d,e);
        else if(line[0]=='F' && sscanf(line,"F,%d,%d,%d,%149[^\n]%n",&x.id,&x.equipmentId,&x.resolved,x.description,&end)==4 && line[end]==0 && x.id==(int)d.faultCount+1 && (x.resolved==0 || x.resolved==1)) {r=addFault(&d,x.equipmentId,x.description);if(r==OK && x.resolved) r=resolveFault(&d,x.id);}
        else if(line[0]=='S' && sscanf(line,"S,%d,%d,%149[^\n]%n",&s.id,&s.equipmentId,s.description,&end)==3 && line[end]==0 && s.id==(int)d.serviceCount+1 && d.serviceCount<LOG_CAP && findEquipment(&d,s.equipmentId)>=0 && validText(s.description,150)) d.services[d.serviceCount++]=s;
        else r=INVALID;
        if(r!=OK) break;
    }
    if(ferror(f)) r=IO_ERROR;
    if(fclose(f)!=0) r=IO_ERROR;
    if(r==OK) *db=d;
    return r;
}
