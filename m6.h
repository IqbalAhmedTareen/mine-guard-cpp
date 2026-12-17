#ifndef MODULE6_FITNESS_H
#define MODULE6_FITNESS_H

// ============================================================
// MODULE 6: WORKER FITNESS CHECK - PROTOTYPES
// ============================================================
int dateToDayOfYear(const string& d);
int calcDaysSinceMedical(const string& medDate, const string& todayDate);
void evaluateWorkerFitness(int hours, const string& medDate, const string& todayDate, int* outDays, string* outStatus, bool* outEligible);
void showFitnessReport(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount, const string& todayDate, char currentShift);

// ============================================================
// MODULE 6: IMPLEMENTATION
// ============================================================

// Converts a DDMM date string to its day number within a 365-day year (no leap years).
// Parameters: d (DDMM string). Returns: day of year (1 to 365).
int dateToDayOfYear(const string& d) {
    int day = (d[0] - '0') * 10 + (d[1] - '0');
    int month = (d[2] - '0') * 10 + (d[3] - '0');
    int doy = day;
    for (int m = 0; m < month - 1; m++) {
        doy += DAYS_IN_MONTH[m];
    }
    return doy;
}

// Calculates days elapsed since last medical check (adds 365 if medical date is later in the year).
// Parameters: medDate (DDMM), todayDate (DDMM). Returns: non-negative days elapsed.
int calcDaysSinceMedical(const string& medDate, const string& todayDate) {
    int medDOY = dateToDayOfYear(medDate);
    int todayDOY = dateToDayOfYear(todayDate);
    int diff = todayDOY - medDOY;
    if (medDOY > todayDOY) {
        diff += DAYS_IN_YEAR;
    }
    return diff;
}

// Evaluates a worker's fitness status and eligibility in exact rule order via pointer parameters.
// Parameters: hours, medDate, todayDate, pointer outputs for days, status, eligible. Returns: void.
void evaluateWorkerFitness(int hours, const string& medDate, const string& todayDate,
                           int* outDays, string* outStatus, bool* outEligible) {
    int days = calcDaysSinceMedical(medDate, todayDate);
    *outDays = days;

    if (days > MED_DUE_DAYS) {
        *outStatus = "MEDICAL-DUE";
        *outEligible = false;
    } else if (hours >= MAX_WEEKLY_HOURS) {
        *outStatus = "REST";
        *outEligible = false;
    } else if (days >= MED_SOON_MIN && days <= MED_DUE_DAYS) {
        *outStatus = "MEDICAL-SOON";
        *outEligible = true;
    } else {
        *outStatus = "FIT";
        *outEligible = true;
    }
}

// Displays every worker's fitness table and a per-skill eligible/blocked summary for the current shift.
// Parameters: worker dynamic arrays (const pointers), workerCount, todayDate, currentShift. Returns: void.
void showFitnessReport(const string* wTags, const string* wNames, const char* wShifts,
                       const int* wSkills, const int* wHours, const string* wMedDates,
                       int workerCount, const string& todayDate, char currentShift) {
    if (workerCount == 0) {
        cout << "No workers loaded. Load workers.txt first.\n";
        return;
    }

    int eligBySkill[NUM_SKILLS] = {0, 0, 0, 0, 0};
    int blockBySkill[NUM_SKILLS] = {0, 0, 0, 0, 0};

    cout << "\n" << left << setw(16) << "Tag" << setw(20) << "Name"
         << setw(7) << "Shift" << setw(10) << "Skill"
         << setw(7) << "Days" << setw(7) << "Hours"
         << setw(14) << "Status" << "Result\n";
    cout << "------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < workerCount; i++) {
        int days = 0;
        string status = "";
        bool eligible = false;
        evaluateWorkerFitness(wHours[i], wMedDates[i], todayDate, &days, &status, &eligible);

        cout << left << setw(16) << wTags[i] << setw(20) << underscoresToSpaces(wNames[i])
             << setw(7) << wShifts[i] << setw(10) << SKILL_NAMES[wSkills[i] - 1]
             << setw(7) << days << setw(7) << wHours[i]
             << setw(14) << status << (eligible ? "ELIGIBLE" : "BLOCKED") << "\n";

        if (wShifts[i] == currentShift) {
            if (eligible) eligBySkill[wSkills[i] - 1]++;
            else blockBySkill[wSkills[i] - 1]++;
        }
    }

    cout << "\n--- Shift " << currentShift << " Summary by Skill ---\n";
    cout << left << setw(12) << "Skill" << setw(12) << "Eligible" << "Blocked\n";
    cout << "----------------------------------\n";
    for (int k = 0; k < NUM_SKILLS; k++) {
        cout << left << setw(12) << SKILL_NAMES[k] << setw(12) << eligBySkill[k] << blockBySkill[k] << "\n";
    }
}

#endif
