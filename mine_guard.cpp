#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>
#include <cctype>

using namespace std;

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

const int NUM_SECTIONS = 5;
const int GAS_SLOTS = 8;
const int GAS_SLOT_HOURS = 3;
const double GAS_FAIL_VALUE = -1.0;
const int GAS_MAX_FAILS = 3;
const double GAS_CLOSED_SINGLE = 2.5;
const double GAS_CONSEC_HIGH = 1.5;
const int GAS_CONSEC_COUNT = 2;
const double GAS_RESTRICTED_MIN = 1.0;

const int DAYS_IN_YEAR = 365;
const int MED_DUE_DAYS = 180;
const int MED_SOON_MIN = 151;
const int MAX_WEEKLY_HOURS = 48;

const int MAX_REQUEST_LINES = 50;
const int PRIORITY_DEPTH_DIV = 100;
const int PRIORITY_DEPTH_MULT = 3;
const int PRIORITY_TONNES_DIV = 20;

const int RESTRICTED_CREW_CAP = 4;

const int NUM_OXY_TYPES = 3;
const int OXY_LARGE = 60;
const int OXY_MEDIUM = 45;
const int OXY_SMALL = 20;
const int OXY_SIZES[NUM_OXY_TYPES] = {OXY_LARGE, OXY_MEDIUM, OXY_SMALL};
const int OXY_BASE_MIN = 30;
const int OXY_DEPTH_DIV = 20;

const int NUM_JUNCTIONS = 6;
const double ESCAPE_WALK_SPEED = 40.0;
const double ESCAPE_JUNCTION_DELAY = 2.0;
const double MAX_ESCAPE_MINUTES = 30.0;

const int MAX_UNDO = 3;

string numToString(int num);
string makeLower(string text);
string cleanUpper(const string& text);
string toDisplayName(string text);
string toSavedName(string text);
bool checkDate(const string& d);
bool getNumber(const string& prompt, int* outVal);

void writeLog(const string& dateStr, const string& username, const string& action, const string& details);
void saveUndo(string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& actor, const string& type, const string& tag, const string& name, int hours, const string& med);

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

bool loadUsers(string usernames[], string passwords[], char roles[], int attempts[], int* userCount);
void saveUsers(const string usernames[], const string passwords[], const char roles[], const int attempts[], int userCount);
string encodePassword(const string& plain);
bool hasWordIgnoreCase(const string& text, const string& sub);
bool checkPassword(const string& pass, const string& username);
bool checkUsername(const string& uname, const string usernames[], int userCount);
int findUser(const string usernames[], int userCount, const string& target);
int loginUser(string usernames[], string passwords[], char roles[], int attempts[], int userCount);
void askDateAndShift(string* outDate, char* outShift);
void listUsers(const string usernames[], const char roles[], const int attempts[], int userCount);
void addUser(string usernames[], string passwords[], char roles[], int attempts[], int* userCount, const string& dateStr, const string& actor);
void unlockUser(const string usernames[], int attempts[], int userCount, const string passwords[], const char roles[], const string& dateStr, const string& actor);

void userMenu(string usernames[], string passwords[], char roles[], int attempts[], int* userCount, const string& dateStr, const string& actor);
void workerMenu(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates, int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount, string undoUser[], string undoType[], string undoTag[], string undoName[], int undoHours[], string undoMed[], int* undoCount, const string& dateStr, const string& actor);
void oxygenMenu(const string sectionNames[], const int sectionDepths[], const string sectionCrewStatus[], const int sectionTotalAssigned[], bool crewAssigned);
// Runs role-based main menu loop until user logs out; params: session info and all module arrays; returns: void
void mainMenu(int currentUser, string usernames[], string passwords[], char roles[], int attempts[], int* userCount,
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

// Starts the login and menu loop and frees dynamic memory on exit; params: none; returns: 0
int main() {
    string usernames[MAX_USERS];
    string passwords[MAX_USERS];
    char roles[MAX_USERS];
    int attempts[MAX_USERS];
    int userCount = 0;

    if (!loadUsers(usernames, passwords, roles, attempts, &userCount)) {
        return 0;
    }

    string* wTags = NULL;
    string* wNames = NULL;
    int* wHours = NULL;
    string* wMedDates = NULL;
    int* wEmpNums = NULL;
    char* wShifts = NULL;
    int* wSkills = NULL;
    int workerCount = 0;

    string undoUser[MAX_UNDO];
    string undoType[MAX_UNDO];
    string undoTag[MAX_UNDO];
    string undoName[MAX_UNDO];
    string undoMed[MAX_UNDO];
    int undoHours[MAX_UNDO];
    int undoCount = 0;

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

    for (int s = 0; s < NUM_SECTIONS; s++) {
        for (int k = 0; k < NUM_SKILLS; k++) {
            crewDemand[s][k] = 0;
        }
    }
    bool sectionsLoaded = false;

    int tunnels[NUM_JUNCTIONS][NUM_JUNCTIONS];
    bool tunnelsLoaded = false;
    int escapePathCount[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    double escapeBestTime[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    int escapeBestDist[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    string escapeBestRoute[NUM_SECTIONS] = {"N/A", "N/A", "N/A", "N/A", "N/A"};
    string escapeFlags[NUM_SECTIONS] = {"NO-ESCAPE", "NO-ESCAPE", "NO-ESCAPE", "NO-ESCAPE", "NO-ESCAPE"};
    bool escapePlanned = false;

    int* wAssignState = NULL;
    int wAssignSize = 0;
    int standbyIdx[NUM_SKILLS] = {-1, -1, -1, -1, -1};
    string sectionCrewStatus[NUM_SECTIONS] = {"NONE", "NONE", "NONE", "NONE", "NONE"};
    int crewGiven[NUM_SECTIONS][NUM_SKILLS];

    for (int s = 0; s < NUM_SECTIONS; s++) {
        for (int k = 0; k < NUM_SKILLS; k++) {
            crewGiven[s][k] = 0;
        }
    }
    int sectionTotalAssigned[NUM_SECTIONS] = {0, 0, 0, 0, 0};
    bool crewAssigned = false;

    while (true) {
        int currentUser = loginUser(usernames, passwords, roles, attempts, userCount);
        if (currentUser == -1) {
            break;
        }

        string dateStr = "";
        char shift = 'A';
        askDateAndShift(&dateStr, &shift);
        writeLog(dateStr, usernames[currentUser], "LOGIN", string("Shift ") + shift);

        mainMenu(currentUser, usernames, passwords, roles, attempts, &userCount, dateStr, shift,
                 wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, &workerCount,
                 undoUser, undoType, undoTag, undoName, undoHours, undoMed, &undoCount,
                 gasReadings, gasRepaired, failedCounts, gasStatuses, &gasLoaded,
                 sectionNames, sectionDepths, sectionTonnes, sectionScores, sectionOrder, crewDemand, &sectionsLoaded,
                 tunnels, &tunnelsLoaded, escapePathCount, escapeBestTime, escapeBestDist, escapeBestRoute, escapeFlags, &escapePlanned,
                 wAssignState, &wAssignSize, standbyIdx, sectionCrewStatus, crewGiven, sectionTotalAssigned, &crewAssigned);

        cout << "\nLogged out. Returning to login screen...\n\n";
    }

    delete[] wAssignState;
    clearWorkers(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, &workerCount);

    return 0;
}

// Converts an integer to string without sstream; params: num; returns: string
string numToString(int num) {
    if (num == 0) {
        return "0";
    }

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

    if (neg) {
        res = "-" + res;
    }

    return res;
}

// Converts all letters in text to lowercase; params: text; returns: lowercase string
string makeLower(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        text[i] = (char)tolower(text[i]);
    }
    return text;
}

// Trims spaces and converts letters to uppercase; params: text; returns: clean uppercase string
string cleanUpper(const string& text) {
    int start = 0;
    while (start < (int)text.length() && text[start] == ' ') {
        start++;
    }

    int end = (int)text.length() - 1;
    while (end >= start && text[end] == ' ') {
        end--;
    }

    string result = "";
    for (int i = start; i <= end; i++) {
        result += (char)toupper(text[i]);
    }

    return result;
}

// Replaces underscores with spaces for display; params: text; returns: display string
string toDisplayName(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '_') {
            text[i] = ' ';
        }
    }
    return text;
}

// Trims spaces and replaces spaces with underscores for file storage; params: text; returns: saved string
string toSavedName(string text) {
    int start = 0;
    while (start < (int)text.length() && text[start] == ' ') {
        start++;
    }

    int end = (int)text.length() - 1;
    while (end >= start && text[end] == ' ') {
        end--;
    }

    string res = "";
    for (int i = start; i <= end; i++) {
        res += (text[i] == ' ') ? '_' : text[i];
    }

    return res;
}

// Checks whether a DDMM string is a valid calendar date (Feb has 28 days); params: d; returns: bool
bool checkDate(const string& d) {
    if (d.length() != 4) {
        return false;
    }

    for (int i = 0; i < 4; i++) {
        if (!isdigit(d[i])) {
            return false;
        }
    }

    int day = (d[0] - '0') * 10 + (d[1] - '0');
    int month = (d[2] - '0') * 10 + (d[3] - '0');

    return (month >= 1 && month <= 12 && day >= 1 && day <= DAYS_IN_MONTH[month - 1]);
}

// Safely reads an integer from a full input line without crashing; params: prompt, outVal pointer; returns: bool
bool getNumber(const string& prompt, int* outVal) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        return false;
    }

    int start = 0;
    while (start < (int)line.length() && line[start] == ' ') {
        start++;
    }

    int end = (int)line.length() - 1;
    while (end >= start && line[end] == ' ') {
        end--;
    }

    if (start > end) {
        return false;
    }

    int sign = 1;
    if (line[start] == '-') {
        sign = -1;
        start++;
    }

    if (start > end) {
        return false;
    }

    int value = 0;
    for (int i = start; i <= end; i++) {
        if (!isdigit(line[i])) {
            return false;
        }
        value = value * 10 + (line[i] - '0');
    }

    *outVal = value * sign;
    return true;
}

// Loads users.txt into parallel arrays; params: user arrays and userCount pointer; returns: bool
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

// Saves all users back to users.txt; params: user arrays and userCount; returns: void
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

// Encodes a password (reverse, swap case, flip digits 9-d); params: plain; returns: encoded string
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

// Checks if text contains sub ignoring case without find(); params: text, sub; returns: bool
bool hasWordIgnoreCase(const string& text, const string& sub) {
    string t = makeLower(text);
    string s = makeLower(sub);

    if (s.length() == 0 || s.length() > t.length()) {
        return false;
    }

    for (int i = 0; i <= (int)t.length() - (int)s.length(); i++) {
        bool match = true;
        for (int j = 0; j < (int)s.length(); j++) {
            if (t[i + j] != s[j]) {
                match = false;
                break;
            }
        }
        if (match) {
            return true;
        }
    }

    return false;
}

// Checks all 7 password policy rules and prints reason if invalid; params: pass, username; returns: bool
bool checkPassword(const string& pass, const string& username) {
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

        if (isdigit(c)) {
            digitCount++;
        }

        if (c == '!' || c == '&' || c == '*' || c == '?') {
            hasSpecial = true;
        }

        if (i >= MAX_REPEAT_CHARS - 1) {
            bool allSame = true;
            for (int k = 1; k < MAX_REPEAT_CHARS; k++) {
                if (pass[i - k] != c) {
                    allSame = false;
                }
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

    if (hasWordIgnoreCase(pass, username)) {
        cout << "Refused: password must not contain the username.\n";
        return false;
    }

    return true;
}

// Validates a new username (4-10 alphanumeric, unique); params: uname, usernames[], userCount; returns: bool
bool checkUsername(const string& uname, const string usernames[], int userCount) {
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

    if (findUser(usernames, userCount, uname) != -1) {
        cout << "Username already exists.\n";
        return false;
    }

    return true;
}

// Finds a username index in usernames[]; params: usernames[], userCount, target; returns: index or -1
int findUser(const string usernames[], int userCount, const string& target) {
    for (int i = 0; i < userCount; i++) {
        if (usernames[i] == target) {
            return i;
        }
    }
    return -1;
}

// Handles user login, lockouts, max 6 session tries, and forced password change; params: user arrays, count; returns: user index or -1
int loginUser(string usernames[], string passwords[], char roles[], int attempts[], int userCount) {
    int sessionFails = 0;
    cout << "=== MINE GUARD LOGIN ===\n";

    while (sessionFails < MAX_SESSION_ATTEMPTS) {
        string uname, pass;

        cout << "Username: ";
        getline(cin, uname);
        cout << "Password: ";
        getline(cin, pass);

        int idx = findUser(usernames, userCount, uname);
        if (idx == -1) {
            sessionFails++;
            cout << "Invalid username. (" << (MAX_SESSION_ATTEMPTS - sessionFails) << " session tries left)\n";
            writeLog("0000", uname, "LOGIN-FAIL", "Unknown username");
            continue;
        }

        if (attempts[idx] >= MAX_USER_ATTEMPTS) {
            sessionFails++;
            cout << "Account locked. Contact Safety Officer.\n";
            writeLog("0000", uname, "LOCKED", "Attempted login on locked account");
            continue;
        }

        if (encodePassword(pass) != passwords[idx]) {
            attempts[idx]++;
            sessionFails++;
            saveUsers(usernames, passwords, roles, attempts, userCount);

            int left = MAX_USER_ATTEMPTS - attempts[idx];
            if (left <= 0) {
                cout << "Wrong password. Account is now LOCKED.\n";
                writeLog("0000", uname, "LOCKED", "Reached max failed attempts");
            } else {
                cout << "Wrong password. " << left << " attempt(s) left before lock.\n";
                writeLog("0000", uname, "LOGIN-FAIL", "Wrong password");
            }
            continue;
        }

        attempts[idx] = 0;
        saveUsers(usernames, passwords, roles, attempts, userCount);
        cout << "Login accepted. Welcome, " << usernames[idx] << "!\n";

        if (!checkPassword(pass, usernames[idx])) {
            cout << "Your current password breaks policy. You must set a new password.\n";

            string newPass;
            do {
                cout << "New password: ";
                getline(cin, newPass);
            } while (!checkPassword(newPass, usernames[idx]));

            passwords[idx] = encodePassword(newPass);
            saveUsers(usernames, passwords, roles, attempts, userCount);
            writeLog("0000", usernames[idx], "PASSWORD-CHANGE", "Forced policy update");
            cout << "Password updated successfully.\n";
        }

        return idx;
    }

    cout << "Too many failed login attempts (" << MAX_SESSION_ATTEMPTS << "). Program closing.\n";
    return -1;
}

// Prompts until valid DDMM date and shift (A, B, or C) are entered; params: outDate, outShift pointers; returns: void
void askDateAndShift(string* outDate, char* outShift) {
    while (true) {
        cout << "Enter today's date (DDMM): ";
        string d;
        getline(cin, d);

        if (checkDate(d)) {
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

// Prints all users with role and failed attempts (no passwords); params: user arrays and userCount; returns: void
void listUsers(const string usernames[], const char roles[], const int attempts[], int userCount) {
    cout << "\n" << left << setw(15) << "Username" << setw(8) << "Role" << "Failed Attempts\n";
    cout << "------------------------------------\n";

    for (int i = 0; i < userCount; i++) {
        cout << left << setw(15) << usernames[i] << setw(8) << roles[i] << attempts[i];
        if (attempts[i] >= MAX_USER_ATTEMPTS) {
            cout << " (LOCKED)";
        }
        cout << "\n";
    }
}

// Safety Officer: adds a new user, saves users.txt, and logs USER-ADD; params: user arrays, count, dateStr, actor; returns: void
void addUser(string usernames[], string passwords[], char roles[], int attempts[], int* userCount, const string& dateStr, const string& actor) {
    if (*userCount >= MAX_USERS) {
        cout << "User limit reached.\n";
        return;
    }

    string uname, pass, roleStr;

    cout << "New username (4-10 alphanumeric): ";
    getline(cin, uname);
    if (!checkUsername(uname, usernames, *userCount)) {
        return;
    }

    cout << "New password: ";
    getline(cin, pass);
    if (!checkPassword(pass, uname)) {
        return;
    }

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
    writeLog(dateStr, actor, "USER-ADD", "Added " + uname);

    cout << "User " << uname << " added.\n";
}

// Safety Officer: resets a locked user's failed attempts to 0 and saves; params: user arrays, count, dateStr, actor; returns: void
void unlockUser(const string usernames[], int attempts[], int userCount, const string passwords[], const char roles[], const string& dateStr, const string& actor) {
    string uname;
    cout << "Username to unlock: ";
    getline(cin, uname);

    int idx = findUser(usernames, userCount, uname);
    if (idx == -1) {
        cout << "User not found.\n";
        return;
    }

    attempts[idx] = 0;
    saveUsers(usernames, passwords, roles, attempts, userCount);
    writeLog(dateStr, actor, "UNLOCK", "Unlocked " + uname);

    cout << "User " << uname << " unlocked.\n";
}

// Shows Safety Officer user management submenu; params: user arrays, userCount, dateStr, actor; returns: void
void userMenu(string usernames[], string passwords[], char roles[], int attempts[],
              int* userCount, const string& dateStr, const string& actor) {
    cout << "\n--- User Management ---\n";
    cout << "1. List Users\n";
    cout << "2. Add User\n";
    cout << "3. Unlock User\n";

    int opt = 0;
    if (!getNumber("Option: ", &opt)) {
        cout << "Invalid input.\n";
        return;
    }

    if (opt == 1) {
        listUsers(usernames, roles, attempts, *userCount);
    } else if (opt == 2) {
        addUser(usernames, passwords, roles, attempts, userCount, dateStr, actor);
    } else if (opt == 3) {
        unlockUser(usernames, attempts, *userCount, passwords, roles, dateStr, actor);
    } else {
        cout << "Invalid option.\n";
    }
}

// Shows worker registry, undo, and tag decoder submenu; params: worker/undo arrays, dateStr, actor; returns: void
void workerMenu(string*& wTags, string*& wNames, int*& wHours, string*& wMedDates,
                int*& wEmpNums, char*& wShifts, int*& wSkills, int* workerCount,
                string undoUser[], string undoType[], string undoTag[], string undoName[],
                int undoHours[], string undoMed[], int* undoCount,
                const string& dateStr, const string& actor) {
    cout << "\n--- Worker Registry ---\n";
    cout << "1. Load Workers (workers.txt)\n";
    cout << "2. Show Workers Table\n";
    cout << "3. Add Worker\n";
    cout << "4. Edit Worker Hours\n";
    cout << "5. Edit Worker Medical Date\n";
    cout << "6. Delete Worker\n";
    cout << "7. Undo Last Worker Change\n";
    cout << "8. Decode & Validate Miner Tag\n";

    int opt = 0;
    if (!getNumber("Option: ", &opt)) {
        cout << "Invalid input.\n";
        return;
    }

    if (opt == 1) {
        loadWorkers(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount);
    } else if (opt == 2) {
        displayWorkers(wTags, wNames, wShifts, wSkills, wHours, wMedDates, *workerCount);
    } else if (opt == 3) {
        addWorker(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
    } else if (opt == 4) {
        editWorkerHours(wTags, wNames, wHours, wMedDates, *workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
    } else if (opt == 5) {
        editWorkerMedical(wTags, wNames, wHours, wMedDates, *workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
    } else if (opt == 6) {
        deleteWorker(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
    } else if (opt == 7) {
        undoLastChange(undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount, dateStr, actor);
    } else if (opt == 8) {
        testTag();
    } else {
        cout << "Invalid option.\n";
    }
}

// Shows oxygen planner submenu (section plan or calculator); params: section arrays, crewAssigned; returns: void
void oxygenMenu(const string sectionNames[], const int sectionDepths[],
                const string sectionCrewStatus[], const int sectionTotalAssigned[], bool crewAssigned) {
    cout << "\n--- Oxygen Cylinder Planner ---\n";
    cout << "1. Plan for Staffed Sections\n";
    cout << "2. Cylinder Calculator (Any Minutes)\n";

    int opt = 0;
    if (!getNumber("Option: ", &opt)) {
        cout << "Invalid input.\n";
        return;
    }

    if (opt == 1) {
        displayOxygenPlan(sectionNames, sectionDepths, sectionCrewStatus, sectionTotalAssigned, crewAssigned);
    } else if (opt == 2) {
        oxygenCalculator();
    } else {
        cout << "Invalid option.\n";
    }
}

// Runs role-based main menu loop until user logs out; params: session info and all module arrays; returns: void
void mainMenu(int currentUser, string usernames[], string passwords[], char roles[], int attempts[], int* userCount,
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

        if (role == 'O') {
            cout << "1. User Management\n";
        }
        if (role == 'O' || role == 'S') {
            cout << "2. Worker Registry & Tag Decoder\n";
        }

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

        if (role == 'O') {
            cout << "11. View Shift Log (Last 10)\n";
        }
        cout << "0. Logout\n";

        if (!getNumber("Choice: ", &choice)) {
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        if (role == 'O' && choice == 1) {
            userMenu(usernames, passwords, roles, attempts, userCount, dateStr, actor);
        } else if ((role == 'O' || role == 'S') && choice == 2) {
            workerMenu(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount, undoUser, undoType, undoTag, undoName, undoHours, undoMed, undoCount, dateStr, actor);
        } else if (choice == 3) {
            if (*workerCount == 0 && role == 'G') {
                loadWorkers(wTags, wNames, wHours, wMedDates, wEmpNums, wShifts, wSkills, workerCount);
            }
            searchMenu(wTags, wNames, wShifts, wSkills, wHours, wMedDates, *workerCount, dateStr);
        } else if ((role == 'O' || role == 'S') && choice == 4) {
            if (loadGasData(gasReadings, gasRepaired, failedCounts, gasStatuses, gasLoaded)) {
                displayGasReport(gasReadings, gasRepaired, failedCounts, gasStatuses, sectionNames, *gasLoaded);
            }
        } else if ((role == 'O' || role == 'S') && choice == 5) {
            displayFitness(wTags, wNames, wShifts, wSkills, wHours, wMedDates, *workerCount, dateStr, shift);
        } else if ((role == 'O' || role == 'S') && choice == 6) {
            if (loadSections(sectionNames, sectionDepths, sectionTonnes, sectionScores, sectionOrder, crewDemand, sectionsLoaded)) {
                displaySections(sectionNames, sectionDepths, sectionTonnes, sectionScores, sectionOrder, crewDemand, *sectionsLoaded);
            }
        } else if ((role == 'O' || role == 'S') && choice == 7) {
            if (!(*gasLoaded) || !(*sectionsLoaded)) {
                cout << "Please run Gas Monitor (4) and Sections (6) first.\n";
            } else if (loadTunnels(tunnels, tunnelsLoaded)) {
                planEscapeRoutes(tunnels, gasStatuses, sectionNames, dateStr, escapePathCount, escapeBestTime, escapeBestDist, escapeBestRoute, escapeFlags, escapePlanned);
            }
        } else if ((role == 'O' || role == 'S') && choice == 8) {
            if (*workerCount == 0 || !(*gasLoaded) || !(*sectionsLoaded) || !(*escapePlanned)) {
                cout << "Please load Workers (2), Gas (4), Sections (6), and Escape Routes (7) first.\n";
            } else {
                assignCrews(wTags, wNames, wShifts, wSkills, wHours, wEmpNums, wMedDates, *workerCount, sectionNames, sectionOrder, crewDemand, gasStatuses, escapeFlags, dateStr, shift, actor, wAssignState, wAssignSize, standbyIdx, sectionCrewStatus, crewGiven, sectionTotalAssigned, crewAssigned);
            }
        } else if ((role == 'O' || role == 'S') && choice == 9) {
            oxygenMenu(sectionNames, sectionDepths, sectionCrewStatus, sectionTotalAssigned, *crewAssigned);
        } else if (choice == 10) {
            if (role == 'G') {
                viewShiftReport(dateStr, shift);
            } else {
                makeShiftReport(wTags, wNames, wShifts, wSkills, wHours, wEmpNums, wAssignState, *workerCount, sectionNames, sectionDepths, gasStatuses, sectionCrewStatus, escapeFlags, escapeBestTime, crewDemand, crewGiven, sectionTotalAssigned, dateStr, shift, actor, *crewAssigned);
            }
        } else if (role == 'O' && choice == 11) {
            viewLogs();
        } else {
            cout << "Invalid or unauthorized option.\n";
        }
    }
}
