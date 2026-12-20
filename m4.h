#ifndef MODULE4_SEARCH_H
#define MODULE4_SEARCH_H

bool nameMatches(const string& workerName, const string& query);
bool matchPattern(const string& tag, const string& pat, int ti, int pi);
// Searches workers by partial name and prints matches; params: worker arrays and workerCount; returns: void
void searchByName(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount);
// Searches workers by recursive tag pattern and prints matches; params: worker arrays and workerCount; returns: void
void searchByTag(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount);
// Searches workers by skill name and prints matches; params: worker arrays and workerCount; returns: void
void searchBySkill(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount);
// Searches workers by fitness status using Module 6; params: worker arrays, workerCount, todayDate; returns: void
void searchByFitness(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount, const string& todayDate);
// Shows worker search submenu and runs selected search; params: worker arrays, workerCount, todayDate; returns: void
void searchMenu(const string* wTags, const string* wNames, const char* wShifts, const int* wSkills, const int* wHours, const string* wMedDates, int workerCount, const string& todayDate);

// Checks if workerName contains query without find(), ignoring case/underscores; params: workerName, query; returns: bool
bool nameMatches(const string& workerName, const string& query) {
    string normName = makeLower(toDisplayName(workerName));
    string normQuery = makeLower(toDisplayName(query));

    int nLen = (int)normName.length();
    int qLen = (int)normQuery.length();

    if (qLen == 0 || qLen > nLen) {
        return false;
    }

    for (int i = 0; i <= nLen - qLen; i++) {
        bool ok = true;
        for (int j = 0; j < qLen; j++) {
            if (normName[i + j] != normQuery[j]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            return true;
        }
    }

    return false;
}

// Recursively matches a full tag against a wildcard pattern (#, ?, *); params: tag, pat, ti, pi; returns: bool
bool matchPattern(const string& tag, const string& pat, int ti, int pi) {
    int tLen = (int)tag.length();
    int pLen = (int)pat.length();

    if (pi == pLen) {
        return (ti == tLen);
    }

    if (pat[pi] == '*') {
        if (matchPattern(tag, pat, ti, pi + 1)) {
            return true;
        }
        if (ti < tLen && matchPattern(tag, pat, ti + 1, pi)) {
            return true;
        }
        return false;
    }

    if (ti == tLen) {
        return false;
    }

    if (pat[pi] == '#') {
        return isdigit(tag[ti]) && matchPattern(tag, pat, ti + 1, pi + 1);
    }

    if (pat[pi] == '?') {
        return matchPattern(tag, pat, ti + 1, pi + 1);
    }

    return (tag[ti] == pat[pi]) && matchPattern(tag, pat, ti + 1, pi + 1);
}

// Searches workers by partial name and prints matches; params: worker arrays and workerCount; returns: void
void searchByName(const string* wTags, const string* wNames, const char* wShifts,
                  const int* wSkills, const int* wHours, const string* wMedDates, int workerCount) {
    cout << "Enter part of name to search: ";
    string query;
    getline(cin, query);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (nameMatches(wNames[i], query)) {
            if (matches == 0) {
                showWorkerHeader();
            }
            showOneWorker(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No workers matched \"" << query << "\".\n";
    } else {
        cout << "Matches found: " << matches << "\n";
    }
}

// Searches workers by recursive tag pattern and prints matches; params: worker arrays and workerCount; returns: void
void searchByTag(const string* wTags, const string* wNames, const char* wShifts,
                 const int* wSkills, const int* wHours, const string* wMedDates, int workerCount) {
    cout << "Enter tag pattern (# = digit, ? = any char, * = any chars): ";
    string rawPat;
    getline(cin, rawPat);
    string pat = cleanUpper(rawPat);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (matchPattern(wTags[i], pat, 0, 0)) {
            if (matches == 0) {
                showWorkerHeader();
            }
            showOneWorker(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No workers matched pattern \"" << pat << "\".\n";
    } else {
        cout << "Matches found: " << matches << "\n";
    }
}

// Searches workers by skill name and prints matches; params: worker arrays and workerCount; returns: void
void searchBySkill(const string* wTags, const string* wNames, const char* wShifts,
                   const int* wSkills, const int* wHours, const string* wMedDates, int workerCount) {
    cout << "Enter skill name (Helper, Loader, Driller, Blaster, Foreman): ";
    string rawSkill;
    getline(cin, rawSkill);
    string target = makeLower(cleanUpper(rawSkill));

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        if (makeLower(SKILL_NAMES[wSkills[i] - 1]) == target) {
            if (matches == 0) {
                showWorkerHeader();
            }
            showOneWorker(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No workers matched skill \"" << rawSkill << "\".\n";
    } else {
        cout << "Matches found: " << matches << "\n";
    }
}

// Searches workers by fitness status using Module 6; params: worker arrays, workerCount, todayDate; returns: void
void searchByFitness(const string* wTags, const string* wNames, const char* wShifts,
                     const int* wSkills, const int* wHours, const string* wMedDates,
                     int workerCount, const string& todayDate) {
    cout << "Enter fitness status (FIT, MEDICAL-SOON, MEDICAL-DUE, REST): ";
    string rawStatus;
    getline(cin, rawStatus);
    string target = cleanUpper(rawStatus);

    int matches = 0;
    for (int i = 0; i < workerCount; i++) {
        int days = 0;
        string status = "";
        bool eligible = false;

        checkWorkerFitness(wHours[i], wMedDates[i], todayDate, &days, &status, &eligible);

        if (status == target) {
            if (matches == 0) {
                showWorkerHeader();
            }
            showOneWorker(wTags[i], wNames[i], wShifts[i], wSkills[i], wHours[i], wMedDates[i]);
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No workers matched status \"" << target << "\".\n";
    } else {
        cout << "Matches found: " << matches << "\n";
    }
}

// Shows worker search submenu and runs selected search; params: worker arrays, workerCount, todayDate; returns: void
void searchMenu(const string* wTags, const string* wNames, const char* wShifts,
                const int* wSkills, const int* wHours, const string* wMedDates,
                int workerCount, const string& todayDate) {
    if (workerCount == 0) {
        cout << "No workers loaded. Load workers.txt first.\n";
        return;
    }

    cout << "\n--- Worker Search ---\n";
    cout << "1. Search by Name\n";
    cout << "2. Search by Tag Pattern\n";
    cout << "3. Search by Skill Name\n";
    cout << "4. Search by Fitness Status\n";

    int opt = 0;
    if (!getNumber("Search option: ", &opt)) {
        cout << "Invalid input.\n";
        return;
    }

    if (opt == 1) {
        searchByName(wTags, wNames, wShifts, wSkills, wHours, wMedDates, workerCount);
    } else if (opt == 2) {
        searchByTag(wTags, wNames, wShifts, wSkills, wHours, wMedDates, workerCount);
    } else if (opt == 3) {
        searchBySkill(wTags, wNames, wShifts, wSkills, wHours, wMedDates, workerCount);
    } else if (opt == 4) {
        searchByFitness(wTags, wNames, wShifts, wSkills, wHours, wMedDates, workerCount, todayDate);
    } else {
        cout << "Invalid search option.\n";
    }
}

#endif
