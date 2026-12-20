#ifndef MODULE8_CREW_H
#define MODULE8_CREW_H

bool showSavedCrew(const string& filename);
void pickStandby(const char* wShifts, const int* wSkills, const int* wHours, const int* wEmpNums, const string* wMedDates, int workerCount, const string& todayDate, char currentShift, int* wState, int standbyIdx[]);
int countFreeWorkers(const int* wSkills, const int* wState, int workerCount, int skillNum);
int pickBestWorker(const int* wSkills, const int* wHours, const int* wEmpNums, const int* wState, int workerCount, int skillNum);
void staffSection(int s, const string& gasSt, const string* wTags, const string* wNames, const int* wSkills, const int* wHours, const int* wEmpNums, int workerCount, const int crewDemand[][NUM_SKILLS], int* wAssignState, string sectionCrewStatus[], int crewGiven[][NUM_SKILLS], string reqStatus[][NUM_SKILLS], string assignedList[][NUM_SKILLS], int sectionTotalAssigned[]);
void saveAndShowCrew(const string& outFile, const string& dateStr, char currentShift, const string* wTags, const string* wNames, const int* wHours, const int standbyIdx[], const string sectionNames[], const int sectionOrder[], const string gasStatuses[], const string sectionCrewStatus[], const int sectionTotalAssigned[], const int crewDemand[][NUM_SKILLS], const int crewGiven[][NUM_SKILLS], const string reqStatus[][NUM_SKILLS], const string assignedList[][NUM_SKILLS]);
void assignCrews(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const int* wEmpNums, const string* wMedDates, int workerCount, const string sectionNames[], const int sectionOrder[], const int crewDemand[][NUM_SKILLS], const string gasStatuses[], const string escapeFlags[], const string& dateStr, char currentShift, const string& actor, int*& wAssignState, int* wAssignSize, int standbyIdx[], string sectionCrewStatus[], int crewGiven[][NUM_SKILLS], int sectionTotalAssigned[], bool* crewAssigned);

// If crew_DDMM_S.txt already exists, prints it and returns true; params: filename; returns: bool
bool showSavedCrew(const string& filename) {
    ifstream fin(filename.c_str());
    if (!fin.is_open()) {
        return false;
    }

    cout << "Crew assignment already exists for this date and shift (" << filename << ").\n";
    cout << "Showing existing file instead:\n\n";

    string line;
    while (getline(fin, line)) {
        cout << line << "\n";
    }

    fin.close();
    return true;
}

// Marks eligible shift workers and selects 1 standby per skill (most hours); params: worker arrays, date, shift, state, standbyIdx; returns: void
void pickStandby(const char* wShifts, const int* wSkills, const int* wHours,
                 const int* wEmpNums, const string* wMedDates, int workerCount,
                 const string& todayDate, char currentShift, int* wState, int standbyIdx[]) {
    for (int i = 0; i < workerCount; i++) {
        int days = 0;
        string st = "";
        bool elig = false;

        checkWorkerFitness(wHours[i], wMedDates[i], todayDate, &days, &st, &elig);
        wState[i] = (wShifts[i] == currentShift && elig) ? 0 : -1;
    }

    for (int k = 0; k < NUM_SKILLS; k++) {
        int best = -1;

        for (int i = 0; i < workerCount; i++) {
            if (wState[i] != 0 || wSkills[i] != (k + 1)) {
                continue;
            }
            if (best == -1 || wHours[i] > wHours[best] ||
                (wHours[i] == wHours[best] && wEmpNums[i] > wEmpNums[best])) {
                best = i;
            }
        }

        standbyIdx[k] = best;
        if (best != -1) {
            wState[best] = 1;
        }
    }
}

// Counts available eligible non-standby workers for a skill; params: wSkills, wState, workerCount, skillNum; returns: int count
int countFreeWorkers(const int* wSkills, const int* wState, int workerCount, int skillNum) {
    int cnt = 0;

    for (int i = 0; i < workerCount; i++) {
        if (wState[i] == 0 && wSkills[i] == skillNum) {
            cnt++;
        }
    }

    return cnt;
}

// Picks available worker of skillNum with fewest hours (tie: lower empNum); params: worker arrays, wState, count, skillNum; returns: index or -1
int pickBestWorker(const int* wSkills, const int* wHours, const int* wEmpNums,
                   const int* wState, int workerCount, int skillNum) {
    int best = -1;

    for (int i = 0; i < workerCount; i++) {
        if (wState[i] != 0 || wSkills[i] != skillNum) {
            continue;
        }
        if (best == -1 || wHours[i] < wHours[best] ||
            (wHours[i] == wHours[best] && wEmpNums[i] < wEmpNums[best])) {
            best = i;
        }
    }

    return best;
}

// Assigns workers to one section from skill 5 down to 1 with cap and Foreman rule; params: section/worker/result arrays; returns: void
void staffSection(int s, const string& gasSt, const string* wTags, const string* wNames,
                  const int* wSkills, const int* wHours, const int* wEmpNums, int workerCount,
                  const int crewDemand[][NUM_SKILLS], int* wAssignState,
                  string sectionCrewStatus[], int crewGiven[][NUM_SKILLS],
                  string reqStatus[][NUM_SKILLS], string assignedList[][NUM_SKILLS],
                  int sectionTotalAssigned[]) {
    int cap = (gasSt == "RESTRICTED") ? RESTRICTED_CREW_CAP : workerCount + 1;
    int* secAssignedIdx = new int[workerCount > 0 ? workerCount : 1];
    int secAssignedCnt = 0;
    bool cancelled = false;

    for (int k = NUM_SKILLS - 1; k >= 0; k--) {
        int asked = crewDemand[s][k];
        if (asked <= 0) {
            continue;
        }

        int avail = countFreeWorkers(wSkills, wAssignState, workerCount, k + 1);
        int room = (cap - secAssignedCnt > 0) ? (cap - secAssignedCnt) : 0;

        int toGive = asked;
        if (avail < toGive) {
            toGive = avail;
        }
        if (room < toGive) {
            toGive = room;
        }

        string names = "";
        for (int g = 0; g < toGive; g++) {
            int w = pickBestWorker(wSkills, wHours, wEmpNums, wAssignState, workerCount, k + 1);
            if (w == -1) {
                break;
            }

            wAssignState[w] = 2;
            secAssignedIdx[secAssignedCnt++] = w;
            crewGiven[s][k]++;

            if (names.length() > 0) {
                names += ", ";
            }
            names += toDisplayName(wNames[w]) + " (" + wTags[w] + ")";
        }

        if (names.length() > 0) {
            assignedList[s][k] = names;
        }

        if (k == NUM_SKILLS - 1 && crewGiven[s][k] < asked) {
            cancelled = true;

            for (int r = 0; r < secAssignedCnt; r++) {
                wAssignState[secAssignedIdx[r]] = 0;
            }
            secAssignedCnt = 0;

            for (int c = 0; c < NUM_SKILLS; c++) {
                crewGiven[s][c] = 0;
                reqStatus[s][c] = "NONE";
                assignedList[s][c] = "-";
            }

            sectionCrewStatus[s] = "CANCELLED";
            break;
        }

        if (crewGiven[s][k] == asked) {
            reqStatus[s][k] = "FULL";
        } else if (gasSt == "RESTRICTED" && avail >= asked && room < asked) {
            reqStatus[s][k] = "CAPPED";
        } else if (crewGiven[s][k] > 0) {
            reqStatus[s][k] = "SHORT";
        } else {
            reqStatus[s][k] = "NONE";
        }
    }

    delete[] secAssignedIdx;

    if (!cancelled) {
        sectionTotalAssigned[s] = secAssignedCnt;
        sectionCrewStatus[s] = "STAFFED";
    }
}

// Displays standby and crew table and writes the same to crew_DDMM_S.txt; params: outFile, session, worker/section/result arrays; returns: void
void saveAndShowCrew(const string& outFile, const string& dateStr, char currentShift,
                     const string* wTags, const string* wNames, const int* wHours,
                     const int standbyIdx[], const string sectionNames[], const int sectionOrder[],
                     const string gasStatuses[], const string sectionCrewStatus[],
                     const int sectionTotalAssigned[], const int crewDemand[][NUM_SKILLS],
                     const int crewGiven[][NUM_SKILLS], const string reqStatus[][NUM_SKILLS],
                     const string assignedList[][NUM_SKILLS]) {
    ofstream fout(outFile.c_str());
    string hdr = "=== CREW ASSIGNMENT (" + dateStr + " | Shift " + currentShift + ") ===";

    cout << "\n" << hdr << "\n--- Rescue Standby List ---\n";
    if (fout.is_open()) {
        fout << hdr << "\n--- Rescue Standby List ---\n";
    }

    for (int k = NUM_SKILLS - 1; k >= 0; k--) {
        string line = SKILL_NAMES[k] + ": ";
        if (standbyIdx[k] == -1) {
            line += "None";
        } else {
            line += toDisplayName(wNames[standbyIdx[k]]) + " (" + wTags[standbyIdx[k]]
                  + ", " + numToString(wHours[standbyIdx[k]]) + "h)";
        }

        cout << "  " << line << "\n";
        if (fout.is_open()) {
            fout << "  " << line << "\n";
        }
    }

    for (int ord = 0; ord < NUM_SECTIONS; ord++) {
        int s = sectionOrder[ord];

        cout << "\nSection " << (s + 1) << " (" << sectionNames[s] << ") -> Status: " << sectionCrewStatus[s]
             << " | Gas: " << gasStatuses[s] << " | Assigned: " << sectionTotalAssigned[s] << "\n";
        if (fout.is_open()) {
            fout << "\nSection " << (s + 1) << " (" << sectionNames[s] << ") -> Status: " << sectionCrewStatus[s]
                 << " | Gas: " << gasStatuses[s] << " | Assigned: " << sectionTotalAssigned[s] << "\n";
        }

        bool anyReq = false;
        for (int k = NUM_SKILLS - 1; k >= 0; k--) {
            if (crewDemand[s][k] > 0) {
                anyReq = true;

                cout << "  " << left << setw(10) << SKILL_NAMES[k]
                     << "Asked: " << setw(3) << crewDemand[s][k]
                     << "Given: " << setw(3) << crewGiven[s][k]
                     << setw(9) << reqStatus[s][k] << assignedList[s][k] << "\n";

                if (fout.is_open()) {
                    fout << "  " << left << setw(10) << SKILL_NAMES[k]
                         << "Asked: " << setw(3) << crewDemand[s][k]
                         << "Given: " << setw(3) << crewGiven[s][k]
                         << setw(9) << reqStatus[s][k] << assignedList[s][k] << "\n";
                }
            }
        }

        if (!anyReq) {
            cout << "  (No crew requests)\n";
            if (fout.is_open()) {
                fout << "  (No crew requests)\n";
            }
        }
    }

    if (fout.is_open()) {
        fout.close();
        cout << "\nSaved crew assignment to " << outFile << ".\n";
    }
}

// Runs full crew assignment in priority order, saves file, and logs ASSIGN; params: worker/section/gas/escape/output arrays; returns: void
void assignCrews(const string* wTags, const string* wNames, const char* wShifts,
                 const int* wSkills, const int* wHours, const int* wEmpNums,
                 const string* wMedDates, int workerCount,
                 const string sectionNames[], const int sectionOrder[],
                 const int crewDemand[][NUM_SKILLS], const string gasStatuses[],
                 const string escapeFlags[], const string& dateStr, char currentShift,
                 const string& actor, int*& wAssignState, int* wAssignSize,
                 int standbyIdx[], string sectionCrewStatus[],
                 int crewGiven[][NUM_SKILLS], int sectionTotalAssigned[], bool* crewAssigned) {
    string outFile = "crew_" + dateStr + "_" + currentShift + ".txt";
    if (showSavedCrew(outFile)) {
        return;
    }

    delete[] wAssignState;
    wAssignState = new int[workerCount > 0 ? workerCount : 1];
    *wAssignSize = workerCount;

    pickStandby(wShifts, wSkills, wHours, wEmpNums, wMedDates, workerCount,
                dateStr, currentShift, wAssignState, standbyIdx);

    string reqStatus[NUM_SECTIONS][NUM_SKILLS];
    string assignedList[NUM_SECTIONS][NUM_SKILLS];

    for (int s = 0; s < NUM_SECTIONS; s++) {
        sectionTotalAssigned[s] = 0;
        sectionCrewStatus[s] = "SKIPPED";

        for (int k = 0; k < NUM_SKILLS; k++) {
            crewGiven[s][k] = 0;
            reqStatus[s][k] = "NONE";
            assignedList[s][k] = "-";
        }
    }

    for (int ord = 0; ord < NUM_SECTIONS; ord++) {
        int s = sectionOrder[ord];
        string gasSt = sectionGasStatus(s + 1, gasStatuses);

        if (gasSt == "CLOSED" || gasSt == "SENSOR-FAIL") {
            sectionCrewStatus[s] = gasSt;
        } else if (escapeFlags[s] == "NO-ESCAPE" || escapeFlags[s] == "LONG-ESCAPE") {
            sectionCrewStatus[s] = escapeFlags[s];
        } else if (crewDemand[s][NUM_SKILLS - 1] <= 0) {
            sectionCrewStatus[s] = "NO-FOREMAN";
        } else {
            staffSection(s, gasSt, wTags, wNames, wSkills, wHours, wEmpNums, workerCount,
                         crewDemand, wAssignState, sectionCrewStatus, crewGiven,
                         reqStatus, assignedList, sectionTotalAssigned);
        }
    }

    saveAndShowCrew(outFile, dateStr, currentShift, wTags, wNames, wHours, standbyIdx,
                    sectionNames, sectionOrder, gasStatuses, sectionCrewStatus,
                    sectionTotalAssigned, crewDemand, crewGiven, reqStatus, assignedList);

    *crewAssigned = true;
    writeLog(dateStr, actor, "ASSIGN", outFile);
}

#endif
