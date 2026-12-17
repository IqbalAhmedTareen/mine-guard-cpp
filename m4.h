#ifndef MODULE4_SEARCH_H
#define MODULE4_SEARCH_H

// ============================================================
// MODULE 4: WORKER SEARCH - PROTOTYPES
// ============================================================
bool nameContainsManual(const string& workerName, const string& query);
bool matchTagPattern(const string& tag, const string& pat, int ti, int pi);
void searchByName(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount);
void searchByTagPattern(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount);
void searchBySkill(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount);
void searchByFitness(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount, const string& todayDate);
void runWorkerSearchMenu(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount, const string& todayDate);

// ============================================================
// MODULE 4: IMPLEMENTATION
// ============================================================

// Checks manually (without find()) if workerName contains query, ignoring case and treating space as underscore.
// Parameters: workerName, query. Returns: true if matched.
bool nameContainsManual(const string& workerName, const string& query) {
    string normName = toLowerStr(underscoresToSpaces(workerName));
    string normQuery = toLowerStr(underscoresToSpaces(query));
    int nLen = (int)normName.length();
    int qLen = (int)normQuery.length();
    if (qLen == 0 || qLen > nLen) return false;

    for (int i = 0; i <= nLen - qLen; i++) {
        bool ok = true;
        for (int j = 0; j < qLen; j++) {
            if (normName[i + j] != normQuery[j]) {
                ok = false;
                break;
            }
        }
        if (ok) return true;
    }
    return false;
}

// Recursively matches a full uppercase tag against a pattern (# = 1 digit, ? = 1 char, * = 0+ chars).
// Parameters: tag, pat, ti (tag index), pi (pattern index). Returns: true if full tag matches.
bool matchTagPattern(const string& tag, const string& pat, int ti, int pi) {
    int tLen = (int)tag.length();
    int pLen = (int)pat.length();

    if (pi == pLen) return (ti == tLen);

    if (pat[pi] == '*') {
        // Match zero characters OR consume one character and stay on '*'
        if (matchTagPattern(tag, pat, ti, pi + 1)) return true;
        if (ti < tLen && matchTagPattern(tag, pat, ti + 1, pi)) return true;
        return false;
    }

    if (ti == tLen) return false;

    if (pat[pi] == '#') {
        return isdigit(tag[ti]) && matchTagPattern(tag, pat, ti + 1, pi + 1);
    }
    if (pat[pi] == '?') {
        return matchTagPattern(tag, pat, ti + 1, pi + 1);
    }
    return (tag[ti] == pat[pi]) && matchTagPattern(tag, pat, ti + 1, pi + 1);
}

// Searches workers by part of name and prints matching rows in Module 3 table format.
// Parameters: worker parallel arrays (const pointers) and workerCount. Returns: void.
void searchByName(const string* wTags, const string* wNames, const char* wShifts,
                  const int* wSkills, const int* wHours, const string* wMedDates, int workerCount) {
    cout << "Enter part of name to search: ";
    string query;
    getline(cin, query);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (nameContainsManual(wNames[i], query)) {
            if (matches == 0) printWorkerHeader();
            printWorkerRow(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
            matches++;
        }
    }
    if (matches == 0) cout << "No workers matched \"" << query << "\".\n";
    else cout << "Matches found: " << matches << "\n";
}

// Searches workers by wildcard tag pattern using recursion and prints matching rows.
// Parameters: worker parallel arrays (const pointers) and workerCount. Returns: void.
void searchByTagPattern(const string* wTags, const string* wNames, const char* wShifts,
                        const int* wSkills, const int* wHours, const string* wMedDates, int workerCount) {
    cout << "Enter tag pattern (# = digit, ? = any char, * = any chars): ";
    string rawPat;
    getline(cin, rawPat);
    string pat = trimAndUpper(rawPat);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (matchTagPattern(wTags[i], pat, 0, 0)) {
            if (matches == 0) printWorkerHeader();
            printWorkerRow(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
            matches++;
        }
    }
    if (matches == 0) cout << "No workers matched pattern \"" << pat << "\".\n";
    else cout << "Matches found: " << matches << "\n";
}

// Searches workers by skill name (case-insensitive) and prints matching rows.
// Parameters: worker parallel arrays (const pointers) and workerCount. Returns: void.
void searchBySkill(const string* wTags, const string* wNames, const char* wShifts,
                   const int* wSkills, const int* wHours, const string* wMedDates, int workerCount) {
    cout << "Enter skill name (Helper, Loader, Driller, Blaster, Foreman): ";
    string rawSkill;
    getline(cin, rawSkill);
    string target = toLowerStr(trimAndUpper(rawSkill));

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (toLowerStr(SKILL_NAMES[wSkills[i] - 1]) == target) {
            if (matches == 0) printWorkerHeader();
            printWorkerRow(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
            matches++;
        }
    }
    if (matches == 0) cout << "No workers matched skill \"" << rawSkill << "\".\n";
    else cout << "Matches found: " << matches << "\n";
}

// Searches workers by fitness status (FIT, MEDICAL-SOON, MEDICAL-DUE, REST) using Module 6.
// Parameters: worker arrays, workerCount, todayDate. Returns: void.
void searchByFitness(const string* wTags, const string* wNames, const char* wShifts,
                     const int* wSkills, const int* wHours, const string* wMedDates,
                     int workerCount, const string& todayDate) {
    cout << "Enter fitness status (FIT, MEDICAL-SOON, MEDICAL-DUE, REST): ";
    string rawStatus;
    getline(cin, rawStatus);
    string target = trimAndUpper(rawStatus);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        int days = 0;
        string status = "";
        bool eligible = false;
        evaluateWorkerFitness(wHours[i], wMedDates[i], todayDate, &days, &status, &eligible);
        if (status == target) {
            if (matches == 0) printWorkerHeader();
            printWorkerRow(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
            matches++;
        }
    }
    if (matches == 0) cout << "No workers matched status \"" << target << "\".\n";
    else cout << "Matches found: " << matches << "\n";
}

// Submenu for Module 4 worker searches (available to all roles including Guest).
// Parameters: worker arrays, workerCount, todayDate. Returns: void.
void runWorkerSearchMenu(const string* wTags, const string* wNames, const char* wShifts,
                         const int* wSkills, const int* wHours, const string* wMedDates,
                         int workerCount, const string& todayDate) {
    if (workerCount == 0) {
        cout << "No workers loaded. Load workers.txt first.\n";
        return;
    }
    cout << "\n--- Worker Search ---\n"
         << "1. Search by Name\n"
         << "2. Search by Tag Pattern (Recursive)\n"
         << "3. Search by Skill Name\n"
         << "4. Search by Fitness Status\n";
    int opt = 0;
    if (!readIntSafe("Search option: ", &opt)) {
        cout << "Invalid input.\n";
        return;
    }
    if (opt == 1) searchByName(wTags, wNames, wShifts, wSkills, wHours, wMedDates, workerCount);
    else if (opt == 2) searchByTagPattern(wTags, wNames, wShifts, wSkills, wHours, wMedDates, workerCount);
    else if (opt == 3) searchBySkill(wTags, wNames, wShifts, wSkills, wHours, wMedDates, workerCount);
    else if (opt == 4) searchByFitness(wTags, wNames, wShifts, wSkills, wHours, wMedDates, workerCount, todayDate);
    else cout << "Invalid search option.\n";
}

#endif
