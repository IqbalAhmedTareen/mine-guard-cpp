#ifndef MODULE3_WORKERS_H
#define MODULE3_WORKERS_H

// ============================================================
// MODULE 3: WORKER REGISTRY - PROTOTYPES
// ============================================================
void freeWorkers(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount);
int findWorkerByTag(const string* wTags, int workerCount, const string& cleanTag);
bool loadWorkers(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount);
void saveWorkers(const string* wTags, const string* wNames, const int* wHours, const string* wMedDates, int workerCount);
void printWorkerHeader();
void printWorkerRow(const string& tag, const string& name, char shift, int skill, int hours, const string& medDate);
void showWorkers(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount);
void growAndAppendWorker(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount, const string& tag, const string& name, int hours, const string& medDate, int empNum, char shift, int skill);
void addWorker(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);
void editWorkerHours(const string* wTags, const string* wNames, int* wHours, const string* wMedDates, int workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);
void editWorkerMedical(const string* wTags, const string* wNames, const int* wHours, string* wMedDates, int workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);
void deleteWorker(string* wTags, string* wNames, int* wHours, string* wMedDates, int* wEmpNums, char* wShifts, int* wSkills, int* workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);

// ============================================================
// MODULE 3: WORKER REGISTRY IMPLEMENTATION
// ============================================================

// Frees all dynamic parallel worker arrays and resets pointers to NULL.
// Parameters: references to worker array pointers and workerCount pointer. Returns: void.
void freeWorkers(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
                 int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount) {
    delete[] wTags;     wTags = NULL;
    delete[] wNames;    wNames = NULL;
    delete[] wHours;    wHours = NULL;
    delete[] wMedDates; wMedDates = NULL;
    delete[] wEmpNums;  wEmpNums = NULL;
    delete[] wShifts;   wShifts = NULL;
    delete[] wSkills;   wSkills = NULL;
    *workerCount = 0;
}

// Searches for a worker by uppercase tag in the dynamic wTags array.
// Parameters: wTags pointer, workerCount, cleanTag. Returns: index or -1 if not found.
int findWorkerByTag(const string* wTags, int workerCount, const string& cleanTag) {
    for (int i = 0; i < workerCount; i++) {
        if (wTags[i] == cleanTag) return i;
    }
    return -1;
}

// Loads workers.txt using new[] of exact file count, validates with Module 2, writes rejected.txt.
// Parameters: references to dynamic worker array pointers and workerCount pointer. Returns: true if opened.
bool loadWorkers(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
                 int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount) {
    ifstream fin(WORKERS_FILE.c_str());
    if (!fin.is_open()) {
        cout << "Error: Could not open " << WORKERS_FILE << ".\n";
        return false;
    }
    int totalLines = 0;
    if (!(fin >> totalLines) || totalLines < 0) {
        cout << "Error: Invalid count on first line of " << WORKERS_FILE << ".\n";
        fin.close();
        return false;
    }

    freeWorkers(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount);
    if (totalLines > 0) {
        wTags = new string[totalLines];
        wNames = new string[totalLines];
        wHours = new int[totalLines];
        wMedDates = new string[totalLines];
        wEmpNums = new int[totalLines];
        wShifts = new char[totalLines];
        wSkills = new int[totalLines];
    }

    ofstream frej(REJECTED_FILE.c_str());
    int rejected = 0;
    string rawTag, name, medDate;
    int hours = 0;

    for (int i = 0; i < totalLines && (fin >> rawTag >> name >> hours >> medDate); i++) {
        string cleanTag, mine;
        int empNum = 0, skill = 0;
        char sh = ' ', expCheck = ' ';
        string status = decodeTag(rawTag, &cleanTag, &mine, &empNum, &sh, &skill, &expCheck);

        if (status != "OK") {
            frej << rawTag << " " << name << " " << hours << " " << medDate << " | " << status;
            if (status == "CHECK") frej << " (expected " << expCheck << ")";
            frej << "\n";
            rejected++;
        } else if (findWorkerByTag(wTags, *workerCount, cleanTag) != -1) {
            frej << rawTag << " " << name << " " << hours << " " << medDate << " | DUPLICATE\n";
            rejected++;
        } else {
            int pos = *workerCount;
            wTags[pos] = cleanTag;
            wNames[pos] = name;
            wHours[pos] = hours;
            wMedDates[pos] = medDate;
            wEmpNums[pos] = empNum;
            wShifts[pos] = sh;
            wSkills[pos] = skill;
            (*workerCount)++;
        }
    }
    fin.close();
    frej.close();
    cout << "Loaded " << *workerCount << " workers. Rejected " << rejected << " line(s) (see " << REJECTED_FILE << ").\n";
    return true;
}

// Rewrites workers.txt immediately with the current workerCount on line 1.
// Parameters: worker arrays (const pointers) and workerCount. Returns: void.
void saveWorkers(const string* wTags, const string* wNames, const int* wHours, const string* wMedDates, int workerCount) {
    ofstream fout(WORKERS_FILE.c_str());
    if (!fout.is_open()) {
        cout << "Error: Could not save " << WORKERS_FILE << ".\n";
        return;
    }
    fout << workerCount << "\n";
    for (int i = 0; i < workerCount; i++) {
        fout << wTags[i] << " " << wNames[i] << " " << wHours[i] << " " << wMedDates[i] << "\n";
    }
    fout.close();
}

// Prints the header row for the aligned worker table.
// Parameters: none. Returns: void.
void printWorkerHeader() {
    cout << "\n" << left << setw(16) << "Tag" << setw(20) << "Name"
         << setw(7) << "Shift" << setw(10) << "Skill"
         << setw(7) << "Hours" << "Last Medical\n";
    cout << "------------------------------------------------------------------------\n";
}

// Prints one worker row in the aligned table (spaces in name, DD/MM date).
// Parameters: tag, name, shift, skill, hours, medDate. Returns: void.
void printWorkerRow(const string& tag, const string& name, char shift, int skill, int hours, const string& medDate) {
    string dateFmt = medDate.substr(0, 2) + "/" + medDate.substr(2, 2);
    cout << left << setw(16) << tag << setw(20) << underscoresToSpaces(name)
         << setw(7) << shift << setw(10) << SKILL_NAMES[skill - 1]
         << setw(7) << hours << dateFmt << "\n";
}

// Displays all loaded workers in an aligned table.
// Parameters: worker arrays (const pointers) and workerCount. Returns: void.
void showWorkers(const string* wTags, const string* wNames, const char* wShifts,
                 const int* wSkills, const int* wHours, const string* wMedDates, int workerCount) {
    if (workerCount == 0) {
        cout << "No workers loaded. Load workers.txt first.\n";
        return;
    }
    printWorkerHeader();
    for (int i = 0; i < workerCount; i++) {
        printWorkerRow(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
    }
    cout << "Total workers: " << workerCount << "\n";
}

// Grows all dynamic worker arrays by +1, copies existing records, appends the new worker, and frees old arrays.
// Parameters: worker array pointer references, workerCount pointer, new worker fields. Returns: void.
void growAndAppendWorker(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
                         int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount,
                         const string& tag, const string& name, int hours, const string& medDate,
                         int empNum, char shift, int skill) {
    int n = *workerCount;
    string* nTags = new string[n + 1];
    string* nNames = new string[n + 1];
    int* nHours = new int[n + 1];
    string* nMed = new string[n + 1];
    int* nEmp = new int[n + 1];
    char* nSh = new char[n + 1];
    int* nSk = new int[n + 1];

    for (int i = 0; i < n; i++) {
        nTags[i] = wTags[i]; nNames[i] = wNames[i]; nHours[i] = wHours[i];
        nMed[i] = wMedDates[i]; nEmp[i] = wEmpNums[i]; nSh[i] = wShifts[i]; nSk[i] = wSkills[i];
    }
    nTags[n] = tag; nNames[n] = name; nHours[n] = hours;
    nMed[n] = medDate; nEmp[n] = empNum; nSh[n] = shift; nSk[n] = skill;

    delete[] wTags; delete[] wNames; delete[] wHours; delete[] wMedDates;
    delete[] wEmpNums; delete[] wShifts; delete[] wSkills;

    wTags = nTags; wNames = nNames; wHours = nHours; wMedDates = nMed;
    wEmpNums = nEmp; wShifts = nSh; wSkills = nSk;
    (*workerCount)++;
}

// Prompts to add a new worker, grows arrays, saves workers.txt, and records undo/log.
// Parameters: worker arrays, undo arrays, dateStr, actor. Returns: void.
void addWorker(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
               int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount,
               string undoUser[], string undoType[], string undoTag[], string undoName[],
               int undoHours[], string undoMed[], int* undoCount,
               const string& dateStr, const string& actor) {
    string rawTag, cleanTag, mine, nameInput, medDate;
    int empNum = 0, skill = 0, hours = 0;
    char sh = ' ', expCheck = ' ';

    cout << "Enter new worker tag: ";
    getline(cin, rawTag);
    string status = decodeTag(rawTag, &cleanTag, &mine, &empNum, &sh, &skill, &expCheck);
    if (status != "OK") {
        cout << "Invalid tag (" << status << "). Worker not added.\n";
        return;
    }
    if (findWorkerByTag(wTags, *workerCount, cleanTag) != -1) {
        cout << "Duplicate tag. Worker not added.\n";
        return;
    }
    cout << "Enter worker name: ";
    getline(cin, nameInput);
    string savedName = spacesToUnderscores(nameInput);
    if (savedName.length() == 0) {
        cout << "Name cannot be empty.\n";
        return;
    }
    if (!readIntSafe("Enter hours worked this week: ", &hours) || hours < 0) {
        cout << "Invalid hours.\n";
        return;
    }
    cout << "Enter last medical date (DDMM): ";
    getline(cin, medDate);
    if (!isValidDDMM(medDate)) {
        cout << "Invalid medical date.\n";
        return;
    }

    growAndAppendWorker(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount,
                        cleanTag, savedName, hours, medDate, empNum, sh, skill);
    saveWorkers(wTags, wNames, wHours, wMedDates, *workerCount);
    pushUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount,
             actor, "ADD", cleanTag, savedName, hours, medDate);
    appendLog(dateStr, actor, "ADD", cleanTag + " " + savedName);
    cout << "Worker " << cleanTag << " added and saved.\n";
}

// Updates hours worked for an existing worker, saves workers.txt, and records undo/log.
// Parameters: worker arrays, undo arrays, dateStr, actor. Returns: void.
void editWorkerHours(const string* wTags, const string* wNames, int* wHours, const string* wMedDates,
                     int workerCount, string undoUser[], string undoType[], string undoTag[],
                     string undoName[], int undoHours[], string undoMed[], int* undoCount,
                     const string& dateStr, const string& actor) {
    cout << "Enter worker tag to edit hours: ";
    string rawTag;
    getline(cin, rawTag);
    int idx = findWorkerByTag(wTags, workerCount, trimAndUpper(rawTag));
    if (idx == -1) {
        cout << "Worker not found.\n";
        return;
    }
    int newHours = 0;
    if (!readIntSafe("Enter new hours worked: ", &newHours) || newHours < 0) {
        cout << "Invalid hours.\n";
        return;
    }
    int oldHours = wHours[idx];
    pushUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount,
             actor, "EDIT", wTags[idx], wNames[idx], oldHours, wMedDates[idx]);
    wHours[idx] = newHours;
    saveWorkers(wTags, wNames, wHours, wMedDates, workerCount);
    appendLog(dateStr, actor, "EDIT", wTags[idx] + " hours " + intToString(oldHours) + "->" + intToString(newHours));
    cout << "Updated hours for " << wTags[idx] << " to " << newHours << ".\n";
}

// Updates last medical date for an existing worker, saves workers.txt, and records undo/log.
// Parameters: worker arrays, undo arrays, dateStr, actor. Returns: void.
void editWorkerMedical(const string* wTags, const string* wNames, const int* wHours, string* wMedDates,
                       int workerCount, string undoUser[], string undoType[], string undoTag[],
                       string undoName[], int undoHours[], string undoMed[], int* undoCount,
                       const string& dateStr, const string& actor) {
    cout << "Enter worker tag to update medical date: ";
    string rawTag;
    getline(cin, rawTag);
    int idx = findWorkerByTag(wTags, workerCount, trimAndUpper(rawTag));
    if (idx == -1) {
        cout << "Worker not found.\n";
        return;
    }
    cout << "Enter new medical date (DDMM): ";
    string newMed;
    getline(cin, newMed);
    if (!isValidDDMM(newMed)) {
        cout << "Invalid date.\n";
        return;
    }
    string oldMed = wMedDates[idx];
    pushUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount,
             actor, "EDIT", wTags[idx], wNames[idx], wHours[idx], oldMed);
    wMedDates[idx] = newMed;
    saveWorkers(wTags, wNames, wHours, wMedDates, workerCount);
    appendLog(dateStr, actor, "EDIT", wTags[idx] + " med " + oldMed + "->" + newMed);
    cout << "Updated medical date for " << wTags[idx] << " to " << newMed << ".\n";
}

// Deletes a worker by tag, saves workers.txt, and records undo/log.
// Parameters: worker arrays, workerCount pointer, undo arrays, dateStr, actor. Returns: void.
void deleteWorker(string* wTags, string* wNames, int* wHours, string* wMedDates,
                  int* wEmpNums, char* wShifts, int* wSkills, int* workerCount,
                  string undoUser[], string undoType[], string undoTag[], string undoName[],
                  int undoHours[], string undoMed[], int* undoCount,
                  const string& dateStr, const string& actor) {
    cout << "Enter worker tag to delete: ";
    string rawTag;
    getline(cin, rawTag);
    int idx = findWorkerByTag(wTags, *workerCount, trimAndUpper(rawTag));
    if (idx == -1) {
        cout << "Worker not found.\n";
        return;
    }
    string delTag = wTags[idx], delName = wNames[idx], delMed = wMedDates[idx];
    int delHours = wHours[idx];
    pushUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount,
             actor, "DELETE", delTag, delName, delHours, delMed);

    for (int i = idx; i < *workerCount - 1; i++) {
        wTags[i] = wTags[i + 1]; wNames[i] = wNames[i + 1];
        wHours[i] = wHours[i + 1]; wMedDates[i] = wMedDates[i + 1];
        wEmpNums[i] = wEmpNums[i + 1]; wShifts[i] = wShifts[i + 1]; wSkills[i] = wSkills[i + 1];
    }
    (*workerCount)--;
    saveWorkers(wTags, wNames, wHours, wMedDates, *workerCount);
    appendLog(dateStr, actor, "DELETE", delTag + " " + delName);
    cout << "Deleted worker " << delTag << ".\n";
}

#endif
