#include "report.h"
#include <stdio.h>
Result report(const Database *db,const char *path) {
    if(!db || !path) return INVALID;
    FILE *f=fopen(path,"w"); if(!f) return IO_ERROR;
    int ok=fprintf(f,"id,name,score,status,open_faults\n")>=0;
    for(size_t i=0;i<db->count;++i){const Equipment *e=&db->equipment[i];int n=openFaults(db,e->id),s=healthScore(e,n);if(fprintf(f,"%d,%s,%d,%s,%d\n",e->id,e->name,s,healthName(s),n)<0)ok=0;}
    if(fclose(f)!=0)ok=0;
    return ok?OK:IO_ERROR;
}
