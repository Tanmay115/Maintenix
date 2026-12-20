#ifndef COMMON_H
#define COMMON_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
#define CAP 100
#define LOG_CAP 500
#define NAME 50
typedef enum { OK, INVALID, DUPLICATE, NOT_FOUND, FULL, IO_ERROR } Result;
typedef enum { HEALTHY, WARNING, MAINTENANCE_REQUIRED, CRITICAL } Health;
typedef struct { int id; char name[NAME]; double temperature, vibration, hours; int measured; } Equipment;
typedef struct { int id, equipmentId, resolved; char description[150]; } Fault;
typedef struct { int id, equipmentId; char description[150]; } Service;
typedef struct { Equipment equipment[CAP]; Fault faults[LOG_CAP]; Service services[LOG_CAP]; size_t count, faultCount, serviceCount; } Database;
int validText(const char *s, size_t limit);
int validEquipment(const Equipment *e);
int findEquipment(const Database *db, int id);
Result addEquipment(Database *db, Equipment e);
Result addFault(Database *db, int id, const char *description);
Result resolveFault(Database *db, int faultId);
Result addService(Database *db, int id, const char *description);
int openFaults(const Database *db, int id);
int healthScore(const Equipment *e, int faults);
Health classify(int score);
const char *healthName(int score);
Result loadDatabase(Database *db, const char *path);
Result saveDatabase(const Database *db, const char *path);
Result report(const Database *db, const char *path);
#ifdef __cplusplus
}
#endif
#endif
