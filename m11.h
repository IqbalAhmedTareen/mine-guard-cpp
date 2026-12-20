#ifndef MODULE11_LOG_UNDO_H
#define MODULE11_LOG_UNDO_H

int nextLogNumber(const string& dateStr);
void writeLog(const string& dateStr, const string& username, const string& action, const string& details);
void viewLogs();
void saveUndo(string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& actor, const string& type, const string& tag, const string& name, int hours, const string& med);
void undoLastChange(string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount, const string& dateStr, const string& actor);

// Reads last line of mine_log.txt to get next serial for dateStr; params: dateStr; returns: int next serial
int nextLogNumber(const string& dateStr) {
    ifstream fin(LOG_FILE.c_str());
    if (!fin.is_open()) {
        return 1;
    }

    string line;
    string lastLine = "";

    while (getline(fin, line)) {
        if (line.length() >= 9) {
            lastLine = line;
        }
    }
    fin.close();

    if (lastLine.length() < 9) {
        return 1;
    }

    string lastDate = lastLine.substr(0, 4);
    if (lastDate != dateStr) {
        return 1;
    }

    int serial = 0;
    for (int i = 5; i < 9; i++) {
        if (!isdigit(lastLine[i])) {
            return 1;
        }
        serial = serial * 10 + (lastLine[i] - '0');
    }

    return serial + 1;
}

// Appends one formatted action line to mine_log.txt; params: dateStr, username, action, details; returns: void
void writeLog(const string& dateStr, const string& username, const string& action, const string& details) {
    int serial = nextLogNumber(dateStr);
    string serialStr = numToString(serial);

    while ((int)serialStr.length() < 4) {
        serialStr = "0" + serialStr;
    }

    ofstream fout(LOG_FILE.c_str(), ios::app);
    if (!fout.is_open()) {
        return;
    }

    fout << dateStr << "-" << serialStr << " > " << username
         << " > " << action << " > " << details << "\n";

    fout.close();
}

// Displays the last 10 lines of mine_log.txt newest first; params: none; returns: void
void viewLogs() {
    ifstream fin(LOG_FILE.c_str());
    if (!fin.is_open()) {
        cout << "No log file found yet.\n";
        return;
    }

    string recent[LOG_VIEW_COUNT];
    int count = 0;
    string line;

    while (getline(fin, line)) {
        if (line.length() == 0) {
            continue;
        }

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

// Stores a worker change in the 3-slot undo history; params: undo arrays, undoCount, actor, type, tag, name, hours, med; returns: void
void saveUndo(string undoUser[], string undoType[], string undoTag[], string undoName[],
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

// Reverses the newest worker change if owned by actor, saves file, and logs UNDO; params: undo/worker arrays, dateStr, actor; returns: void
void undoLastChange(string undoUser[], string undoType[], string undoTag[], string undoName[],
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
        int idx = findWorker(wTags, *workerCount, tag);
        if (idx != -1) {
            for (int i = idx; i < *workerCount - 1; i++) {
                wTags[i] = wTags[i + 1];
                wNames[i] = wNames[i + 1];
                wHours[i] = wHours[i + 1];
                wMedDates[i] = wMedDates[i + 1];
                wEmpNums[i] = wEmpNums[i + 1];
                wShifts[i] = wShifts[i + 1];
                wSkills[i] = wSkills[i + 1];
            }
            (*workerCount)--;
        }
    } else if (type == "EDIT") {
        int idx = findWorker(wTags, *workerCount, tag);
        if (idx != -1) {
            wHours[idx] = undoHours[top];
            wMedDates[idx] = undoMed[top];
        }
    } else if (type == "DELETE") {
        string cleanTag, mine;
        int empNum = 0;
        int skill = 0;
        char sh = ' ';
        char expCheck = ' ';

        checkTag(tag, &cleanTag, &mine, &empNum, &sh, &skill, &expCheck);
        addWorkerToArray(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount,
                         cleanTag, undoName[top], undoHours[top], undoMed[top], empNum, sh, skill);
    }

    (*undoCount)--;
    saveWorkers(wTags, wNames, wHours, wMedDates, *workerCount);
    writeLog(dateStr, actor, "UNDO", type + " " + tag);

    cout << "Undo successful: reversed " << type << " on " << tag << ".\n";
}

#endif
