#ifndef MODULE5_GAS_H
#define MODULE5_GAS_H

// ============================================================
// MODULE 5: METHANE GAS MONITOR - PROTOTYPES
// ============================================================
bool loadAndAnalyzeGas(double gasReadings[][GAS_SLOTS], bool gasRepaired[][GAS_SLOTS], int failedCounts[], string gasStatuses[], bool* gasLoaded);
void repairGasRow(double row[], bool repaired[], int* outFailed);
string evaluateGasStatus(const double row[], int failedCount);
string buildGasPicture(const double row[], const bool repaired[]);
void findMostDangerousMoment(const double gasReadings[][GAS_SLOTS], int* outSection, int* outSlot, double* outMaxVal);
string getSectionGasStatus(int sectionNum, const string gasStatuses[]);
void showGasReport(const double gasReadings[][GAS_SLOTS], const bool gasRepaired[][GAS_SLOTS], const int failedCounts[], const string gasStatuses[], const string sectionNames[], bool gasLoaded);

// ============================================================
// MODULE 5: IMPLEMENTATION
// ============================================================

// Repairs -1 sensor failures in one section's 8 readings and counts how many failed.
// Parameters: row[] (8 readings), repaired[] (8 flags), outFailed (int pointer). Returns: void.
void repairGasRow(double row[], bool repaired[], int* outFailed) {
    *outFailed = 0;
    for (int t = 0; t < GAS_SLOTS; t++) {
        repaired[t] = (row[t] == GAS_FAIL_VALUE);
        if (repaired[t]) (*outFailed)++;
    }
    if (*outFailed == 0) return;

    // Find first real reading in case slot 0 failed
    double firstReal = 0.0;
    for (int t = 0; t < GAS_SLOTS; t++) {
        if (!repaired[t]) {
            firstReal = row[t];
            break;
        }
    }
    for (int t = 0; t < GAS_SLOTS; t++) {
        if (repaired[t]) {
            row[t] = (t == 0) ? firstReal : row[t - 1];
        }
    }
}

// Determines a section's gas status (SENSOR-FAIL, CLOSED, RESTRICTED, or OPEN).
// Parameters: repaired row[], failedCount. Returns: status string.
string evaluateGasStatus(const double row[], int failedCount) {
    if (failedCount >= GAS_MAX_FAILS) return "SENSOR-FAIL";

    bool hasSingleHigh = false;
    bool hasRestricted = false;
    int consecAbove = 0;
    bool hasConsecHigh = false;

    for (int t = 0; t < GAS_SLOTS; t++) {
        if (row[t] > GAS_CLOSED_SINGLE) hasSingleHigh = true;
        if (row[t] >= GAS_RESTRICTED_MIN) hasRestricted = true;
        if (row[t] > GAS_CONSEC_HIGH) {
            consecAbove++;
            if (consecAbove >= GAS_CONSEC_COUNT) hasConsecHigh = true;
        } else {
            consecAbove = 0;
        }
    }
    if (hasSingleHigh || hasConsecHigh) return "CLOSED";
    if (hasRestricted) return "RESTRICTED";
    return "OPEN";
}

// Builds the 8-character visual gas picture (., o, X, #, or f for repaired).
// Parameters: repaired row[], repaired[] flags. Returns: 8-char string.
string buildGasPicture(const double row[], const bool repaired[]) {
    string pic = "";
    for (int t = 0; t < GAS_SLOTS; t++) {
        if (repaired[t]) pic += 'f';
        else if (row[t] > GAS_CLOSED_SINGLE) pic += '#';
        else if (row[t] > GAS_CONSEC_HIGH) pic += 'X';
        else if (row[t] >= GAS_RESTRICTED_MIN) pic += 'o';
        else pic += '.';
    }
    return pic;
}

// Loads gas_log.txt into a 2D array, repairs failed readings, and computes section statuses.
// Parameters: 2D gasReadings, 2D gasRepaired, failedCounts[], gasStatuses[], gasLoaded pointer. Returns: true if loaded.
bool loadAndAnalyzeGas(double gasReadings[][GAS_SLOTS], bool gasRepaired[][GAS_SLOTS],
                       int failedCounts[], string gasStatuses[], bool* gasLoaded) {
    ifstream fin(GAS_FILE.c_str());
    if (!fin.is_open()) {
        cout << "Error: Could not open " << GAS_FILE << ".\n";
        return false;
    }
    for (int s = 0; s < NUM_SECTIONS; s++) {
        for (int t = 0; t < GAS_SLOTS; t++) {
            if (!(fin >> gasReadings[s][t])) {
                cout << "Error: Incomplete data in " << GAS_FILE << ".\n";
                fin.close();
                return false;
            }
        }
        repairGasRow(gasReadings[s], gasRepaired[s], &failedCounts[s]);
        gasStatuses[s] = evaluateGasStatus(gasReadings[s], failedCounts[s]);
    }
    fin.close();
    *gasLoaded = true;
    cout << "Gas readings loaded and analyzed from " << GAS_FILE << ".\n";
    return true;
}

// Finds the single highest reading across all sections (earliest time slot on a tie).
// Parameters: 2D gasReadings, pointer outputs for section (1..5), slot (0..7), maxVal. Returns: void.
void findMostDangerousMoment(const double gasReadings[][GAS_SLOTS], int* outSection, int* outSlot, double* outMaxVal) {
    *outSection = 1;
    *outSlot = 0;
    *outMaxVal = gasReadings[0][0];

    for (int t = 0; t < GAS_SLOTS; t++) {
        for (int s = 0; s < NUM_SECTIONS; s++) {
            if (gasReadings[s][t] > *outMaxVal) {
                *outMaxVal = gasReadings[s][t];
                *outSection = s + 1;
                *outSlot = t;
            }
        }
    }
}

// Returns the gas status of a given section number (1 to 5). Called by Modules 8, 10, and 12.
// Parameters: sectionNum (1..5), gasStatuses[]. Returns: status string.
string getSectionGasStatus(int sectionNum, const string gasStatuses[]) {
    if (sectionNum < 1 || sectionNum > NUM_SECTIONS) return "CLOSED";
    return gasStatuses[sectionNum - 1];
}

// Displays the methane monitor table (min, max, avg, failed, status, picture) and most dangerous moment.
// Parameters: gas 2D arrays, failedCounts[], gasStatuses[], sectionNames[], gasLoaded. Returns: void.
void showGasReport(const double gasReadings[][GAS_SLOTS], const bool gasRepaired[][GAS_SLOTS],
                   const int failedCounts[], const string gasStatuses[],
                   const string sectionNames[], bool gasLoaded) {
    if (!gasLoaded) {
        cout << "No gas data loaded yet.\n";
        return;
    }
    cout << "\n" << left << setw(9) << "Section" << setw(8) << "Min" << setw(8) << "Max"
         << setw(8) << "Avg" << setw(8) << "Failed" << setw(14) << "Status" << "Picture\n";
    cout << "------------------------------------------------------------------\n";

    cout << fixed << setprecision(2);
    for (int s = 0; s < NUM_SECTIONS; s++) {
        double mn = gasReadings[s][0], mx = gasReadings[s][0], sum = 0.0;
        for (int t = 0; t < GAS_SLOTS; t++) {
            if (gasReadings[s][t] < mn) mn = gasReadings[s][t];
            if (gasReadings[s][t] > mx) mx = gasReadings[s][t];
            sum += gasReadings[s][t];
        }
        double avg = sum / GAS_SLOTS;
        string pic = buildGasPicture(gasReadings[s], gasRepaired[s]);
        cout << left << setw(9) << (s + 1) << setw(8) << mn << setw(8) << mx
             << setw(8) << avg << setw(8) << failedCounts[s]
             << setw(14) << gasStatuses[s] << pic << "\n";
    }

    int bestSec = 1, bestSlot = 0;
    double bestVal = 0.0;
    findMostDangerousMoment(gasReadings, &bestSec, &bestSlot, &bestVal);
    int hour = bestSlot * GAS_SLOT_HOURS;
    string timeStr = (hour < 10 ? "0" : "") + intToString(hour) + ":00";

    cout << "\nMost dangerous moment: " << timeStr << ", reading " << bestVal
         << " in Section " << bestSec;
    if (sectionNames[bestSec - 1].length() > 0) {
        cout << " (" << sectionNames[bestSec - 1] << ")";
    }
    cout << ".\n";
}

#endif
