# Detailed design
## Architecture
See architecture.svg and flowchart.svg. Main owns Database and coordinates six implementation modules. Common header defines public contracts; module headers include it.

## Data dictionary
Equipment: id int positive unique; name char[50] nonempty, no comma/newline; temperature double finite 0–150 C; vibration double finite 0–50 mm/s; hours double finite 0–1000000 since service; measured int 0/1. Fault: sequential id, existing equipmentId, resolved 0/1, description char[150]. Service: sequential id, existing equipmentId, description char[150]. Database: arrays of 100 equipment and 500 each faults/services, size_t counts within capacities. Health enum HEALTHY/WARNING/MAINTENANCE_REQUIRED/CRITICAL. Result enum OK/INVALID/DUPLICATE/NOT_FOUND/FULL/IO_ERROR.

## Function contracts
See include/common.h for exact prototypes. Database pointers must refer to initialized valid storage; output changes only on successful insertion/load. validText and validEquipment return boolean; findEquipment returns index or -1; addEquipment validates, checks duplicates and capacity. addFault and addService require existing equipment and valid description, return Result; resolveFault requires existing fault ID; openFaults counts unresolved faults or -1 on null database. healthScore returns rounded 0–100 or -1 for invalid/unmeasured; classify expects valid score; healthName returns UNASSESSED for invalid score. loadDatabase reads into temporary database and replaces destination only on success; saveDatabase writes temporary file then renames; report exports score and status. All storage functions return Result.

## Algorithm
Penalty = min(30,max(0,(temperature-60)*1.5)) + min(30,max(0,(vibration-3)*6)) + min(25,hours/40) + min(15,openFaults*5). Score = round(100-penalty). Healthy >=80; warning >=60; maintenance >=40; otherwise critical. Illustrative thresholds only. Service invalidates previous readings; faults remain open until explicitly resolved.

## Validation and errors
Console uses bounded fgets, strtol and strtod, rejects overflow, nonfinite numbers and trailing characters. Invalid menu choices return to menu. Text excludes comma and line breaks. File records are checked for field count, IDs, ranges and relationships. Missing storage is empty; other open/read/write errors reported. Fixed capacities avoid allocation failures. On save failure, changes remain in memory and user can retry.

## File plan
records.csv: tagged records E,id,name,temp,vibration,hours,measured; F,id,equipmentId,resolved,description; S,id,equipmentId,description. Equipment records precede logs. Read on startup, save on mutations and exit. sample.csv is demonstration input. health_report.csv generated on request. Files are text; no quoted fields. All paths relative to repository root.

## Unit test plan
See tests/test.cpp: add success, duplicate, missing/found search, capacity, invalid ID, empty name, null, temperature boundary, NaN, perfect/worst score, unmeasured, classification boundaries, fault resolution, missing equipment, service reset, round-trip storage, invalid path, malformed file. Expected outcomes are asserted independently. Temporary test files are removed.

## Verification and reflection
Build and console smoke test completed in authoring environment. Google Test library unavailable there; run make test locally. Student should record actual challenges, results and learning after adapting and testing. Git commits must reflect actual development, not fabricated history.
