#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>

using namespace std;

// ============================================================
// GLOBAL CONSTANTS (All rule values live here for easy changes)
// ============================================================
const int MAX_USERS = 100;
const int MAX_USER_ATTEMPTS = 4;
const int MAX_SESSION_ATTEMPTS = 6;
const int MIN_PASS_LEN = 10;
const int MAX_PASS_LEN = 16;
const int MIN_PASS_DIGITS = 2;
const int MAX_REPEAT_CHARS = 3;
const int MIN_USER_LEN = 4;
const int MAX_USER_LEN = 10;
const int LOG_VIEW_COUNT = 10;
const int DAYS_IN_MONTH[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// Module 2 constants
const int TAG_LENGTH = 13;
const int EMP_MIN = 1000;
const int EMP_MAX = 8999;
const int NUM_SKILLS = 5;
const int CHECK_MOD = 11;
const string SKILL_NAMES[NUM_SKILLS] = {"Helper", "Loader", "Driller", "Blaster", "Foreman"};

const string USERS_FILE = "users.txt";
const string LOG_FILE = "mine_log.txt";
const string WORKERS_FILE = "workers.txt";
const string REJECTED_FILE = "rejected.txt";
const string GAS_FILE = "gas_log.txt";
const string SECTIONS_FILE = "sections.txt";
const string REQUESTS_FILE = "crew_requests.txt";
const string TUNNELS_FILE = "tunnels.txt";

// Module 5 constants (Methane Gas Monitor)
const int NUM_SECTIONS = 5;
const int GAS_SLOTS = 8;
const int GAS_SLOT_HOURS = 3;
const double GAS_FAIL_VALUE = -1.0;
const int GAS_MAX_FAILS = 3;
const double GAS_CLOSED_SINGLE = 2.5;
const double GAS_CONSEC_HIGH = 1.5;
const int GAS_CONSEC_COUNT = 2;
const double GAS_RESTRICTED_MIN = 1.0;

// Module 6 constants (Worker Fitness Check)
const int DAYS_IN_YEAR = 365;
const int MED_DUE_DAYS = 180;
const int MED_SOON_MIN = 151;
const int MAX_WEEKLY_HOURS = 48;

// Module 7 constants (Section Registry & Crew Demand)
const int MAX_REQUEST_LINES = 50;
const int PRIORITY_DEPTH_DIV = 100;
const int PRIORITY_DEPTH_MULT = 3;
const int PRIORITY_TONNES_DIV = 20;

// Module 8 constants (Crew Assignment)
const int RESTRICTED_CREW_CAP = 4;

// Module 9 constants (Oxygen Cylinder Planner)
const int NUM_OXY_TYPES = 3;
const int OXY_LARGE = 60;
const int OXY_MEDIUM = 45;
const int OXY_SMALL = 20;
const int OXY_SIZES[NUM_OXY_TYPES] = {OXY_LARGE, OXY_MEDIUM, OXY_SMALL};
const int OXY_BASE_MIN = 30;
const int OXY_DEPTH_DIV = 20;

// Module 10 constants (Escape Route Planner)
const int NUM_JUNCTIONS = 6;
const double ESCAPE_WALK_SPEED = 40.0;
const double ESCAPE_JUNCTION_DELAY = 2.0;
const double MAX_ESCAPE_MINUTES = 30.0;

// Module 11 Undo constant
const int MAX_UNDO = 3;

// ============================================================
// FUNCTION PROTOTYPES (Grouped by module)
// ============================================================

// --- Utility Helpers ---
string intToString(int num);
string toLowerStr(string text);
string trimAndUpper(const string& text);
string underscoresToSpaces(string text);
string spacesToUnderscores(string text);
bool isValidDDMM(const string& d);
bool readIntSafe(const string& prompt, int* outVal);

// --- Forward Prototypes for Module 11 (defined in module11_log_undo.h) ---
void appendLog(const string& dateStr, const string& username, const string& action, const string& details);
void pushUndo(string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& actor, const string& type, const string& tag, const string& name, int hours, const string& med);

// --- Modular Header Includes (Modules 2+) ---
#include "m2.h"
#include "m3.h"
#include "m11.h"
#include "m5.h"
#include "m6.h"
#include "m4.h"
#include "m7.h"
#include "m10.h"
#include "m8.h"
#include "m9.h"
#include "m12.h"

// --- Module 1: User Login and Shift Entry ---
bool loadUsers(string usernames[], string passwords[], char roles[], int attempts[], int* userCount);
void saveUsers(const string usernames[], const string passwords[], const char roles[], const int attempts[], int userCount);
string encodePassword(const string& plain);
bool containsIgnoreCase(const string& text, const string& sub);
bool isValidPassword(const string& pass, const string& username);
bool isValidUsername(const string& uname, const string usernames[], int userCount);
int findUserIndex(const string usernames[], int userCount, const string& target);
int loginUser(string usernames[], string passwords[], char roles[], int attempts[], int userCount);
void enterDateAndShift(string* outDate, char* outShift);
void listUsers(const string usernames[], const char roles[], const int attempts[], int userCount);
void addUser(string usernames[], string passwords[], char roles[], int attempts[], int* userCount, const string& dateStr, const string& actor);
void unlockUser(const string usernames[], int attempts[], int userCount, const string passwords[], const char roles[], const string& dateStr, const string& actor);

// --- Main Menu & Submenus ---
void runUserMgmtMenu(string usernames[], string passwords[], char roles[], int attempts[], int* userCount, const string& dateStr, const string& actor);
void runWorkerMenu(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);
void runOxygenMenu(const string sectionNames[], const int sectionDepths[], const string sectionCrewStatus[], const int sectionTotalAssigned[], bool crewAssigned);
void runMenu(int currentUser, string usernames[], string passwords[], char roles[], int attempts[], int* userCount,
             const string& dateStr, char shift,
             string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
             int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount,
             string undoUser[], string undoType[], string undoTag[], string undoName[],
             int undoHours[], string undoMed[], int* undoCount,
             double gasReadings[][GAS_SLOTS], bool gasRepaired[][GAS_SLOTS],
             int failedCounts[], string gasStatuses[], bool* gasLoaded,
             string sectionNames[], int sectionDepths[], int sectionTonnes[],
             int sectionScores[], int sectionOrder[], int crewDemand[][NUM_SKILLS], bool* sectionsLoaded,
             int tunnels[][NUM_JUNCTIONS], bool* tunnelsLoaded,
             int escapePathCount[], double escapeBestTime[], int escapeBestDist[],
             string escapeBestRoute[], string escapeFlags[], bool* escapePlanned,
             int*& wAssignState, int* wAssignSize, int standbyIdx[],
             string sectionCrewStatus[], int crewGiven[][NUM_SKILLS],
             int sectionTotalAssigned[], bool* crewAssigned);

// ============================================================
// MAIN
// ============================================================

// Starts the login and menu loop until session closes, freeing dynamic memory before exit.
// Parameters: none. Returns: 0 on exit.
int main() {
    string usernames[MAX_USERS];
    string passwords[MAX_USERS];
    char roles[MAX_USERS];
    int attempts[MAX_USERS];
    int userCount = 0;

    if (!loadUsers(usernames, passwords, roles, attempts, &userCount)) {
        return 0;
    }

    // Dynamic parallel arrays for Module 3 (Workers)
    string* wTags = NULL;
    string* wNames = NULL;
    int* wHours = NULL;
    string* wMedDates = NULL;
    int* wEmpNums = NULL;
    char* wShifts = NULL;
    int* wSkills = NULL;
    int workerCount = 0;

    // Parallel arrays for Module 11 (Last 3 Undo entries)
    string undoUser[MAX_UNDO], undoType[MAX_UNDO], undoTag[MAX_UNDO], undoName[MAX_UNDO], undoMed[MAX_UNDO];
    int undoHours[MAX_UNDO];
    int undoCount = 0;

    // 2D and 1D arrays for Module 5 (Gas Monitor) & Module 7 (Sections & Crew Demand)
    double gasReadings[NUM_SECTIONS][GAS_SLOTS];
    bool gasRepaired[NUM_SECTIONS][GAS_SLOTS];
    int failedCounts[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    string gasStatuses[NUM_SECTIONS] = {"CLOSED", "CLOSED", "CLOSED", "CLOSED", "CLOSED"};
    bool gasLoaded = false;

    string sectionNames[NUM_SECTIONS] = {"", "", "", "", ""};
    int sectionDepths[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    int sectionTonnes[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    int sectionScores[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    int sectionOrder[NUM_SECTIONS] = {0, 1, 2, 3, 4};
    int crewDemand[NUM_SECTIONS][NUM_SKILLS];
    for (int s = 0; s < NUM_SECTIONS; s++)
        for (int k = 0; k < NUM_SKILLS; k++) crewDemand[s][k] = 0;
    bool sectionsLoaded = false;

    // 2D and 1D arrays for Module 10 (Escape Routes)
    int tunnels[NUM_JUNCTIONS][NUM_JUNCTIONS];
    bool tunnelsLoaded = false;
    int escapePathCount[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    double escapeBestTime[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    int escapeBestDist[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    string escapeBestRoute[NUM_SECTIONS] = {"N/A", "N/A", "N/A", "N/A", "N/A"};
    string escapeFlags[NUM_SECTIONS] = {"NO-ESCAPE", "NO-ESCAPE", "NO-ESCAPE", "NO-ESCAPE", "NO-ESCAPE"};
    bool escapePlanned = false;

    // Arrays for Module 8 (Crew Assignment)
    int* wAssignState = NULL;
    int wAssignSize = 0;
    int standbyIdx[NUM_SKILLS] = {-1, -1, -1, -1, -1};
    string sectionCrewStatus[NUM_SECTIONS] = {"NONE", "NONE", "NONE", "NONE", "NONE"};
    int crewGiven[NUM_SECTIONS][NUM_SKILLS];
    for (int s = 0; s < NUM_SECTIONS; s++)
        for (int k = 0; k < NUM_SKILLS; k++) crewGiven[s][k] = 0;
    int sectionTotalAssigned[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    bool crewAssigned = false;

    while (true) {
        int currentUser = loginUser(usernames, passwords, roles, attempts, userCount);
        if (currentUser == -1) {
            break; // Closed after max failed attempts
        }
        string dateStr = "";
        char shift = 'A';
        enterDateAndShift(&dateStr, &shift);
        appendLog(dateStr, usernames[currentUser], "LOGIN", string("Shift ") + shift);

        runMenu(currentUser, usernames, passwords, roles, attempts, &userCount, dateStr, shift,
                wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, &workerCount,
                undoUser, undoType, undoTag, undoName, undoHours, undoMed, &undoCount,
                gasReadings, gasRepaired, failedCounts, gasStatuses, &gasLoaded,
                sectionNames, sectionDepths, sectionTonnes, sectionScores, sectionOrder, crewDemand, &sectionsLoaded,
                tunnels, &tunnelsLoaded, escapePathCount, escapeBestTime, escapeBestDist, escapeBestRoute, escapeFlags, &escapePlanned,
                wAssignState, &wAssignSize, standbyIdx, sectionCrewStatus, crewGiven, sectionTotalAssigned, &crewAssigned);
        cout << "\nLogged out. Returning to login screen...\n\n";
    }

    delete[] wAssignState;
    freeWorkers(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, &workerCount);
    return 0;
}

// ============================================================
// UTILITY HELPERS
// ============================================================

// Converts an integer to a string without using sstream.
// Parameters: num (int). Returns: string representation of num.
string intToString(int num) {
    if (num == 0) return "0";
    bool neg = false;
    if (num < 0) {
        neg = true;
        num = -num;
    }
    string res = "";
    while (num > 0) {
        char digit = (char)('0' + (num % 10));
        res = digit + res;
        num /= 10;
    }
    if (neg) res = "-" + res;
    return res;
}

// Converts all letters in a string to lowercase.
// Parameters: text (string). Returns: lowercase copy of text.
string toLowerStr(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        text[i] = (char)tolower(text[i]);
    }
    return text;
}

// Removes leading/trailing spaces and converts all letters to uppercase.
// Parameters: text (string). Returns: trimmed uppercase string.
string trimAndUpper(const string& text) {
    int start = 0;
    while (start < (int)text.length() && text[start] == ' ') start++;
    int end = (int)text.length() - 1;
    while (end >= start && text[end] == ' ') end--;

    string result = "";
    for (int i = start; i <= end; i++) {
        result += (char)toupper(text[i]);
    }
    return result;
}

// Replaces all underscores in a string with spaces for display.
// Parameters: text (string). Returns: string with spaces.
string underscoresToSpaces(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '_') text[i] = ' ';
    }
    return text;
}

// Replaces all spaces in a string with underscores for file saving.
// Parameters: text (string). Returns: string with underscores.
string spacesToUnderscores(string text) {
    int start = 0;
    while (start < (int)text.length() && text[start] == ' ') start++;
    int end = (int)text.length() - 1;
    while (end >= start && text[end] == ' ') end--;
    string res = "";
    for (int i = start; i <= end; i++) {
        res += (text[i] == ' ') ? '_' : text[i];
    }
    return res;
}

// Validates a DDMM date string (month 01-12, valid day in month, Feb has 28 days).
// Parameters: d (string). Returns: true if valid date.
bool isValidDDMM(const string& d) {
    if (d.length() != 4) return false;
    for (int i = 0; i < 4; i++) {
        if (!isdigit(d[i])) return false;
    }
    int day = (d[0] - '0') * 10 + (d[1] - '0');
    int month = (d[2] - '0') * 10 + (d[3] - '0');
    return (month >= 1 && month <= 12 && day >= 1 && day <= DAYS_IN_MONTH[month - 1]);
}

// Safely reads an integer from a full line so letters or empty lines never crash.
// Parameters: prompt (string), outVal (int pointer). Returns: true if valid integer.
bool readIntSafe(const string& prompt, int* outVal) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) return false;

    int start = 0;
    while (start < (int)line.length() && line[start] == ' ') start++;
    int end = (int)line.length() - 1;
    while (end >= start && line[end] == ' ') end--;
    if (start > end) return false;

    int sign = 1;
    if (line[start] == '-') {
        sign = -1;
        start++;
    }
    if (start > end) return false;

    int value = 0;
    for (int i = start; i <= end; i++) {
        if (!isdigit(line[i])) return false;
        value = value * 10 + (line[i] - '0');
    }
    *outVal = value * sign;
    return true;
}

// ============================================================
// MODULE 1: USER LOGIN AND SHIFT ENTRY
// ============================================================

// Loads users from users.txt into parallel arrays.
// Parameters: parallel user arrays and userCount pointer. Returns: true if file opened.
bool loadUsers(string usernames[], string passwords[], char roles[], int attempts[], int* userCount) {
    ifstream fin(USERS_FILE.c_str());
    if (!fin.is_open()) {
        cout << "Error: Could not open " << USERS_FILE << ".\n";
        return false;
    }
    *userCount = 0;
    while (*userCount < MAX_USERS &&
           fin >> usernames[*userCount] >> passwords[*userCount] >> roles[*userCount] >> attempts[*userCount]) {
        (*userCount)++;
    }
    fin.close();
    return true;
}

// Writes all users from parallel arrays back to users.txt.
// Parameters: parallel user arrays and userCount. Returns: void.
void saveUsers(const string usernames[], const string passwords[], const char roles[], const int attempts[], int userCount) {
    ofstream fout(USERS_FILE.c_str());
    if (!fout.is_open()) {
        cout << "Error: Could not save " << USERS_FILE << ".\n";
        return;
    }
    for (int i = 0; i < userCount; i++) {
        fout << usernames[i] << " " << passwords[i] << " " << roles[i] << " " << attempts[i] << "\n";
    }
    fout.close();
}

// Encodes a plain password: reverse, swap letter case, replace digit d with 9-d.
// Parameters: plain password string. Returns: encoded password string.
string encodePassword(const string& plain) {
    string encoded = "";
    for (int i = (int)plain.length() - 1; i >= 0; i--) {
        char c = plain[i];
        if (isupper(c)) {
            c = (char)tolower(c);
        } else if (islower(c)) {
            c = (char)toupper(c);
        } else if (isdigit(c)) {
            c = (char)('0' + (9 - (c - '0')));
        }
        encoded += c;
    }
    return encoded;
}

// Checks if sub appears anywhere inside text, ignoring letter case (no find()).
// Parameters: text, sub. Returns: true if sub is found in text.
bool containsIgnoreCase(const string& text, const string& sub) {
    string t = toLowerStr(text);
    string s = toLowerStr(sub);
    if (s.length() == 0 || s.length() > t.length()) return false;

    for (int i = 0; i <= (int)t.length() - (int)s.length(); i++) {
        bool match = true;
        for (int j = 0; j < (int)s.length(); j++) {
            if (t[i + j] != s[j]) {
                match = false;
                break;
            }
        }
        if (match) return true;
    }
    return false;
}

// Validates a password against all 7 policy rules and prints the reason if invalid.
// Parameters: pass, username. Returns: true if valid.
bool isValidPassword(const string& pass, const string& username) {
    int len = (int)pass.length();
    if (len < MIN_PASS_LEN || len > MAX_PASS_LEN) {
        cout << "Refused: password must be " << MIN_PASS_LEN << " to " << MAX_PASS_LEN << " characters.\n";
        return false;
    }
    if (!isalpha(pass[0])) {
        cout << "Refused: password must begin with a letter.\n";
        return false;
    }
    int digitCount = 0;
    bool hasSpecial = false;
    for (int i = 0; i < len; i++) {
        char c = pass[i];
        if (c == ' ') {
            cout << "Refused: password must not contain spaces.\n";
            return false;
        }
        if (isdigit(c)) digitCount++;
        if (c == '!' || c == '&' || c == '*' || c == '?') hasSpecial = true;
        if (i >= MAX_REPEAT_CHARS - 1) {
            bool allSame = true;
            for (int k = 1; k < MAX_REPEAT_CHARS; k++) {
                if (pass[i - k] != c) allSame = false;
            }
            if (allSame) {
                cout << "Refused: character '" << c << "' repeated " << MAX_REPEAT_CHARS << " times in a row.\n";
                return false;
            }
        }
    }
    if (digitCount < MIN_PASS_DIGITS) {
        cout << "Refused: password needs at least " << MIN_PASS_DIGITS << " digits.\n";
        return false;
    }
    if (!hasSpecial) {
        cout << "Refused: password needs at least one of ! & * ?.\n";
        return false;
    }
    if (containsIgnoreCase(pass, username)) {
        cout << "Refused: password must not contain the username.\n";
        return false;
    }
    return true;
}

// Checks if a new username is 4-10 chars, alphanumeric only, and unique.
// Parameters: uname, usernames[], userCount. Returns: true if valid.
bool isValidUsername(const string& uname, const string usernames[], int userCount) {
    int len = (int)uname.length();
    if (len < MIN_USER_LEN || len > MAX_USER_LEN) {
        cout << "Username must be " << MIN_USER_LEN << " to " << MAX_USER_LEN << " characters.\n";
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!isalnum(uname[i])) {
            cout << "Username must contain letters and digits only.\n";
            return false;
        }
    }
    if (findUserIndex(usernames, userCount, uname) != -1) {
        cout << "Username already exists.\n";
        return false;
    }
    return true;
}

// Finds a username in the usernames array.
// Parameters: usernames[], userCount, target. Returns: index or -1 if not found.
int findUserIndex(const string usernames[], int userCount, const string& target) {
    for (int i = 0; i < userCount; i++) {
        if (usernames[i] == target) return i;
    }
    return -1;
}

// Handles user login, lockouts, session attempt limit, and forced password change.
// Parameters: user parallel arrays and userCount. Returns: logged-in index or -1 to exit.
int loginUser(string usernames[], string passwords[], char roles[], int attempts[], int userCount) {
    int sessionFails = 0;
    cout << "=== MINE GUARD LOGIN ===\n";

    while (sessionFails < MAX_SESSION_ATTEMPTS) {
        string uname, pass;
        cout << "Username: ";
        getline(cin, uname);
        cout << "Password: ";
        getline(cin, pass);

        int idx = findUserIndex(usernames, userCount, uname);
        if (idx == -1) {
            sessionFails++;
            cout << "Invalid username. (" << (MAX_SESSION_ATTEMPTS - sessionFails) << " session tries left)\n";
            appendLog("0000", uname, "LOGIN-FAIL", "Unknown username");
            continue;
        }
        if (attempts[idx] >= MAX_USER_ATTEMPTS) {
            sessionFails++;
            cout << "Account locked. Contact Safety Officer.\n";
            appendLog("0000", uname, "LOCKED", "Attempted login on locked account");
            continue;
        }
        if (encodePassword(pass) != passwords[idx]) {
            attempts[idx]++;
            sessionFails++;
            saveUsers(usernames, passwords, roles, attempts, userCount);
            int left = MAX_USER_ATTEMPTS - attempts[idx];
            if (left <= 0) {
                cout << "Wrong password. Account is now LOCKED.\n";
                appendLog("0000", uname, "LOCKED", "Reached max failed attempts");
            } else {
                cout << "Wrong password. " << left << " attempt(s) left before lock.\n";
                appendLog("0000", uname, "LOGIN-FAIL", "Wrong password");
            }
            continue;
        }

        // Correct password
        attempts[idx] = 0;
        saveUsers(usernames, passwords, roles, attempts, userCount);
        cout << "Login accepted. Welcome, " << usernames[idx] << "!\n";

        // Force password change if old password breaks policy
        if (!isValidPassword(pass, usernames[idx])) {
            cout << "Your current password breaks policy. You must set a new password.\n";
            string newPass;
            do {
                cout << "New password: ";
                getline(cin, newPass);
            } while (!isValidPassword(newPass, usernames[idx]));
            passwords[idx] = encodePassword(newPass);
            saveUsers(usernames, passwords, roles, attempts, userCount);
            appendLog("0000", usernames[idx], "PASSWORD-CHANGE", "Forced policy update");
            cout << "Password updated successfully.\n";
        }
        return idx;
    }

    cout << "Too many failed login attempts (" << MAX_SESSION_ATTEMPTS << "). Program closing.\n";
    return -1;
}

// Prompts for and validates today's date (DDMM) and shift (A, B, or C).
// Parameters: outDate (string pointer), outShift (char pointer). Returns: void.
void enterDateAndShift(string* outDate, char* outShift) {
    while (true) {
        cout << "Enter today's date (DDMM): ";
        string d;
        getline(cin, d);
        if (isValidDDMM(d)) {
            *outDate = d;
            break;
        }
        cout << "Invalid date. Try again (DDMM, Feb has 28 days).\n";
    }

    while (true) {
        cout << "Enter shift (A, B, or C): ";
        string s;
        getline(cin, s);
        if (s.length() == 1) {
            char c = (char)toupper(s[0]);
            if (c == 'A' || c == 'B' || c == 'C') {
                *outShift = c;
                break;
            }
        }
        cout << "Invalid shift. Enter A, B, or C.\n";
    }
    cout << "Session set -> Date: " << *outDate << ", Shift: " << *outShift << "\n";
}

// Lists all users (username, role, failed attempts; never password).
// Parameters: user arrays and userCount. Returns: void.
void listUsers(const string usernames[], const char roles[], const int attempts[], int userCount) {
    cout << "\n" << left << setw(15) << "Username" << setw(8) << "Role" << "Failed Attempts\n";
    cout << "------------------------------------\n";
    for (int i = 0; i < userCount; i++) {
        cout << left << setw(15) << usernames[i] << setw(8) << roles[i] << attempts[i];
        if (attempts[i] >= MAX_USER_ATTEMPTS) cout << " (LOCKED)";
        cout << "\n";
    }
}

// Safety Officer: adds a new user and saves users.txt.
// Parameters: user arrays, userCount pointer, dateStr, actor. Returns: void.
void addUser(string usernames[], string passwords[], char roles[], int attempts[], int* userCount, const string& dateStr, const string& actor) {
    if (*userCount >= MAX_USERS) {
        cout << "User limit reached.\n";
        return;
    }
    string uname, pass, roleStr;
    cout << "New username (4-10 alphanumeric): ";
    getline(cin, uname);
    if (!isValidUsername(uname, usernames, *userCount)) return;

    cout << "New password: ";
    getline(cin, pass);
    if (!isValidPassword(pass, uname)) return;

    cout << "Role (O = Safety Officer, S = Supervisor, G = Guest): ";
    getline(cin, roleStr);
    char role = (roleStr.length() == 1) ? (char)toupper(roleStr[0]) : ' ';
    if (role != 'O' && role != 'S' && role != 'G') {
        cout << "Invalid role.\n";
        return;
    }

    usernames[*userCount] = uname;
    passwords[*userCount] = encodePassword(pass);
    roles[*userCount] = role;
    attempts[*userCount] = 0;
    (*userCount)++;
    saveUsers(usernames, passwords, roles, attempts, *userCount);
    appendLog(dateStr, actor, "USER-ADD", "Added " + uname);
    cout << "User " << uname << " added.\n";
}

// Safety Officer: unlocks a locked user account and saves users.txt.
// Parameters: user arrays, userCount, dateStr, actor. Returns: void.
void unlockUser(const string usernames[], int attempts[], int userCount, const string passwords[], const char roles[], const string& dateStr, const string& actor) {
    string uname;
    cout << "Username to unlock: ";
    getline(cin, uname);
    int idx = findUserIndex(usernames, userCount, uname);
    if (idx == -1) {
        cout << "User not found.\n";
        return;
    }
    attempts[idx] = 0;
    saveUsers(usernames, passwords, roles, attempts, userCount);
    appendLog(dateStr, actor, "UNLOCK", "Unlocked " + uname);
    cout << "User " << uname << " unlocked.\n";
}

// ============================================================
// MAIN MENU & SUBMENUS (Clean 11-Option Layout)
// ============================================================

// Safety Officer submenu for user management (List, Add, Unlock).
// Parameters: user parallel arrays, userCount pointer, dateStr, actor. Returns: void.
void runUserMgmtMenu(string usernames[], string passwords[], char roles[], int attempts[],
                     int* userCount, const string& dateStr, const string& actor) {
    cout << "\n--- User Management ---\n"
         << "1. List Users\n"
         << "2. Add User\n"
         << "3. Unlock User\n";
    int opt = 0;
    if (!readIntSafe("Option: ", &opt)) { cout << "Invalid input.\n"; return; }
    if (opt == 1) listUsers(usernames, roles, attempts, *userCount);
    else if (opt == 2) addUser(usernames, passwords, roles, attempts, userCount, dateStr, actor);
    else if (opt == 3) unlockUser(usernames, attempts, *userCount, passwords, roles, dateStr, actor);
    else cout << "Invalid option.\n";
}

// Submenu for Module 2 (Decode Tag), Module 3 (Worker Registry), and Module 11 (Undo).
// Parameters: worker dynamic arrays, undo arrays, dateStr, actor. Returns: void.
void runWorkerMenu(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
                   int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount,
                   string undoUser[], string undoType[], string undoTag[], string undoName[],
                   int undoHours[], string undoMed[], int* undoCount,
                   const string& dateStr, const string& actor) {
    cout << "\n--- Worker Registry ---\n"
         << "1. Load Workers (workers.txt)\n"
         << "2. Show Workers Table\n"
         << "3. Add Worker\n"
         << "4. Edit Worker Hours\n"
         << "5. Edit Worker Medical Date\n"
         << "6. Delete Worker\n"
         << "7. Undo Last Worker Change\n"
         << "8. Decode & Validate Miner Tag\n";
    int opt = 0;
    if (!readIntSafe("Option: ", &opt)) { cout << "Invalid input.\n"; return; }
    if (opt == 1) loadWorkers(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount);
    else if (opt == 2) showWorkers(wTags, wNames, wShifts, wSkills, wHours, wMedDates, *workerCount);
    else if (opt == 3) addWorker(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
    else if (opt == 4) editWorkerHours(wTags, wNames, wHours, wMedDates, *workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
    else if (opt == 5) editWorkerMedical(wTags, wNames, wHours, wMedDates, *workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
    else if (opt == 6) deleteWorker(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
    else if (opt == 7) performUndo(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount, dateStr, actor);
    else if (opt == 8) runTagDecoderMenu();
    else cout << "Invalid option.\n";
}

// Submenu for Module 9 (Staffed Sections Oxygen Plan and Calculator).
// Parameters: section arrays, crewAssigned flag. Returns: void.
void runOxygenMenu(const string sectionNames[], const int sectionDepths[],
                   const string sectionCrewStatus[], const int sectionTotalAssigned[], bool crewAssigned) {
    cout << "\n--- Oxygen Cylinder Planner ---\n"
         << "1. Plan for Staffed Sections\n"
         << "2. Cylinder Calculator (Any Minutes)\n";
    int opt = 0;
    if (!readIntSafe("Option: ", &opt)) { cout << "Invalid input.\n"; return; }
    if (opt == 1) showOxygenPlan(sectionNames, sectionDepths, sectionCrewStatus, sectionTotalAssigned, crewAssigned);
    else if (opt == 2) runOxygenCalculator();
    else cout << "Invalid option.\n";
}

// Displays role-allowed menu options until the user logs out.
// Parameters: session info, user, worker, undo, gas, section, escape, and crew arrays. Returns: void.
void runMenu(int currentUser, string usernames[], string passwords[], char roles[], int attempts[], int* userCount,
             const string& dateStr, char shift,
             string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
             int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount,
             string undoUser[], string undoType[], string undoTag[], string undoName[],
             int undoHours[], string undoMed[], int* undoCount,
             double gasReadings[][GAS_SLOTS], bool gasRepaired[][GAS_SLOTS],
             int failedCounts[], string gasStatuses[], bool* gasLoaded,
             string sectionNames[], int sectionDepths[], int sectionTonnes[],
             int sectionScores[], int sectionOrder[], int crewDemand[][NUM_SKILLS], bool* sectionsLoaded,
             int tunnels[][NUM_JUNCTIONS], bool* tunnelsLoaded,
             int escapePathCount[], double escapeBestTime[], int escapeBestDist[],
             string escapeBestRoute[], string escapeFlags[], bool* escapePlanned,
             int*& wAssignState, int* wAssignSize, int standbyIdx[],
             string sectionCrewStatus[], int crewGiven[][NUM_SKILLS],
             int sectionTotalAssigned[], bool* crewAssigned) {
    char role = roles[currentUser];
    string actor = usernames[currentUser];
    int choice = -1;

    while (true) {
        cout << "\n=== MINE GUARD MENU (" << actor
             << " | Role: " << role << " | Date: " << dateStr << " | Shift: " << shift << ") ===\n";
        if (role == 'O') cout << "1. User Management\n";
        if (role == 'O' || role == 'S') cout << "2. Worker Registry & Tag Decoder\n";
        cout << "3. Search Workers\n";
        if (role == 'O' || role == 'S') {
            cout << "4. Methane Gas Monitor\n";
            cout << "5. Worker Fitness Check\n";
            cout << "6. Sections & Crew Demand\n";
            cout << "7. Escape Route Planner\n";
            cout << "8. Crew Assignment\n";
            cout << "9. Oxygen Cylinder Planner\n";
        }
        cout << "10. Shift Report\n";
        if (role == 'O') cout << "11. View Shift Log (Last 10)\n";
        cout << "0. Logout\n";

        if (!readIntSafe("Choice: ", &choice)) {
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        if (choice == 0) break;
        if (role == 'O' && choice == 1) runUserMgmtMenu(usernames, passwords, roles, attempts, userCount, dateStr, actor);
        else if ((role == 'O' || role == 'S') && choice == 2) runWorkerMenu(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
        else if (choice == 3) {
            if (*workerCount == 0 && role == 'G') loadWorkers(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount);
            runWorkerSearchMenu(wTags, wNames, wShifts, wSkills, wHours, wMedDates, *workerCount, dateStr);
        } else if ((role == 'O' || role == 'S') && choice == 4) {
            if (loadAndAnalyzeGas(gasReadings, gasRepaired, failedCounts, gasStatuses, gasLoaded))
                showGasReport(gasReadings, gasRepaired, failedCounts, gasStatuses, sectionNames, *gasLoaded);
        } else if ((role == 'O' || role == 'S') && choice == 5) {
            showFitnessReport(wTags, wNames, wShifts, wSkills, wHours, wMedDates, *workerCount, dateStr, shift);
        } else if ((role == 'O' || role == 'S') && choice == 6) {
            if (loadSectionsAndDemand(sectionNames, sectionDepths, sectionTonnes, sectionScores, sectionOrder, crewDemand, sectionsLoaded))
                showSectionsAndDemand(sectionNames, sectionDepths, sectionTonnes, sectionScores, sectionOrder, crewDemand, *sectionsLoaded);
        } else if ((role == 'O' || role == 'S') && choice == 7) {
            if (!(*gasLoaded) || !(*sectionsLoaded)) cout << "Please run Gas Monitor (4) and Sections (6) first.\n";
            else if (loadTunnels(tunnels, tunnelsLoaded))
                planAndSaveEscapeRoutes(tunnels, gasStatuses, sectionNames, dateStr, escapePathCount, escapeBestTime, escapeBestDist, escapeBestRoute, escapeFlags, escapePlanned);
        } else if ((role == 'O' || role == 'S') && choice == 8) {
            if (*workerCount == 0 || !(*gasLoaded) || !(*sectionsLoaded) || !(*escapePlanned))
                cout << "Please load Workers (2), Gas (4), Sections (6), and Escape Routes (7) first.\n";
            else
                runCrewAssignment(wTags, wNames, wShifts, wSkills, wHours, wEmpNums, wMedDates, *workerCount, sectionNames, sectionOrder, crewDemand, gasStatuses, escapeFlags, dateStr, shift, actor, wAssignState, wAssignSize, standbyIdx, sectionCrewStatus, crewGiven, sectionTotalAssigned, crewAssigned);
        } else if ((role == 'O' || role == 'S') && choice == 9) {
            runOxygenMenu(sectionNames, sectionDepths, sectionCrewStatus, sectionTotalAssigned, *crewAssigned);
        } else if (choice == 10) {
            if (role == 'G') viewSavedShiftReport(dateStr, shift);
            else generateShiftReport(wTags, wNames, wShifts, wSkills, wHours, wEmpNums, wAssignState, *workerCount, sectionNames, sectionDepths, gasStatuses, sectionCrewStatus, escapeFlags, escapeBestTime, crewDemand, crewGiven, sectionTotalAssigned, dateStr, shift, actor, *crewAssigned);
        } else if (role == 'O' && choice == 11) {
            showLastLogs();
        } else cout << "Invalid or unauthorized option.\n";
    }
}
