#ifndef MODULE9_OXYGEN_H
#define MODULE9_OXYGEN_H

void searchCylinders(int sizeIdx, int remaining, int curUsed, int curCounts[], int* bestCount, int* bestExtra, int bestCounts[]);
void getBestCylinders(int neededMinutes, int* outLarge, int* outMed, int* outSmall, int* outExtra);
void displayOxygenPlan(const string sectionNames[], const int sectionDepths[], const string sectionCrewStatus[], const int sectionTotalAssigned[], bool crewAssigned);
void oxygenCalculator();

// Recursively finds fewest cylinders (tie: least extra oxygen) for remaining minutes; params: sizeIdx, remaining, curUsed, curCounts, best outputs; returns: void
void searchCylinders(int sizeIdx, int remaining, int curUsed, int curCounts[],
                     int* bestCount, int* bestExtra, int bestCounts[]) {
    if (*bestCount != -1 && curUsed > *bestCount) {
        return;
    }

    if (sizeIdx == NUM_OXY_TYPES - 1) {
        int smallSize = OXY_SIZES[sizeIdx];
        int smallNeeded = (remaining <= 0) ? 0 : (remaining + smallSize - 1) / smallSize;
        int totalUsed = curUsed + smallNeeded;
        int extra = smallNeeded * smallSize - remaining;

        if (remaining <= 0) {
            extra = -remaining;
        }

        bool isBetter = (*bestCount == -1) ||
                        (totalUsed < *bestCount) ||
                        (totalUsed == *bestCount && extra < *bestExtra);

        if (isBetter) {
            *bestCount = totalUsed;
            *bestExtra = extra;
            curCounts[sizeIdx] = smallNeeded;

            for (int i = 0; i < NUM_OXY_TYPES; i++) {
                bestCounts[i] = curCounts[i];
            }
        }
        return;
    }

    int curSize = OXY_SIZES[sizeIdx];
    int maxCount = (remaining <= 0) ? 0 : (remaining + curSize - 1) / curSize;

    for (int c = 0; c <= maxCount; c++) {
        curCounts[sizeIdx] = c;
        searchCylinders(sizeIdx + 1, remaining - c * curSize, curUsed + c,
                        curCounts, bestCount, bestExtra, bestCounts);
    }

    curCounts[sizeIdx] = 0;
}

// Wrapper returning optimal Large/Medium/Small cylinders and extra mins via pointers; params: neededMinutes, output pointers; returns: void
void getBestCylinders(int neededMinutes, int* outLarge, int* outMed, int* outSmall, int* outExtra) {
    if (neededMinutes <= 0) {
        *outLarge = 0;
        *outMed = 0;
        *outSmall = 0;
        *outExtra = 0;
        return;
    }

    int curCounts[NUM_OXY_TYPES] = {0, 0, 0};
    int bestCounts[NUM_OXY_TYPES] = {0, 0, 0};
    int bestCount = -1;
    int bestExtra = 0;

    searchCylinders(0, neededMinutes, 0, curCounts, &bestCount, &bestExtra, bestCounts);

    *outLarge = bestCounts[0];
    *outMed = bestCounts[1];
    *outSmall = bestCounts[2];
    *outExtra = bestExtra;
}

// Prints oxygen cylinder plan for every staffed section; params: section arrays and crewAssigned; returns: void
void displayOxygenPlan(const string sectionNames[], const int sectionDepths[],
                       const string sectionCrewStatus[], const int sectionTotalAssigned[], bool crewAssigned) {
    if (!crewAssigned) {
        cout << "Please run Crew Assignment (8) first.\n";
        return;
    }

    cout << "\n--- Emergency Oxygen Cylinder Plan (Per Staffed Section) ---\n";
    cout << left << setw(16) << "Section" << setw(9) << "Workers" << setw(10) << "Minutes"
         << setw(8) << "Large" << setw(8) << "Medium" << setw(8) << "Small" << "Extra(min)\n";
    cout << "-------------------------------------------------------------------------\n";

    int totL = 0;
    int totM = 0;
    int totS = 0;
    bool anyStaffed = false;

    for (int s = 0; s < NUM_SECTIONS; s++) {
        if (sectionCrewStatus[s] != "STAFFED" || sectionTotalAssigned[s] <= 0) {
            continue;
        }

        anyStaffed = true;
        int perWorker = OXY_BASE_MIN + (sectionDepths[s] / OXY_DEPTH_DIV);
        int needed = perWorker * sectionTotalAssigned[s];

        int cL = 0;
        int cM = 0;
        int cS = 0;
        int extra = 0;

        getBestCylinders(needed, &cL, &cM, &cS, &extra);

        totL += cL;
        totM += cM;
        totS += cS;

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

// Lets the user enter any minutes and shows the best cylinders; params: none; returns: void
void oxygenCalculator() {
    int minutes = 0;
    if (!getNumber("Enter oxygen minutes needed: ", &minutes) || minutes < 0) {
        cout << "Invalid minutes value.\n";
        return;
    }

    int cL = 0;
    int cM = 0;
    int cS = 0;
    int extra = 0;

    getBestCylinders(minutes, &cL, &cM, &cS, &extra);

    cout << "Minutes needed: " << minutes << " -> "
         << cL << " Large (" << OXY_LARGE << "m), "
         << cM << " Medium (" << OXY_MEDIUM << "m), "
         << cS << " Small (" << OXY_SMALL << "m) | Extra: " << extra << " min\n";
}

#endif
