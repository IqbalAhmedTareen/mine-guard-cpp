#ifndef MODULE12_REPORT_H
#define MODULE12_REPORT_H

void printBoth(ofstream& fout, const string& line);
void reportPart1(ofstream& fout, const string* wNames, const char* wShifts, const int* wSkills, const int* wAssignState, int workerCount, char currentShift);
void reportPart2And3(ofstream& fout, const string sectionNames[], const int sectionDepths[], const string gasStatuses[], const string sectionCrewStatus[], const string escapeFlags[], const double escapeBestTime[], const int crewDemand[][NUM_SKILLS], const int crewGiven[][NUM_SKILLS]);
void reportPart4(ofstream& fout, const int sectionDepths[], const string sectionCrewStatus[], const int sectionTotalAssigned[]);
void reportPart5(ofstream& fout, const string* wTags, const string* wNames, const char* wShifts, const int* wHours, const int* wEmpNums, int workerCount, char currentShift);
void makeShiftReport(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const int* wEmpNums, const int* wAssignState, int workerCount, const string sectionNames[], const int sectionDepths[], const string gasStatuses[], const string sectionCrewStatus[], const string escapeFlags[], const double escapeBestTime[], const int crewDemand[][NUM_SKILLS], const int crewGiven[][NUM_SKILLS], const int sectionTotalAssigned[], const string& dateStr, char currentShift, const string& actor, bool crewAssigned);
void viewShiftReport(const string& dateStr, char currentShift);

// Prints one line to both screen and output file; params: fout, line; returns: void
void printBoth(ofstream& fout, const string& line) {
    cout << line << "\n";
    if (fout.is_open()) {
        fout << line << "\n";
    }
}

// Part 1: lists shift workers per skill as assigned, standby, unused, or blocked; params: fout, worker arrays, assignState, count, shift; returns: void
void reportPart1(ofstream& fout, const string* wNames, const char* wShifts,
                 const int* wSkills, const int* wAssignState, int workerCount, char currentShift) {
    printBoth(fout, "\n--- PART 1: Shift " + string(1, currentShift) + " Workers by Skill ---");

    for (int k = 0; k < NUM_SKILLS; k++) {
        string assigned = "";
        string standby = "";
        string unused = "";
        string blocked = "";

        int cA = 0;
        int cS = 0;
        int cU = 0;
        int cB = 0;

        for (int i = 0; i < workerCount; i++) {
            if (wShifts[i] != currentShift || wSkills[i] != (k + 1)) {
                continue;
            }

            string nm = toDisplayName(wNames[i]);

            if (wAssignState[i] == 2) {
                if (cA > 0) assigned += ", ";
                assigned += nm;
                cA++;
            } else if (wAssignState[i] == 1) {
                if (cS > 0) standby += ", ";
                standby += nm;
                cS++;
            } else if (wAssignState[i] == 0) {
                if (cU > 0) unused += ", ";
                unused += nm;
                cU++;
            } else {
                if (cB > 0) blocked += ", ";
                blocked += nm;
                cB++;
            }
        }

        printBoth(fout, SKILL_NAMES[k] + ":");
        printBoth(fout, "  Assigned (" + numToString(cA) + "): " + (cA ? assigned : "None"));
        printBoth(fout, "  Standby  (" + numToString(cS) + "): " + (cS ? standby : "None"));
        printBoth(fout, "  Unused   (" + numToString(cU) + "): " + (cU ? unused : "None"));
        printBoth(fout, "  Blocked  (" + numToString(cB) + "): " + (cB ? blocked : "None"));
    }
}

// Parts 2 & 3: section status summary and fill-rate ranking via index pointer; params: fout, section/gas/crew/escape/demand arrays; returns: void
void reportPart2And3(ofstream& fout, const string sectionNames[], const int sectionDepths[],
                     const string gasStatuses[], const string sectionCrewStatus[],
                     const string escapeFlags[], const double escapeBestTime[],
                     const int crewDemand[][NUM_SKILLS], const int crewGiven[][NUM_SKILLS]) {
    printBoth(fout, "\n--- PART 2: Section Status Summary ---");

    cout << fixed << setprecision(2);
    if (fout.is_open()) {
        fout << fixed << setprecision(2);
    }

    for (int s = 0; s < NUM_SECTIONS; s++) {
        string escStr = (escapeFlags[s] == "OK" || escapeFlags[s] == "LONG-ESCAPE") ? "" : "N/A";

        cout << "  " << left << setw(16) << sectionNames[s] << "Gas: " << setw(13) << gasStatuses[s]
             << "Crew: " << setw(13) << sectionCrewStatus[s] << "Escape(min): ";
        if (escStr == "N/A") {
            cout << "N/A\n";
        } else {
            cout << escapeBestTime[s] << "\n";
        }

        if (fout.is_open()) {
            fout << "  " << left << setw(16) << sectionNames[s] << "Gas: " << setw(13) << gasStatuses[s]
                 << "Crew: " << setw(13) << sectionCrewStatus[s] << "Escape(min): ";
            if (escStr == "N/A") {
                fout << "N/A\n";
            } else {
                fout << escapeBestTime[s] << "\n";
            }
        }
    }

    int* secOrder = new int[NUM_SECTIONS];
    int askedArr[NUM_SECTIONS];
    int givenArr[NUM_SECTIONS];
    double fillRate[NUM_SECTIONS];
    int reqSecCount = 0;

    for (int s = 0; s < NUM_SECTIONS; s++) {
        int asked = 0;
        int given = 0;

        for (int k = 0; k < NUM_SKILLS; k++) {
            asked += crewDemand[s][k];
            given += crewGiven[s][k];
        }

        askedArr[s] = asked;
        givenArr[s] = given;
        fillRate[s] = (asked > 0) ? ((double)given / asked * 100.0) : 0.0;

        if (asked > 0) {
            secOrder[reqSecCount++] = s;
        }
    }

    for (int i = 0; i < reqSecCount - 1; i++) {
        int best = i;
        for (int j = i + 1; j < reqSecCount; j++) {
            int a = secOrder[j];
            int b = secOrder[best];

            if (fillRate[a] > fillRate[b] + 1e-9 ||
                (fabs(fillRate[a] - fillRate[b]) <= 1e-9 && sectionDepths[a] > sectionDepths[b])) {
                best = j;
            }
        }

        int tmp = secOrder[i];
        secOrder[i] = secOrder[best];
        secOrder[best] = tmp;
    }

    printBoth(fout, "\n--- PART 3: Sections Ranked by Fill Rate ---");

    for (int i = 0; i < reqSecCount; i++) {
        int s = secOrder[i];

        cout << "  " << (i + 1) << ". " << left << setw(16) << sectionNames[s]
             << "Fill Rate: " << setw(7) << fillRate[s] << "% (" << givenArr[s] << "/" << askedArr[s]
             << ", Depth " << sectionDepths[s] << "m)\n";

        if (fout.is_open()) {
            fout << "  " << (i + 1) << ". " << left << setw(16) << sectionNames[s]
                 << "Fill Rate: " << setw(7) << fillRate[s] << "% (" << givenArr[s] << "/" << askedArr[s]
                 << ", Depth " << sectionDepths[s] << "m)\n";
        }
    }

    delete[] secOrder;
}

// Part 4: prints total oxygen cylinders of each size across staffed sections; params: fout, depths, crewStatus, totalAssigned; returns: void
void reportPart4(ofstream& fout, const int sectionDepths[],
                 const string sectionCrewStatus[], const int sectionTotalAssigned[]) {
    int totL = 0;
    int totM = 0;
    int totS = 0;

    for (int s = 0; s < NUM_SECTIONS; s++) {
        if (sectionCrewStatus[s] != "STAFFED" || sectionTotalAssigned[s] <= 0) {
            continue;
        }

        int needed = (OXY_BASE_MIN + sectionDepths[s] / OXY_DEPTH_DIV) * sectionTotalAssigned[s];
        int cL = 0;
        int cM = 0;
        int cS = 0;
        int extra = 0;

        getBestCylinders(needed, &cL, &cM, &cS, &extra);

        totL += cL;
        totM += cM;
        totS += cS;
    }

    printBoth(fout, "\n--- PART 4: Total Oxygen Cylinders ---");
    printBoth(fout, "  Large (" + numToString(OXY_LARGE) + "m): " + numToString(totL)
                  + " | Medium (" + numToString(OXY_MEDIUM) + "m): " + numToString(totM)
                  + " | Small (" + numToString(OXY_SMALL) + "m): " + numToString(totS));
}

// Part 5: ranks shift workers by weekly hours using an index pointer; params: fout, worker arrays, workerCount, currentShift; returns: void
void reportPart5(ofstream& fout, const string* wTags, const string* wNames, const char* wShifts,
                 const int* wHours, const int* wEmpNums, int workerCount, char currentShift) {
    int* order = new int[workerCount > 0 ? workerCount : 1];
    int cnt = 0;

    for (int i = 0; i < workerCount; i++) {
        if (wShifts[i] == currentShift) {
            order[cnt++] = i;
        }
    }

    for (int i = 0; i < cnt - 1; i++) {
        int best = i;
        for (int j = i + 1; j < cnt; j++) {
            int a = order[j];
            int b = order[best];

            if (wHours[a] > wHours[b] || (wHours[a] == wHours[b] && wEmpNums[a] < wEmpNums[b])) {
                best = j;
            }
        }

        int tmp = order[i];
        order[i] = order[best];
        order[best] = tmp;
    }

    printBoth(fout, "\n--- PART 5: Shift " + string(1, currentShift) + " Workers Ranked by Weekly Hours ---");

    for (int i = 0; i < cnt; i++) {
        int w = order[i];
        string line = "  " + numToString(i + 1) + ". " + toDisplayName(wNames[w])
                    + " (" + wTags[w] + ") - " + numToString(wHours[w]) + " hours";
        printBoth(fout, line);
    }

    delete[] order;
}

// Generates shift_report_DDMM_S.txt, prints it, and logs REPORT; params: worker/section/gas/crew/escape data, session info, crewAssigned; returns: void
void makeShiftReport(const string* wTags, const string* wNames, const char* wShifts,
                     const int* wSkills, const int* wHours, const int* wEmpNums,
                     const int* wAssignState, int workerCount,
                     const string sectionNames[], const int sectionDepths[],
                     const string gasStatuses[], const string sectionCrewStatus[],
                     const string escapeFlags[], const double escapeBestTime[],
                     const int crewDemand[][NUM_SKILLS], const int crewGiven[][NUM_SKILLS],
                     const int sectionTotalAssigned[], const string& dateStr,
                     char currentShift, const string& actor, bool crewAssigned) {
    if (!crewAssigned || wAssignState == NULL) {
        cout << "Please run Crew Assignment (8) before generating the shift report.\n";
        return;
    }

    string outFile = "shift_report_" + dateStr + "_" + currentShift + ".txt";
    ofstream fout(outFile.c_str());

    printBoth(fout, "============================================================");
    printBoth(fout, "  MINE GUARD SHIFT REPORT | Date: " + dateStr + " | Shift: " + currentShift);
    printBoth(fout, "============================================================");

    reportPart1(fout, wNames, wShifts, wSkills, wAssignState, workerCount, currentShift);
    reportPart2And3(fout, sectionNames, sectionDepths, gasStatuses, sectionCrewStatus,
                    escapeFlags, escapeBestTime, crewDemand, crewGiven);
    reportPart4(fout, sectionDepths, sectionCrewStatus, sectionTotalAssigned);
    reportPart5(fout, wTags, wNames, wShifts, wHours, wEmpNums, workerCount, currentShift);

    if (fout.is_open()) {
        fout.close();
        cout << "\nSaved shift report to " << outFile << ".\n";
    }

    writeLog(dateStr, actor, "REPORT", outFile);
}

// Displays an existing shift_report_DDMM_S.txt file (used by Guest); params: dateStr, currentShift; returns: void
void viewShiftReport(const string& dateStr, char currentShift) {
    string filename = "shift_report_" + dateStr + "_" + currentShift + ".txt";
    ifstream fin(filename.c_str());

    if (!fin.is_open()) {
        cout << "No shift report found yet for " << dateStr << " Shift " << currentShift << " (" << filename << ").\n";
        return;
    }

    cout << "\n";
    string line;
    while (getline(fin, line)) {
        cout << line << "\n";
    }

    fin.close();
}

#endif
