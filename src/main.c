#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
static int input(const char *prompt,char *s,size_t n){
    printf("%s",prompt); if(!fgets(s,(int)n,stdin))return 0;
    char *p=strchr(s,'\n'); if(p){*p=0;return 1;}
    int c;while((c=getchar())!='\n' && c!=EOF){} return 0;
}
static int integer(const char *prompt,int *v){char s[80],*end; if(!input(prompt,s,sizeof s))return 0;errno=0;long x=strtol(s,&end,10);if(errno || end==s || *end || x<INT_MIN || x>INT_MAX)return 0;*v=(int)x;return 1;}
static int number(const char *prompt,double *v){char s[80],*end;if(!input(prompt,s,sizeof s))return 0;errno=0;double x=strtod(s,&end);if(errno || end==s || *end || !isfinite(x))return 0;*v=x;return 1;}
static void show(const Database *db,const Equipment *e){int n=openFaults(db,e->id),s=healthScore(e,n);printf("%d | %s | score %d | %s | open faults %d\n",e->id,e->name,s,healthName(s),n);}
int main(void){
    Database db={0}; const char *path="data/records.csv";
    if(loadDatabase(&db,path)!=OK){fputs("Cannot load records; original preserved.\n",stderr);return 1;}
    for(;;){
        puts("\nMAINTENIX\n1 Register  2 List  3 Search  4 Rename  5 Measurements\n6 Add fault  7 Resolve fault  8 Service  9 Alerts  10 History\n11 Export report  12 Save  0 Exit");
        int c,id,i; Result r=INVALID; char desc[150];
        if(!integer("Choice: ",&c)){if(feof(stdin))break;puts("Invalid choice");continue;}
        if(c==0)break;
        if(c==2 || c==9){for(size_t j=0;j<db.count;++j){Equipment *e=&db.equipment[j];int s=healthScore(e,openFaults(&db,e->id));if(c==2 || s<80)show(&db,e);}continue;}
        if(c==10){for(size_t j=0;j<db.faultCount;++j){Fault *f=&db.faults[j];printf("Fault %d equipment %d %s: %s\n",f->id,f->equipmentId,f->resolved?"resolved":"open",f->description);}for(size_t j=0;j<db.serviceCount;++j){Service *s=&db.services[j];printf("Service %d equipment %d: %s\n",s->id,s->equipmentId,s->description);}continue;}
        if(c==11)r=report(&db,"data/health_report.csv");
        else if(c==12)r=saveDatabase(&db,path);
        else if(c==7){if(integer("Fault ID: ",&id))r=resolveFault(&db,id);}
        else if(c>=1 && c<=8 && integer("Equipment ID: ",&id)){
            i=findEquipment(&db,id);
            if(c==1){Equipment e={0};e.id=id;if(input("Name: ",e.name,sizeof e.name))r=addEquipment(&db,e);}
            else if(i<0)r=NOT_FOUND;
            else if(c==3){show(&db,&db.equipment[i]);continue;}
            else if(c==4){Equipment e=db.equipment[i];if(input("New name: ",e.name,sizeof e.name)&&validEquipment(&e)){db.equipment[i]=e;r=OK;}}
            else if(c==5){Equipment e=db.equipment[i];e.measured=1;if(number("Temperature C: ",&e.temperature)&&number("Vibration mm/s: ",&e.vibration)&&number("Hours since service: ",&e.hours)&&validEquipment(&e)){db.equipment[i]=e;r=OK;}}
            else if(c==6 && input("Fault description: ",desc,sizeof desc))r=addFault(&db,id,desc);
            else if(c==8 && input("Service description: ",desc,sizeof desc))r=addService(&db,id,desc);
        }
        if(r==OK && c!=11 && c!=12)r=saveDatabase(&db,path);
        const char *messages[]={"Success","Invalid input","Duplicate ID","Not found","Capacity full","File error"};puts(messages[r]);
    }
    if(saveDatabase(&db,path)!=OK){fputs("Save failed\n",stderr);return 1;}return 0;
}
