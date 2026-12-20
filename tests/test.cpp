#include <gtest/gtest.h>
#include "common.h"
#include <cstdio>
#include <cmath>
static Equipment motor(){return Equipment{1,"Motor",60,3,0,1};}
TEST(Equipment, Add){Database d{}; EXPECT_EQ(addEquipment(&d,motor()),OK); EXPECT_EQ(d.count,1u);}
TEST(Equipment, Duplicate){Database d{}; addEquipment(&d,motor()); EXPECT_EQ(addEquipment(&d,motor()),DUPLICATE);}
TEST(Equipment, SearchMissing){Database d{}; EXPECT_EQ(findEquipment(&d,1),-1);}
TEST(Equipment, SearchFound){Database d{}; addEquipment(&d,motor()); EXPECT_EQ(findEquipment(&d,1),0);}
TEST(Equipment, Capacity){Database d{}; for(int i=1;i<=CAP;i++){auto e=motor();e.id=i;ASSERT_EQ(addEquipment(&d,e),OK);}auto e=motor();e.id=CAP+1;EXPECT_EQ(addEquipment(&d,e),FULL);}
TEST(Validation, NegativeId){auto e=motor();e.id=-1;EXPECT_FALSE(validEquipment(&e));}
TEST(Validation, EmptyName){auto e=motor();e.name[0]=0;EXPECT_FALSE(validEquipment(&e));}
TEST(Validation, Null){EXPECT_FALSE(validEquipment(nullptr));}
TEST(Validation, TemperatureBoundary){auto e=motor();e.temperature=150;EXPECT_TRUE(validEquipment(&e));e.temperature=151;EXPECT_FALSE(validEquipment(&e));}
TEST(Validation, Nan){auto e=motor();e.vibration=NAN;EXPECT_FALSE(validEquipment(&e));}
TEST(Health, Perfect){auto e=motor();EXPECT_EQ(healthScore(&e,0),100);}
TEST(Health, Worst){auto e=motor();e.temperature=100;e.vibration=20;e.hours=2000;EXPECT_EQ(healthScore(&e,10),0);}
TEST(Health, Unmeasured){auto e=motor();e.measured=0;EXPECT_EQ(healthScore(&e,0),-1);}
TEST(Health, Boundaries){EXPECT_EQ(classify(80),HEALTHY);EXPECT_EQ(classify(79),WARNING);EXPECT_EQ(classify(60),WARNING);EXPECT_EQ(classify(59),MAINTENANCE_REQUIRED);EXPECT_EQ(classify(40),MAINTENANCE_REQUIRED);EXPECT_EQ(classify(39),CRITICAL);}
TEST(Fault, Resolve){Database d{};addEquipment(&d,motor());ASSERT_EQ(addFault(&d,1,"Noise"),OK);EXPECT_EQ(openFaults(&d,1),1);EXPECT_EQ(resolveFault(&d,1),OK);EXPECT_EQ(openFaults(&d,1),0);}
TEST(Fault, MissingEquipment){Database d{};EXPECT_EQ(addFault(&d,1,"Noise"),NOT_FOUND);}
TEST(Service, Reset){Database d{};auto e=motor();e.hours=500;addEquipment(&d,e);ASSERT_EQ(addService(&d,1,"Inspection"),OK);EXPECT_EQ(d.equipment[0].hours,0);EXPECT_EQ(d.equipment[0].measured,0);}
TEST(Storage, RoundTrip){Database d{},out{};addEquipment(&d,motor());addFault(&d,1,"Noise");ASSERT_EQ(saveDatabase(&d,"build/test.csv"),OK);EXPECT_EQ(loadDatabase(&out,"build/test.csv"),OK);EXPECT_EQ(out.count,1u);EXPECT_EQ(openFaults(&out,1),1);std::remove("build/test.csv");}
TEST(Storage, InvalidPath){Database d{};EXPECT_EQ(saveDatabase(&d,"build/nonexistent/test.csv"),IO_ERROR);}
TEST(Storage, Malformed){Database d{};FILE *f=fopen("build/bad.csv","w");ASSERT_NE(f,nullptr);fputs("bad\n",f);fclose(f);EXPECT_EQ(loadDatabase(&d,"build/bad.csv"),INVALID);std::remove("build/bad.csv");}
