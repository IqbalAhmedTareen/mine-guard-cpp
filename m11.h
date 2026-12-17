#ifndef MODULE11_LOG_UNDO_H
#define MODULE11_LOG_UNDO_H

// ============================================================
// MODULE 11: SHIFT LOG AND UNDO - PROTOTYPES
// ============================================================
int getNextLogSerial(const string& dateStr);
void appendLog(const string& dateStr, const string& username, const string& action, const string& details);
void showLastLogs();
void pushUndo(string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& actor, const string& type, const string& tag, const string& name, int hours, const string& med);
void performUndo(string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount, const string& dateStr, const string& actor);

// ============================================================
// MODULE 11: IMPLEMENTATION
// ============================================================

// Reads the last line of mine_log.txt to find the next serial number for dateStr.
// Parameters: dateStr (DDMM). Returns: next serial integer (starts at 1 on new date).
int getNextLogSerial(const string& dateStr) {
    ifstream fin(LOG_FILE.c_str());
    if (!fin.is_open()) return 1;

    string line, lastLine = "";
    while (getline(fin, line)) {
        if (line.length() >= 9) {
            lastLine = line;
        }
    }
    fin.close();

    if (lastLine.length() < 9) return 1;
    string lastDate = lastLine.substr(0, 4);
    if (lastDate != dateStr) return 1;

    int serial = 0;
    for (int i = 5; i < 9; i++) {
        if (!isdigit(lastLine[i])) return 1;
        serial = serial * 10 + (lastLine[i] - '0');
    }
    return serial + 1;
}

// Appends one formatted log entry to mine_log.txt.
// Parameters: dateStr, username, action, details. Returns: void.
void appendLog(const string& dateStr, const string& username, const string& action, const string& details) {
    int serial = getNextLogSerial(dateStr);
    string serialStr = intToString(serial);
    while ((int)serialStr.length() < 4) {
        serialStr = "0" + serialStr;
    }

    ofstream fout(LOG_FILE.c_str(), ios::app);
    if (!fout.is_open()) return;
    fout << dateStr << "-" << serialStr << " > " << username
         << " > " << action << " > " << details << "\n";
    fout.close();
}

// Displays the last 10 lines of mine_log.txt with the newest at the top.
// Parameters: none. Returns: void.
void showLastLogs() {
    ifstream fin(LOG_FILE.c_str());
    if (!fin.is_open()) {
        cout << "No log file found yet.\n";
        return;
    }

    string recent[LOG_VIEW_COUNT];
    int count = 0;
    string line;
    while (getline(fin, line)) {
        if (line.length() == 0) continue;
        if (count < LOG_VIEW_COUNT) {
            recent[count++] = line;
        } else {
            for (int i = 0; i < LOG_VIEW_COUNT - 1; i++) {
                recent[i] = recent[i + 1];
            }
            recent[LOG_VIEW_COUNT - 1] = line;
        }
    }
    fin.close();

    cout << "\n--- Last " << count << " Log Entries (Newest First) ---\n";
    for (int i = count - 1; i >= 0; i--) {
        cout << recent[i] << "\n";
    }
}

// Records a worker change (ADD, EDIT, or DELETE) in the 3-slot undo history.
// Parameters: undo arrays, undoCount pointer, actor, type, tag, name, hours, med. Returns: void.
void pushUndo(string undoUser[], string undoType[], string undoTag[], string undoName[],
              int undoHours[], string undoMed[], int* undoCount,
              const string& actor, const string& type, const string& tag,
              const string& name, int hours, const string& med) {
    if (*undoCount == MAX_UNDO) {
        for (int i = 0; i < MAX_UNDO - 1; i++) {
            undoUser[i] = undoUser[i + 1];
            undoType[i] = undoType[i + 1];
            undoTag[i] = undoTag[i + 1];
            undoName[i] = undoName[i + 1];
            undoHours[i] = undoHours[i + 1];
            undoMed[i] = undoMed[i + 1];
        }
        *undoCount = MAX_UNDO - 1;
    }
    int pos = *undoCount;
    undoUser[pos] = actor;
    undoType[pos] = type;
    undoTag[pos] = tag;
    undoName[pos] = name;
    undoHours[pos] = hours;
    undoMed[pos] = med;
    (*undoCount)++;
}

// Reverses the newest worker change if it belongs to the current user, then saves and logs.
// Parameters: undo arrays, worker dynamic arrays, workerCount pointer, dateStr, actor. Returns: void.
void performUndo(string undoUser[], string undoType[], string undoTag[], string undoName[],
                 int undoHours[], string undoMed[], int* undoCount,
                 string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
                 int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount,
                 const string& dateStr, const string& actor) {
    if (*undoCount == 0) {
        cout << "Nothing to undo.\n";
        return;
    }
    int top = *undoCount - 1;
    if (undoUser[top] != actor) {
        cout << "Refused: newest change belongs to " << undoUser[top] << ", not " << actor << ".\n";
        return;
    }

    string type = undoType[top];
    string tag = undoTag[top];
    if (type == "ADD") {
        int idx = findWorkerByTag(wTags, *workerCount, tag);
        if (idx != -1) {
            for (int i = idx; i < *workerCount - 1; i++) {
                wTags[i] = wTags[i + 1]; wNames[i] = wNames[i + 1];
                wHours[i] = wHours[i + 1]; wMedDates[i] = wMedDates[i + 1];
                wEmpNums[i] = wEmpNums[i + 1]; wShifts[i] = wShifts[i + 1]; wSkills[i] = wSkills[i + 1];
            }
            (*workerCount)--;
        }
    } else if (type == "EDIT") {
        int idx = findWorkerByTag(wTags, *workerCount, tag);
        if (idx != -1) {
            wHours[idx] = undoHours[top];
            wMedDates[idx] = undoMed[top];
        }
    } else if (type == "DELETE") {
        string cleanTag, mine;
        int empNum = 0, skill = 0;
        char sh = ' ', expCheck = ' ';
        decodeTag(tag, &cleanTag, &mine, &empNum, &sh, &skill, &expCheck);
        growAndAppendWorker(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount,
                            cleanTag, undoName[top], undoHours[top], undoMed[top], empNum, sh, skill);
    }

    (*undoCount)--;
    saveWorkers(wTags, wNames, wHours, wMedDates, *workerCount);
    appendLog(dateStr, actor, "UNDO", type + " " + tag);
    cout << "Undo successful: reversed " << type << " on " << tag << ".\n";
}

#endif
