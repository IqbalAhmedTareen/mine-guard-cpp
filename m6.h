#ifndef MODULE6_FITNESS_H
#define MODULE6_FITNESS_H

int dayOfYear(const string& d);
int daysSinceMedical(const string& medDate, const string& todayDate);
// Evaluates worker fitness status and eligibility via pointers; params: hours, medDate, todayDate, outputs; returns: void
void checkWorkerFitness(int hours, const string& medDate, const string& todayDate, int* outDays, string* outStatus, bool* outEligible);
// Prints fitness table for all workers and shift summary by skill; params: worker arrays, count, todayDate, shift; returns: void
void displayFitness(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount, const string& todayDate, char currentShift);

// Converts a DDMM date to day number 1..365; params: d (DDMM); returns: int day of year
int dayOfYear(const string& d) {
    int day = (d[0] - '0') * 10 + (d[1] - '0');
    int month = (d[2] - '0') * 10 + (d[3] - '0');

    int doy = day;
    for (int m = 0; m < month - 1; m++) {
        doy += DAYS_IN_MONTH[m];
    }

    return doy;
}

// Computes days elapsed since medical date (adds 365 if last year); params: medDate, todayDate; returns: int days
int daysSinceMedical(const string& medDate, const string& todayDate) {
    int medDOY = dayOfYear(medDate);
    int todayDOY = dayOfYear(todayDate);

    int diff = todayDOY - medDOY;
    if (medDOY > todayDOY) {
        diff += DAYS_IN_YEAR;
    }

    return diff;
}

// Evaluates worker fitness status and eligibility via pointers; params: hours, medDate, todayDate, outputs; returns: void
void checkWorkerFitness(int hours, const string& medDate, const string& todayDate,
                        int* outDays, string* outStatus, bool* outEligible) {
    int days = daysSinceMedical(medDate, todayDate);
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

// Prints fitness table for all workers and shift summary by skill; params: worker arrays, count, todayDate, shift; returns: void
void displayFitness(const string* wTags, const string* wNames, const char* wShifts,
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

        checkWorkerFitness(wHours[i], wMedDates[i], todayDate, &days, &status, &eligible);

        cout << left << setw(16) << wTags[i] << setw(20) << toDisplayName(wNames[i])
             << setw(7) << wShifts[i] << setw(10) << SKILL_NAMES[wSkills[i] - 1]
             << setw(7) << days << setw(7) << wHours[i]
             << setw(14) << status << (eligible ? "ELIGIBLE" : "BLOCKED") << "\n";

        if (wShifts[i] == currentShift) {
            if (eligible) {
                eligBySkill[wSkills[i] - 1]++;
            } else {
                blockBySkill[wSkills[i] - 1]++;
            }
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
