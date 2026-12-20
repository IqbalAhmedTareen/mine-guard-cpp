#ifndef MODULE3_WORKERS_H
#define MODULE3_WORKERS_H

// Frees all dynamic worker arrays and resets count; params: worker pointers and workerCount; returns: void
void clearWorkers(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount);
int findWorker(const string* wTags, int workerCount, const string& cleanTag);
// Loads workers.txt using new[], checks tags, and writes bad lines to rejected.txt; params: worker pointers and count; returns: bool
bool loadWorkers(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount);
void saveWorkers(const string* wTags, const string* wNames, const int* wHours, const string* wMedDates, int workerCount);
void showWorkerHeader();
void showOneWorker(const string& tag, const string& name, char shift, int skill, int hours, const string& medDate);
// Displays all loaded workers in a table; params: worker arrays and workerCount; returns: void
void displayWorkers(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount);
// Grows dynamic worker arrays by 1, copies data, and frees old arrays; params: worker pointers, count, new fields; returns: void
void addWorkerToArray(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount, const string& tag, const string& name, int hours, const string& medDate, int empNum, char shift, int skill);
// Prompts for a new worker, adds them, saves file, and records undo/log; params: worker/undo arrays, dateStr, actor; returns: void
void addWorker(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);
// Changes a worker's weekly hours, saves file, and logs undo; params: worker/undo arrays, dateStr, actor; returns: void
void editWorkerHours(const string* wTags, const string* wNames, int* wHours, const string* wMedDates, int workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);
// Updates a worker's medical date, saves file, and logs undo; params: worker/undo arrays, dateStr, actor; returns: void
void editWorkerMedical(const string* wTags, const string* wNames, const int* wHours, string* wMedDates, int workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);
// Deletes a worker by tag, saves file, and logs undo; params: worker/undo arrays, count, dateStr, actor; returns: void
void deleteWorker(string* wTags, string* wNames, int* wHours, string* wMedDates, int* wEmpNums, char* wShifts, int* wSkills, int* workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);

// Frees all dynamic worker arrays and resets count; params: worker pointers and workerCount; returns: void
void clearWorkers(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
                  int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount) {
    delete[] wTags;
    delete[] wNames;
    delete[] wHours;
    delete[] wMedDates;
    delete[] wEmpNums;
    delete[] wShifts;
    delete[] wSkills;

    wTags = NULL;
    wNames = NULL;
    wHours = NULL;
    wMedDates = NULL;
    wEmpNums = NULL;
    wShifts = NULL;
    wSkills = NULL;
    *workerCount = 0;
}

// Finds a worker index by uppercase tag; params: wTags, workerCount, cleanTag; returns: index or -1
int findWorker(const string* wTags, int workerCount, const string& cleanTag) {
    for (int i = 0; i < workerCount; i++) {
        if (wTags[i] == cleanTag) {
            return i;
        }
    }
    return -1;
}

// Loads workers.txt using new[], checks tags, and writes bad lines to rejected.txt; params: worker pointers and count; returns: bool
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

    clearWorkers(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount);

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
        int empNum = 0;
        int skill = 0;
        char sh = ' ';
        char expCheck = ' ';

        string status = checkTag(rawTag, &cleanTag, &mine, &empNum, &sh, &skill, &expCheck);

        if (status != "OK") {
            frej << rawTag << " " << name << " " << hours << " " << medDate << " | " << status;
            if (status == "CHECK") {
                frej << " (expected " << expCheck << ")";
            }
            frej << "\n";
            rejected++;
        } else if (findWorker(wTags, *workerCount, cleanTag) != -1) {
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

// Saves all workers back to workers.txt with count on line 1; params: worker arrays and workerCount; returns: void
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

// Prints the worker table column headers; params: none; returns: void
void showWorkerHeader() {
    cout << "\n" << left << setw(16) << "Tag" << setw(20) << "Name"
         << setw(7) << "Shift" << setw(10) << "Skill"
         << setw(7) << "Hours" << "Last Medical\n";
    cout << "------------------------------------------------------------------------\n";
}

// Prints one formatted worker row; params: tag, name, shift, skill, hours, medDate; returns: void
void showOneWorker(const string& tag, const string& name, char shift, int skill, int hours, const string& medDate) {
    string dateFmt = medDate.substr(0, 2) + "/" + medDate.substr(2, 2);

    cout << left << setw(16) << tag << setw(20) << toDisplayName(name)
         << setw(7) << shift << setw(10) << SKILL_NAMES[skill - 1]
         << setw(7) << hours << dateFmt << "\n";
}

// Displays all loaded workers in a table; params: worker arrays and workerCount; returns: void
void displayWorkers(const string* wTags, const string* wNames, const char* wShifts,
                    const int* wSkills, const int* wHours, const string* wMedDates, int workerCount) {
    if (workerCount == 0) {
        cout << "No workers loaded. Load workers.txt first.\n";
        return;
    }

    showWorkerHeader();
    for (int i = 0; i < workerCount; i++) {
        showOneWorker(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
    }
    cout << "Total workers: " << workerCount << "\n";
}

// Grows dynamic worker arrays by 1, copies data, and frees old arrays; params: worker pointers, count, new fields; returns: void
void addWorkerToArray(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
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
        nTags[i] = wTags[i];
        nNames[i] = wNames[i];
        nHours[i] = wHours[i];
        nMed[i] = wMedDates[i];
        nEmp[i] = wEmpNums[i];
        nSh[i] = wShifts[i];
        nSk[i] = wSkills[i];
    }

    nTags[n] = tag;
    nNames[n] = name;
    nHours[n] = hours;
    nMed[n] = medDate;
    nEmp[n] = empNum;
    nSh[n] = shift;
    nSk[n] = skill;

    delete[] wTags;
    delete[] wNames;
    delete[] wHours;
    delete[] wMedDates;
    delete[] wEmpNums;
    delete[] wShifts;
    delete[] wSkills;

    wTags = nTags;
    wNames = nNames;
    wHours = nHours;
    wMedDates = nMed;
    wEmpNums = nEmp;
    wShifts = nSh;
    wSkills = nSk;
    (*workerCount)++;
}

// Prompts for a new worker, adds them, saves file, and records undo/log; params: worker/undo arrays, dateStr, actor; returns: void
void addWorker(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
               int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount,
               string undoUser[], string undoType[], string undoTag[], string undoName[],
               int undoHours[], string undoMed[], int* undoCount,
               const string& dateStr, const string& actor) {
    string rawTag, cleanTag, mine, nameInput, medDate;
    int empNum = 0;
    int skill = 0;
    int hours = 0;
    char sh = ' ';
    char expCheck = ' ';

    cout << "Enter new worker tag: ";
    getline(cin, rawTag);

    string status = checkTag(rawTag, &cleanTag, &mine, &empNum, &sh, &skill, &expCheck);
    if (status != "OK") {
        cout << "Invalid tag (" << status << "). Worker not added.\n";
        return;
    }

    if (findWorker(wTags, *workerCount, cleanTag) != -1) {
        cout << "Duplicate tag. Worker not added.\n";
        return;
    }

    cout << "Enter worker name: ";
    getline(cin, nameInput);
    string savedName = toSavedName(nameInput);
    if (savedName.length() == 0) {
        cout << "Name cannot be empty.\n";
        return;
    }

    if (!getNumber("Enter hours worked this week: ", &hours) || hours < 0) {
        cout << "Invalid hours.\n";
        return;
    }

    cout << "Enter last medical date (DDMM): ";
    getline(cin, medDate);
    if (!checkDate(medDate)) {
        cout << "Invalid medical date.\n";
        return;
    }

    addWorkerToArray(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount,
                     cleanTag, savedName, hours, medDate, empNum, sh, skill);

    saveWorkers(wTags, wNames, wHours, wMedDates, *workerCount);
    saveUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount,
             actor, "ADD", cleanTag, savedName, hours, medDate);
    writeLog(dateStr, actor, "ADD", cleanTag + " " + savedName);

    cout << "Worker " << cleanTag << " added and saved.\n";
}

// Changes a worker's weekly hours, saves file, and logs undo; params: worker/undo arrays, dateStr, actor; returns: void
void editWorkerHours(const string* wTags, const string* wNames, int* wHours, const string* wMedDates,
                     int workerCount, string undoUser[], string undoType[], string undoTag[],
                     string undoName[], int undoHours[], string undoMed[], int* undoCount,
                     const string& dateStr, const string& actor) {
    cout << "Enter worker tag to edit hours: ";
    string rawTag;
    getline(cin, rawTag);

    int idx = findWorker(wTags, workerCount, cleanUpper(rawTag));
    if (idx == -1) {
        cout << "Worker not found.\n";
        return;
    }

    int newHours = 0;
    if (!getNumber("Enter new hours worked: ", &newHours) || newHours < 0) {
        cout << "Invalid hours.\n";
        return;
    }

    int oldHours = wHours[idx];
    saveUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount,
             actor, "EDIT", wTags[idx], wNames[idx], oldHours, wMedDates[idx]);

    wHours[idx] = newHours;
    saveWorkers(wTags, wNames, wHours, wMedDates, workerCount);
    writeLog(dateStr, actor, "EDIT", wTags[idx] + " hours " + numToString(oldHours) + "->" + numToString(newHours));

    cout << "Updated hours for " << wTags[idx] << " to " << newHours << ".\n";
}

// Updates a worker's medical date, saves file, and logs undo; params: worker/undo arrays, dateStr, actor; returns: void
void editWorkerMedical(const string* wTags, const string* wNames, const int* wHours, string* wMedDates,
                       int workerCount, string undoUser[], string undoType[], string undoTag[],
                       string undoName[], int undoHours[], string undoMed[], int* undoCount,
                       const string& dateStr, const string& actor) {
    cout << "Enter worker tag to update medical date: ";
    string rawTag;
    getline(cin, rawTag);

    int idx = findWorker(wTags, workerCount, cleanUpper(rawTag));
    if (idx == -1) {
        cout << "Worker not found.\n";
        return;
    }

    cout << "Enter new medical date (DDMM): ";
    string newMed;
    getline(cin, newMed);
    if (!checkDate(newMed)) {
        cout << "Invalid date.\n";
        return;
    }

    string oldMed = wMedDates[idx];
    saveUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount,
             actor, "EDIT", wTags[idx], wNames[idx], wHours[idx], oldMed);

    wMedDates[idx] = newMed;
    saveWorkers(wTags, wNames, wHours, wMedDates, workerCount);
    writeLog(dateStr, actor, "EDIT", wTags[idx] + " med " + oldMed + "->" + newMed);

    cout << "Updated medical date for " << wTags[idx] << " to " << newMed << ".\n";
}

// Deletes a worker by tag, saves file, and logs undo; params: worker/undo arrays, count, dateStr, actor; returns: void
void deleteWorker(string* wTags, string* wNames, int* wHours, string* wMedDates,
                  int* wEmpNums, char* wShifts, int* wSkills, int* workerCount,
                  string undoUser[], string undoType[], string undoTag[], string undoName[],
                  int undoHours[], string undoMed[], int* undoCount,
                  const string& dateStr, const string& actor) {
    cout << "Enter worker tag to delete: ";
    string rawTag;
    getline(cin, rawTag);

    int idx = findWorker(wTags, *workerCount, cleanUpper(rawTag));
    if (idx == -1) {
        cout << "Worker not found.\n";
        return;
    }

    string delTag = wTags[idx];
    string delName = wNames[idx];
    string delMed = wMedDates[idx];
    int delHours = wHours[idx];

    saveUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount,
             actor, "DELETE", delTag, delName, delHours, delMed);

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

    saveWorkers(wTags, wNames, wHours, wMedDates, *workerCount);
    writeLog(dateStr, actor, "DELETE", delTag + " " + delName);

    cout << "Deleted worker " << delTag << ".\n";
}

#endif
