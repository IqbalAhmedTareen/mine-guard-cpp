#ifndef MODULE5_GAS_H
#define MODULE5_GAS_H

// Reads gas_log.txt into 2D array, repairs rows, and sets statuses; params: gas arrays and gasLoaded; returns: bool
bool loadGasData(double gasReadings[][GAS_SLOTS], bool gasRepaired[][GAS_SLOTS], int failedCounts[], string gasStatuses[], bool* gasLoaded);
void fixGasRow(double row[], bool repaired[], int* outFailed);
string getGasStatus(const double row[], int failedCount);
string makeGasPicture(const double row[], const bool repaired[]);
void findWorstGas(const double gasReadings[][GAS_SLOTS], int* outSection, int* outSlot, double* outMaxVal);
string sectionGasStatus(int sectionNum, const string gasStatuses[]);
// Displays gas summary table, pictures, and most dangerous moment; params: gas arrays, sectionNames, gasLoaded; returns: void
void displayGasReport(const double gasReadings[][GAS_SLOTS], const bool gasRepaired[][GAS_SLOTS], const int failedCounts[], const string gasStatuses[], const string sectionNames[], bool gasLoaded);

// Replaces -1 sensor failures in a row and counts failed slots; params: row[], repaired[], outFailed; returns: void
void fixGasRow(double row[], bool repaired[], int* outFailed) {
    *outFailed = 0;

    for (int t = 0; t < GAS_SLOTS; t++) {
        repaired[t] = (row[t] == GAS_FAIL_VALUE);
        if (repaired[t]) {
            (*outFailed)++;
        }
    }

    if (*outFailed == 0) {
        return;
    }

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

// Determines a section's gas status from repaired readings; params: row[], failedCount; returns: status string
string getGasStatus(const double row[], int failedCount) {
    if (failedCount >= GAS_MAX_FAILS) {
        return "SENSOR-FAIL";
    }

    bool hasSingleHigh = false;
    bool hasRestricted = false;
    int consecAbove = 0;
    bool hasConsecHigh = false;

    for (int t = 0; t < GAS_SLOTS; t++) {
        if (row[t] > GAS_CLOSED_SINGLE) {
            hasSingleHigh = true;
        }

        if (row[t] >= GAS_RESTRICTED_MIN) {
            hasRestricted = true;
        }

        if (row[t] > GAS_CONSEC_HIGH) {
            consecAbove++;
            if (consecAbove >= GAS_CONSEC_COUNT) {
                hasConsecHigh = true;
            }
        } else {
            consecAbove = 0;
        }
    }

    if (hasSingleHigh || hasConsecHigh) {
        return "CLOSED";
    }

    if (hasRestricted) {
        return "RESTRICTED";
    }

    return "OPEN";
}

// Builds the 8-char gas picture (., o, X, #, f); params: row[], repaired[]; returns: 8-char string
string makeGasPicture(const double row[], const bool repaired[]) {
    string pic = "";

    for (int t = 0; t < GAS_SLOTS; t++) {
        if (repaired[t]) {
            pic += 'f';
        } else if (row[t] > GAS_CLOSED_SINGLE) {
            pic += '#';
        } else if (row[t] > GAS_CONSEC_HIGH) {
            pic += 'X';
        } else if (row[t] >= GAS_RESTRICTED_MIN) {
            pic += 'o';
        } else {
            pic += '.';
        }
    }

    return pic;
}

// Reads gas_log.txt into 2D array, repairs rows, and sets statuses; params: gas arrays and gasLoaded; returns: bool
bool loadGasData(double gasReadings[][GAS_SLOTS], bool gasRepaired[][GAS_SLOTS],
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

        fixGasRow(gasReadings[s], gasRepaired[s], &failedCounts[s]);
        gasStatuses[s] = getGasStatus(gasReadings[s], failedCounts[s]);
    }

    fin.close();
    *gasLoaded = true;

    cout << "Gas readings loaded and analyzed from " << GAS_FILE << ".\n";
    return true;
}

// Finds the highest gas reading across all sections (earliest slot on tie); params: gasReadings, output pointers; returns: void
void findWorstGas(const double gasReadings[][GAS_SLOTS], int* outSection, int* outSlot, double* outMaxVal) {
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

// Returns gas status for section 1 to 5; params: sectionNum, gasStatuses[]; returns: status string
string sectionGasStatus(int sectionNum, const string gasStatuses[]) {
    if (sectionNum < 1 || sectionNum > NUM_SECTIONS) {
        return "CLOSED";
    }
    return gasStatuses[sectionNum - 1];
}

// Displays gas summary table, pictures, and most dangerous moment; params: gas arrays, sectionNames, gasLoaded; returns: void
void displayGasReport(const double gasReadings[][GAS_SLOTS], const bool gasRepaired[][GAS_SLOTS],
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
        double mn = gasReadings[s][0];
        double mx = gasReadings[s][0];
        double sum = 0.0;

        for (int t = 0; t < GAS_SLOTS; t++) {
            if (gasReadings[s][t] < mn) {
                mn = gasReadings[s][t];
            }
            if (gasReadings[s][t] > mx) {
                mx = gasReadings[s][t];
            }
            sum += gasReadings[s][t];
        }

        double avg = sum / GAS_SLOTS;
        string pic = makeGasPicture(gasReadings[s], gasRepaired[s]);

        cout << left << setw(9) << (s + 1) << setw(8) << mn << setw(8) << mx
             << setw(8) << avg << setw(8) << failedCounts[s]
             << setw(14) << gasStatuses[s] << pic << "\n";
    }

    int bestSec = 1;
    int bestSlot = 0;
    double bestVal = 0.0;
    findWorstGas(gasReadings, &bestSec, &bestSlot, &bestVal);

    int hour = bestSlot * GAS_SLOT_HOURS;
    string timeStr = (hour < 10 ? "0" : "") + numToString(hour) + ":00";

    cout << "\nMost dangerous moment: " << timeStr << ", reading " << bestVal
         << " in Section " << bestSec;

    if (sectionNames[bestSec - 1].length() > 0) {
        cout << " (" << sectionNames[bestSec - 1] << ")";
    }
    cout << ".\n";
}

#endif
