#ifndef MODULE9_OXYGEN_H
#define MODULE9_OXYGEN_H

// ============================================================
// MODULE 9: OXYGEN CYLINDER PLANNER - PROTOTYPES
// ============================================================
void findBestCylinders(int sizeIdx, int remaining, int curUsed, int curCounts[], int* bestCount, int* bestExtra, int bestCounts[]);
void solveOxygenMinutes(int neededMinutes, int* outLarge, int* outMed, int* outSmall, int* outExtra);
void showOxygenPlan(const string sectionNames[], const int sectionDepths[], const string sectionCrewStatus[], const int sectionTotalAssigned[], bool crewAssigned);
void runOxygenCalculator();

// ============================================================
// MODULE 9: IMPLEMENTATION
// ============================================================

// Recursively tries all cylinder combinations (Large 60, Medium 45, Small 20) to find fewest cylinders, then least extra oxygen.
// Parameters: sizeIdx (0..2), remaining minutes, curUsed, curCounts[], pointer outputs for bestCount, bestExtra, bestCounts[].
// Returns: void.
void findBestCylinders(int sizeIdx, int remaining, int curUsed, int curCounts[],
                       int* bestCount, int* bestExtra, int bestCounts[]) {
    if (*bestCount != -1 && curUsed > *bestCount) return;

    if (sizeIdx == NUM_OXY_TYPES - 1) {
        int smallSize = OXY_SIZES[sizeIdx];
        int smallNeeded = (remaining <= 0) ? 0 : (remaining + smallSize - 1) / smallSize;
        int totalUsed = curUsed + smallNeeded;
        int extra = smallNeeded * smallSize - remaining;
        if (remaining <= 0) extra = -remaining;

        bool isBetter = (*bestCount == -1) ||
                        (totalUsed < *bestCount) ||
                        (totalUsed == *bestCount && extra < *bestExtra);
        if (isBetter) {
            *bestCount = totalUsed;
            *bestExtra = extra;
            curCounts[sizeIdx] = smallNeeded;
            for (int i = 0; i < NUM_OXY_TYPES; i++) bestCounts[i] = curCounts[i];
        }
        return;
    }

    int curSize = OXY_SIZES[sizeIdx];
    int maxCount = (remaining <= 0) ? 0 : (remaining + curSize - 1) / curSize;
    for (int c = 0; c <= maxCount; c++) {
        curCounts[sizeIdx] = c;
        findBestCylinders(sizeIdx + 1, remaining - c * curSize, curUsed + c,
                          curCounts, bestCount, bestExtra, bestCounts);
    }
    curCounts[sizeIdx] = 0;
}

// Wrapper that solves the best Large/Medium/Small cylinder plan for neededMinutes via pointer outputs.
// Parameters: neededMinutes, pointer outputs outLarge, outMed, outSmall, outExtra. Returns: void.
void solveOxygenMinutes(int neededMinutes, int* outLarge, int* outMed, int* outSmall, int* outExtra) {
    if (neededMinutes <= 0) {
        *outLarge = 0; *outMed = 0; *outSmall = 0; *outExtra = 0;
        return;
    }
    int curCounts[NUM_OXY_TYPES] = {0, 0, 0};
    int bestCounts[NUM_OXY_TYPES] = {0, 0, 0};
    int bestCount = -1, bestExtra = 0;

    findBestCylinders(0, neededMinutes, 0, curCounts, &bestCount, &bestExtra, bestCounts);
    *outLarge = bestCounts[0];
    *outMed = bestCounts[1];
    *outSmall = bestCounts[2];
    *outExtra = bestExtra;
}

// Displays the emergency oxygen cylinder plan for each staffed section.
// Parameters: sectionNames[], sectionDepths[], sectionCrewStatus[], sectionTotalAssigned[], crewAssigned. Returns: void.
void showOxygenPlan(const string sectionNames[], const int sectionDepths[],
                    const string sectionCrewStatus[], const int sectionTotalAssigned[], bool crewAssigned) {
    if (!crewAssigned) {
        cout << "Please run Crew Assignment (8) first.\n";
        return;
    }

    cout << "\n--- Emergency Oxygen Cylinder Plan (Per Staffed Section) ---\n";
    cout << left << setw(16) << "Section" << setw(9) << "Workers" << setw(10) << "Minutes"
         << setw(8) << "Large" << setw(8) << "Medium" << setw(8) << "Small" << "Extra(min)\n";
    cout << "-------------------------------------------------------------------------\n";

    int totL = 0, totM = 0, totS = 0;
    bool anyStaffed = false;
    for (int s = 0; s < NUM_SECTIONS; s++) {
        if (sectionCrewStatus[s] != "STAFFED" || sectionTotalAssigned[s] <= 0) continue;
        anyStaffed = true;
        int perWorker = OXY_BASE_MIN + (sectionDepths[s] / OXY_DEPTH_DIV);
        int needed = perWorker * sectionTotalAssigned[s];
        int cL = 0, cM = 0, cS = 0, extra = 0;
        solveOxygenMinutes(needed, &cL, &cM, &cS, &extra);
        totL += cL; totM += cM; totS += cS;

        cout << left << setw(16) << sectionNames[s] << setw(9) << sectionTotalAssigned[s]
             << setw(10) << needed << setw(8) << cL << setw(8) << cM
             << setw(8) << cS << extra << "\n";
    }
    if (!anyStaffed) {
        cout << "No sections were staffed.\n";
    } else {
        cout << "-------------------------------------------------------------------------\n";
        cout << left << setw(35) << "Total Cylinders Needed" << setw(8) << totL
             << setw(8) << totM << totS << "\n";
    }
}

// Standalone calculator allowing the user to enter any minutes and see the optimal cylinders.
// Parameters: none. Returns: void.
void runOxygenCalculator() {
    int minutes = 0;
    if (!readIntSafe("Enter oxygen minutes needed: ", &minutes) || minutes < 0) {
        cout << "Invalid minutes value.\n";
        return;
    }
    int cL = 0, cM = 0, cS = 0, extra = 0;
    solveOxygenMinutes(minutes, &cL, &cM, &cS, &extra);
    cout << "Minutes needed: " << minutes << " -> "
         << cL << " Large (" << OXY_LARGE << "m), "
         << cM << " Medium (" << OXY_MEDIUM << "m), "
         << cS << " Small (" << OXY_SMALL << "m) | Extra: " << extra << " min\n";
}

#endif
