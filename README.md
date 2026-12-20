# Maintenix
Industrial equipment health and maintenance tracking | C11 | console application.

## Problem and solution
Small workshops need a consistent way to record machine measurements and faults. Maintenix stores records locally and calculates a transparent condition score. It is an academic rule-based prototype, not validated predictive maintenance or safety software.

## Setup (Windows: use Ubuntu WSL; Linux: terminal)
Install dependencies: `sudo apt update && sudo apt install build-essential libgtest-dev git`.
From this directory run `make all`, `make run`, `make test`, `make clean`.
For sample records run `cp data/sample.csv data/records.csv` before launching (do not overwrite your own data).

## Features and architecture
Register, list, search, rename, enter measurements, record/resolve faults, record service, filter alerts, display history and export CSV. Main coordinates equipment, validation, health, maintenance, storage and report modules. Shared types and function declarations are in include/common.h; module headers expose the shared interface. Tests are in tests/; data in data/; design in docs/.

## Sample interaction
Choose 1, enter ID 1 and name Motor; choose 5, enter ID 1, temperature 65, vibration 4, hours 700. Choose 6 and record Noise for ID 1. Choose 2: score 64, WARNING. Choose 11 to export. Choose 0 to exit. A service resets hours and invalidates measurements until a new reading is entered.

## Testing and errors
20 Google Test cases cover insertion, lookup, validation, health, faults, service and storage. Invalid input returns a status; failed startup preserves the original file. Save uses a temporary file and rename on Linux. Compile flags include Wall, Wextra, Wpedantic and Werror.

## Limitations
Single user; fixed capacities; manual latest measurements only; no timestamps, sorting, trend analysis, average report or sensor integration. CSV uses restricted unquoted text (no commas/newlines). Alerts include unassessed equipment. Scores are illustrative. Google Test execution requires external dependency; not verified in authoring environment. Future: dated readings, configurable thresholds, sorting, sensor integration.

## Student and repository
Name: Tanmay Agrawal. Roll / batch: fill in. GitHub URL: fill in after creating repository. See docs for proposal and design. Review and adapt individually; acknowledge assistance according to course rules.
