#ifndef MODULE10_ESCAPE_H
#define MODULE10_ESCAPE_H

bool loadTunnels(int tunnels[][NUM_JUNCTIONS], bool* tunnelsLoaded);
void findEscapePaths(int current, const int tunnels[][NUM_JUNCTIONS], const string gasStatuses[], bool visited[], int curPath[], int curLen, int curDist, int* pathCount, double* bestTime, int* bestDist, int bestPath[], int* bestLen);
string pathToText(const int path[], int pathLen, const string sectionNames[]);
void planEscapeRoutes(const int tunnels[][NUM_JUNCTIONS], const string gasStatuses[], const string sectionNames[], const string& dateStr, int escapePathCount[], double escapeBestTime[], int escapeBestDist[], string escapeBestRoute[], string escapeFlags[], bool* escapePlanned);

// Loads the 6x6 tunnel distance matrix from tunnels.txt; params: tunnels[][], tunnelsLoaded; returns: bool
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

// Recursively finds all safe simple paths to exit 0 and tracks best time/distance; params: current, tunnels, gasStatuses, visited, path/best outputs; returns: void
void findEscapePaths(int current, const int tunnels[][NUM_JUNCTIONS], const string gasStatuses[],
                     bool visited[], int curPath[], int curLen, int curDist,
                     int* pathCount, double* bestTime, int* bestDist, int bestPath[], int* bestLen) {
    if (current == 0) {
        int intermediate = curLen - 2;
        if (intermediate < 0) {
            intermediate = 0;
        }

        double totalTime = (double)curDist / ESCAPE_WALK_SPEED + intermediate * ESCAPE_JUNCTION_DELAY;
        (*pathCount)++;

        bool isBetter = (*bestLen == 0) ||
                        (totalTime < *bestTime - 1e-9) ||
                        (fabs(totalTime - *bestTime) <= 1e-9 && curDist < *bestDist);

        if (isBetter) {
            *bestTime = totalTime;
            *bestDist = curDist;
            *bestLen = curLen;

            for (int i = 0; i < curLen; i++) {
                bestPath[i] = curPath[i];
            }
        }
        return;
    }

    for (int next = 0; next < NUM_JUNCTIONS; next++) {
        if (tunnels[current][next] <= 0 || visited[next]) {
            continue;
        }

        if (next > 0) {
            string st = sectionGasStatus(next, gasStatuses);
            if (st == "CLOSED" || st == "SENSOR-FAIL") {
                continue;
            }
        }

        visited[next] = true;
        curPath[curLen] = next;

        findEscapePaths(next, tunnels, gasStatuses, visited, curPath, curLen + 1,
                        curDist + tunnels[current][next],
                        pathCount, bestTime, bestDist, bestPath, bestLen);

        visited[next] = false;
    }
}

// Formats a junction path array into section names ending with EXIT; params: path[], pathLen, sectionNames[]; returns: route string
string pathToText(const int path[], int pathLen, const string sectionNames[]) {
    if (pathLen <= 0) {
        return "NONE";
    }

    string route = "";
    for (int i = 0; i < pathLen; i++) {
        if (i > 0) {
            route += " -> ";
        }

        if (path[i] == 0) {
            route += "EXIT";
        } else {
            route += (sectionNames[path[i] - 1].length() > 0 ? sectionNames[path[i] - 1] : ("Section_" + numToString(path[i])));
        }
    }

    return route;
}

// Plans escape routes for all non-closed sections, prints table, and writes escape_DDMM.txt; params: tunnels, gas, sections, date, outputs; returns: void
void planEscapeRoutes(const int tunnels[][NUM_JUNCTIONS], const string gasStatuses[],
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
    if (fout.is_open()) {
        fout << fixed << setprecision(2);
    }

    for (int s = 0; s < NUM_SECTIONS; s++) {
        int secNum = s + 1;
        string gasSt = sectionGasStatus(secNum, gasStatuses);

        escapePathCount[s] = 0;
        escapeBestTime[s] = 0.0;
        escapeBestDist[s] = 0;
        escapeBestRoute[s] = "N/A";

        if (gasSt == "CLOSED" || gasSt == "SENSOR-FAIL") {
            escapeFlags[s] = gasSt;
            continue;
        }

        bool visited[NUM_JUNCTIONS] = {false, false, false, false, false, false};
        int curPath[NUM_JUNCTIONS];
        int bestPath[NUM_JUNCTIONS];
        int bestLen = 0;

        visited[secNum] = true;
        curPath[0] = secNum;

        findEscapePaths(secNum, tunnels, gasStatuses, visited, curPath, 1, 0,
                        &escapePathCount[s], &escapeBestTime[s], &escapeBestDist[s], bestPath, &bestLen);

        if (escapePathCount[s] == 0) {
            escapeFlags[s] = "NO-ESCAPE";
            escapeBestRoute[s] = "NONE";
        } else {
            escapeBestRoute[s] = pathToText(bestPath, bestLen, sectionNames);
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
