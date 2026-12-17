#ifndef MODULE10_ESCAPE_H
#define MODULE10_ESCAPE_H

// ============================================================
// MODULE 10: ESCAPE ROUTE PLANNER - PROTOTYPES
// ============================================================
bool loadTunnels(int tunnels[][NUM_JUNCTIONS], bool* tunnelsLoaded);
void searchEscapePaths(int current, const int tunnels[][NUM_JUNCTIONS], const string gasStatuses[], bool visited[], int curPath[], int curLen, int curDist, int* pathCount, double* bestTime, int* bestDist, int bestPath[], int* bestLen);
string formatEscapePath(const int path[], int pathLen, const string sectionNames[]);
void planAndSaveEscapeRoutes(const int tunnels[][NUM_JUNCTIONS], const string gasStatuses[], const string sectionNames[], const string& dateStr, int escapePathCount[], double escapeBestTime[], int escapeBestDist[], string escapeBestRoute[], string escapeFlags[], bool* escapePlanned);

// ============================================================
// MODULE 10: IMPLEMENTATION
// ============================================================

// Loads the 6x6 tunnel distance matrix from tunnels.txt into a 2D array.
// Parameters: 2D tunnels array, tunnelsLoaded pointer. Returns: true if loaded.
bool loadTunnels(int tunnels[][NUM_JUNCTIONS], bool* tunnelsLoaded) {
    ifstream fin(TUNNELS_FILE.c_str());
    if (!fin.is_open()) {
        cout << "Error: Could not open " << TUNNELS_FILE << ".\n";
        return false;
    }
    for (int r = 0; r < NUM_JUNCTIONS; r++) {
        for (int c = 0; c < NUM_JUNCTIONS; c++) {
            if (!(fin >> tunnels[r][c])) {
                cout << "Error: Incomplete tunnel matrix in " << TUNNELS_FILE << ".\n";
                fin.close();
                return false;
            }
        }
    }
    fin.close();
    *tunnelsLoaded = true;
    return true;
}

// Recursively explores all simple paths from current junction to exit (0), avoiding CLOSED/SENSOR-FAIL sections.
// Parameters: current node, 2D tunnels, gasStatuses, visited, curPath/curLen/curDist, and pointer outputs for best result.
// Returns: void.
void searchEscapePaths(int current, const int tunnels[][NUM_JUNCTIONS], const string gasStatuses[],
                       bool visited[], int curPath[], int curLen, int curDist,
                       int* pathCount, double* bestTime, int* bestDist, int bestPath[], int* bestLen) {
    if (current == 0) {
        int intermediate = curLen - 2;
        if (intermediate < 0) intermediate = 0;
        double totalTime = (double)curDist / ESCAPE_WALK_SPEED + intermediate * ESCAPE_JUNCTION_DELAY;

        (*pathCount)++;
        bool isBetter = (*bestLen == 0) ||
                        (totalTime < *bestTime - 1e-9) ||
                        (fabs(totalTime - *bestTime) <= 1e-9 && curDist < *bestDist);
        if (isBetter) {
            *bestTime = totalTime;
            *bestDist = curDist;
            *bestLen = curLen;
            for (int i = 0; i < curLen; i++) bestPath[i] = curPath[i];
        }
        return;
    }

    for (int next = 0; next < NUM_JUNCTIONS; next++) {
        if (tunnels[current][next] <= 0 || visited[next]) continue;
        if (next > 0) {
            string st = getSectionGasStatus(next, gasStatuses);
            if (st == "CLOSED" || st == "SENSOR-FAIL") continue;
        }
        visited[next] = true;
        curPath[curLen] = next;
        searchEscapePaths(next, tunnels, gasStatuses, visited, curPath, curLen + 1,
                          curDist + tunnels[current][next],
                          pathCount, bestTime, bestDist, bestPath, bestLen);
        visited[next] = false;
    }
}

// Formats a junction path array as readable names (e.g. Deep_Seam -> North_Gallery -> EXIT).
// Parameters: path[], pathLen, sectionNames[]. Returns: formatted route string.
string formatEscapePath(const int path[], int pathLen, const string sectionNames[]) {
    if (pathLen <= 0) return "NONE";
    string route = "";
    for (int i = 0; i < pathLen; i++) {
        if (i > 0) route += " -> ";
        if (path[i] == 0) route += "EXIT";
        else route += (sectionNames[path[i] - 1].length() > 0 ? sectionNames[path[i] - 1] : ("Section_" + intToString(path[i])));
    }
    return route;
}

// Plans escape routes for all non-closed sections, displays the table, and writes escape_DDMM.txt.
// Parameters: tunnels, gasStatuses, sectionNames, dateStr, output arrays, escapePlanned pointer. Returns: void.
void planAndSaveEscapeRoutes(const int tunnels[][NUM_JUNCTIONS], const string gasStatuses[],
                             const string sectionNames[], const string& dateStr,
                             int escapePathCount[], double escapeBestTime[], int escapeBestDist[],
                             string escapeBestRoute[], string escapeFlags[], bool* escapePlanned) {
    string outFile = "escape_" + dateStr + ".txt";
    ofstream fout(outFile.c_str());

    cout << "\n--- Escape Route Plan (" << outFile << ") ---\n";
    cout << left << setw(16) << "Section" << setw(38) << "Best Path"
         << setw(9) << "Metres" << setw(9) << "Minutes" << setw(7) << "Paths" << "Flag\n";
    cout << "---------------------------------------------------------------------------------------------\n";
    if (fout.is_open()) {
        fout << "Escape Route Plan - Date: " << dateStr << "\n";
        fout << left << setw(16) << "Section" << setw(38) << "Best Path"
             << setw(9) << "Metres" << setw(9) << "Minutes" << setw(7) << "Paths" << "Flag\n";
        fout << "---------------------------------------------------------------------------------------------\n";
    }

    cout << fixed << setprecision(2);
    if (fout.is_open()) fout << fixed << setprecision(2);

    for (int s = 0; s < NUM_SECTIONS; s++) {
        int secNum = s + 1;
        string gasSt = getSectionGasStatus(secNum, gasStatuses);
        escapePathCount[s] = 0;
        escapeBestTime[s] = 0.0;
        escapeBestDist[s] = 0;
        escapeBestRoute[s] = "N/A";

        if (gasSt == "CLOSED" || gasSt == "SENSOR-FAIL") {
            escapeFlags[s] = gasSt;
            continue;
        }

        bool visited[NUM_JUNCTIONS] = {false, false, false, false, false, false};
        int curPath[NUM_JUNCTIONS], bestPath[NUM_JUNCTIONS];
        int bestLen = 0;
        visited[secNum] = true;
        curPath[0] = secNum;

        searchEscapePaths(secNum, tunnels, gasStatuses, visited, curPath, 1, 0,
                          &escapePathCount[s], &escapeBestTime[s], &escapeBestDist[s], bestPath, &bestLen);

        if (escapePathCount[s] == 0) {
            escapeFlags[s] = "NO-ESCAPE";
            escapeBestRoute[s] = "NONE";
        } else {
            escapeBestRoute[s] = formatEscapePath(bestPath, bestLen, sectionNames);
            escapeFlags[s] = (escapeBestTime[s] > MAX_ESCAPE_MINUTES) ? "LONG-ESCAPE" : "OK";
        }

        cout << left << setw(16) << sectionNames[s] << setw(38) << escapeBestRoute[s]
             << setw(9) << escapeBestDist[s] << setw(9) << escapeBestTime[s]
             << setw(7) << escapePathCount[s] << escapeFlags[s] << "\n";
        if (fout.is_open()) {
            fout << left << setw(16) << sectionNames[s] << setw(38) << escapeBestRoute[s]
                 << setw(9) << escapeBestDist[s] << setw(9) << escapeBestTime[s]
                 << setw(7) << escapePathCount[s] << escapeFlags[s] << "\n";
        }
    }

    if (fout.is_open()) {
        fout.close();
        cout << "Saved escape routes to " << outFile << ".\n";
    }
    *escapePlanned = true;
}

#endif
