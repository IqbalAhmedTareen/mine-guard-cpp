#ifndef MODULE12_REPORT_H
#define MODULE12_REPORT_H

// ============================================================
// MODULE 12: SHIFT REPORT AND RANKINGS - PROTOTYPES
// ============================================================
void writeReportLine(ofstream& fout, const string& line);
void printReportPart1(ofstream& fout, const string* wNames, const char* wShifts, const int* wSkills, const int* wAssignState, int workerCount, char currentShift);
void printReportPart2And3(ofstream& fout, const string sectionNames[], const int sectionDepths[], const string gasStatuses[], const string sectionCrewStatus[], const string escapeFlags[], const double escapeBestTime[], const int crewDemand[][NUM_SKILLS], const int crewGiven[][NUM_SKILLS]);
void printReportPart4(ofstream& fout, const int sectionDepths[], const string sectionCrewStatus[], const int sectionTotalAssigned[]);
void printReportPart5(ofstream& fout, const string* wTags, const string* wNames, const char* wShifts, const int* wHours, const int* wEmpNums, int workerCount, char currentShift);
void generateShiftReport(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const int* wEmpNums, const int* wAssignState, int workerCount, const string sectionNames[], const int sectionDepths[], const string gasStatuses[], const string sectionCrewStatus[], const string escapeFlags[], const double escapeBestTime[], const int crewDemand[][NUM_SKILLS], const int crewGiven[][NUM_SKILLS], const int sectionTotalAssigned[], const string& dateStr, char currentShift, const string& actor, bool crewAssigned);
void viewSavedShiftReport(const string& dateStr, char currentShift);

// ============================================================
// MODULE 12: IMPLEMENTATION
// ============================================================

// Prints a line to both the console and the open report file stream.
// Parameters: fout (ofstream reference), line (string). Returns: void.
void writeReportLine(ofstream& fout, const string& line) {
    cout << line << "\n";
    if (fout.is_open()) fout << line << "\n";
}

// Part 1: For each skill level, lists shift workers who were assigned, standby, unused eligible, and blocked.
// Parameters: fout, worker arrays, wAssignState pointer, workerCount, currentShift. Returns: void.
void printReportPart1(ofstream& fout, const string* wNames, const char* wShifts,
                      const int* wSkills, const int* wAssignState, int workerCount, char currentShift) {
    writeReportLine(fout, "\n--- PART 1: Shift " + string(1, currentShift) + " Workers by Skill ---");
    for (int k = 0; k < NUM_SKILLS; k++) {
        string assigned = "", standby = "", unused = "", blocked = "";
        int cA = 0, cS = 0, cU = 0, cB = 0;
        for (int i = 0; i < workerCount; i++) {
            if (wShifts[i] != currentShift || wSkills[i] != (k + 1)) continue;
            string nm = underscoresToSpaces(wNames[i]);
            if (wAssignState[i] == 2) { if (cA++) assigned += ", "; assigned += nm; }
            else if (wAssignState[i] == 1) { if (cS++) standby += ", "; standby += nm; }
            else if (wAssignState[i] == 0) { if (cU++) unused += ", "; unused += nm; }
            else { if (cB++) blocked += ", "; blocked += nm; }
        }
        writeReportLine(fout, SKILL_NAMES[k] + ":");
        writeReportLine(fout, "  Assigned (" + intToString(cA) + "): " + (cA ? assigned : "None"));
        writeReportLine(fout, "  Standby  (" + intToString(cS) + "): " + (cS ? standby : "None"));
        writeReportLine(fout, "  Unused   (" + intToString(cU) + "): " + (cU ? unused : "None"));
        writeReportLine(fout, "  Blocked  (" + intToString(cB) + "): " + (cB ? blocked : "None"));
    }
}

// Part 2 (every section status + escape min) and Part 3 (sections with requests ranked by fill rate via pointer array).
// Parameters: fout, section/gas/crew/escape/demand/given arrays. Returns: void.
void printReportPart2And3(ofstream& fout, const string sectionNames[], const int sectionDepths[],
                          const string gasStatuses[], const string sectionCrewStatus[],
                          const string escapeFlags[], const double escapeBestTime[],
                          const int crewDemand[][NUM_SKILLS], const int crewGiven[][NUM_SKILLS]) {
    writeReportLine(fout, "\n--- PART 2: Section Status Summary ---");
    cout << fixed << setprecision(2);
    if (fout.is_open()) fout << fixed << setprecision(2);

    for (int s = 0; s < NUM_SECTIONS; s++) {
        string escStr = (escapeFlags[s] == "OK" || escapeFlags[s] == "LONG-ESCAPE") ? "" : "N/A";
        cout << "  " << left << setw(16) << sectionNames[s] << "Gas: " << setw(13) << gasStatuses[s]
             << "Crew: " << setw(13) << sectionCrewStatus[s] << "Escape(min): ";
        if (escStr == "N/A") cout << "N/A\n"; else cout << escapeBestTime[s] << "\n";
        if (fout.is_open()) {
            fout << "  " << left << setw(16) << sectionNames[s] << "Gas: " << setw(13) << gasStatuses[s]
                 << "Crew: " << setw(13) << sectionCrewStatus[s] << "Escape(min): ";
            if (escStr == "N/A") fout << "N/A\n"; else fout << escapeBestTime[s] << "\n";
        }
    }

    // Part 3: Sort section indexes through a pointer (original arrays untouched!)
    int* secOrder = new int[NUM_SECTIONS];
    int askedArr[NUM_SECTIONS], givenArr[NUM_SECTIONS];
    double fillRate[NUM_SECTIONS];
    int reqSecCount = 0;

    for (int s = 0; s < NUM_SECTIONS; s++) {
        int asked = 0, given = 0;
        for (int k = 0; k < NUM_SKILLS; k++) { asked += crewDemand[s][k]; given += crewGiven[s][k]; }
        askedArr[s] = asked;
        givenArr[s] = given;
        fillRate[s] = (asked > 0) ? ((double)given / asked * 100.0) : 0.0;
        if (asked > 0) secOrder[reqSecCount++] = s;
    }

    // Sort secOrder via pointer: highest fill rate first; tie -> deeper section first
    for (int i = 0; i < reqSecCount - 1; i++) {
        int best = i;
        for (int j = i + 1; j < reqSecCount; j++) {
            int a = secOrder[j], b = secOrder[best];
            if (fillRate[a] > fillRate[b] + 1e-9 ||
                (fabs(fillRate[a] - fillRate[b]) <= 1e-9 && sectionDepths[a] > sectionDepths[b])) {
                best = j;
            }
        }
        int tmp = secOrder[i]; secOrder[i] = secOrder[best]; secOrder[best] = tmp;
    }

    writeReportLine(fout, "\n--- PART 3: Sections Ranked by Fill Rate ---");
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

// Part 4: Total oxygen cylinders of each size across all staffed sections.
// Parameters: fout, sectionDepths[], sectionCrewStatus[], sectionTotalAssigned[]. Returns: void.
void printReportPart4(ofstream& fout, const int sectionDepths[],
                      const string sectionCrewStatus[], const int sectionTotalAssigned[]) {
    int totL = 0, totM = 0, totS = 0;
    for (int s = 0; s < NUM_SECTIONS; s++) {
        if (sectionCrewStatus[s] != "STAFFED" || sectionTotalAssigned[s] <= 0) continue;
        int needed = (OXY_BASE_MIN + sectionDepths[s] / OXY_DEPTH_DIV) * sectionTotalAssigned[s];
        int cL = 0, cM = 0, cS = 0, extra = 0;
        solveOxygenMinutes(needed, &cL, &cM, &cS, &extra);
        totL += cL; totM += cM; totS += cS;
    }
    writeReportLine(fout, "\n--- PART 4: Total Oxygen Cylinders ---");
    writeReportLine(fout, "  Large (" + intToString(OXY_LARGE) + "m): " + intToString(totL)
                        + " | Medium (" + intToString(OXY_MEDIUM) + "m): " + intToString(totM)
                        + " | Small (" + intToString(OXY_SMALL) + "m): " + intToString(totS));
}

// Part 5: Shift workers ranked by hours worked (highest first; tie -> lower employee number) via index pointer.
// Parameters: fout, worker arrays (const pointers), workerCount, currentShift. Returns: void.
void printReportPart5(ofstream& fout, const string* wTags, const string* wNames, const char* wShifts,
                      const int* wHours, const int* wEmpNums, int workerCount, char currentShift) {
    int* order = new int[workerCount > 0 ? workerCount : 1];
    int cnt = 0;
    for (int i = 0; i < workerCount; i++) {
        if (wShifts[i] == currentShift) order[cnt++] = i;
    }

    for (int i = 0; i < cnt - 1; i++) {
        int best = i;
        for (int j = i + 1; j < cnt; j++) {
            int a = order[j], b = order[best];
            if (wHours[a] > wHours[b] || (wHours[a] == wHours[b] && wEmpNums[a] < wEmpNums[b])) {
                best = j;
            }
        }
        int tmp = order[i]; order[i] = order[best]; order[best] = tmp;
    }

    writeReportLine(fout, "\n--- PART 5: Shift " + string(1, currentShift) + " Workers Ranked by Weekly Hours ---");
    for (int i = 0; i < cnt; i++) {
        int w = order[i];
        string line = "  " + intToString(i + 1) + ". " + underscoresToSpaces(wNames[w])
                    + " (" + wTags[w] + ") - " + intToString(wHours[w]) + " hours";
        writeReportLine(fout, line);
    }
    delete[] order;
}

// Generates shift_report_DDMM_S.txt, displays it on screen, and logs REPORT to mine_log.txt.
// Parameters: worker/section/gas/crew/escape data, session info, crewAssigned flag. Returns: void.
void generateShiftReport(const string* wTags, const string* wNames, const char* wShifts,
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

    writeReportLine(fout, "============================================================");
    writeReportLine(fout, "  MINE GUARD SHIFT REPORT | Date: " + dateStr + " | Shift: " + currentShift);
    writeReportLine(fout, "============================================================");

    printReportPart1(fout, wNames, wShifts, wSkills, wAssignState, workerCount, currentShift);
    printReportPart2And3(fout, sectionNames, sectionDepths, gasStatuses, sectionCrewStatus,
                         escapeFlags, escapeBestTime, crewDemand, crewGiven);
    printReportPart4(fout, sectionDepths, sectionCrewStatus, sectionTotalAssigned);
    printReportPart5(fout, wTags, wNames, wShifts, wHours, wEmpNums, workerCount, currentShift);

    if (fout.is_open()) {
        fout.close();
        cout << "\nSaved shift report to " << outFile << ".\n";
    }
    appendLog(dateStr, actor, "REPORT", outFile);
}

// Allows any role (including Guest) to view an existing shift_report_DDMM_S.txt file.
// Parameters: dateStr, currentShift. Returns: void.
void viewSavedShiftReport(const string& dateStr, char currentShift) {
    string filename = "shift_report_" + dateStr + "_" + currentShift + ".txt";
    ifstream fin(filename.c_str());
    if (!fin.is_open()) {
        cout << "No shift report found yet for " << dateStr << " Shift " << currentShift << " (" << filename << ").\n";
        return;
    }
    cout << "\n";
    string line;
    while (getline(fin, line)) cout << line << "\n";
    fin.close();
}

#endif
