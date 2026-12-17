#ifndef MODULE2_TAG_H
#define MODULE2_TAG_H

// ============================================================
// MODULE 2: MINER TAG DECODER AND VALIDATOR - PROTOTYPES
// ============================================================
string decodeTag(const string& rawTag, string* outCleanTag, string* outMine, int* outEmpNum, char* outShift, int* outSkill, char* outExpectedCheck);
void runTagDecoderMenu();

// ============================================================
// MODULE 2: IMPLEMENTATION
// ============================================================

// Validates and decodes a miner tag in one function, returning "OK" or the first error name.
// Parameters: rawTag and pointer outputs for cleanTag, mine, empNum, shift, skill, expectedCheck.
// Returns: "OK", "FORMAT", "MINE", "EMPLOYEE", "SHIFT", "SKILL", or "CHECK".
string decodeTag(const string& rawTag, string* outCleanTag, string* outMine,
                 int* outEmpNum, char* outShift, int* outSkill, char* outExpectedCheck) {
    string tag = trimAndUpper(rawTag);
    *outCleanTag = tag;
    *outMine = "";
    *outEmpNum = 0;
    *outShift = ' ';
    *outSkill = 0;
    *outExpectedCheck = ' ';

    // 1. FORMAT: length 13, hyphens at 3, 8, 11
    if ((int)tag.length() != TAG_LENGTH || tag[3] != '-' || tag[8] != '-' || tag[11] != '-') {
        return "FORMAT";
    }
    // 2. MINE: 3 letters at 0..2
    for (int i = 0; i < 3; i++) {
        if (!isalpha(tag[i])) return "MINE";
    }
    *outMine = tag.substr(0, 3);

    // 3. EMPLOYEE: 4 digits at 4..7, value 1000..8999
    int emp = 0;
    for (int i = 4; i <= 7; i++) {
        if (!isdigit(tag[i])) return "EMPLOYEE";
        emp = emp * 10 + (tag[i] - '0');
    }
    if (emp < EMP_MIN || emp > EMP_MAX) return "EMPLOYEE";
    *outEmpNum = emp;

    // 4. SHIFT: A, B, or C at index 9
    char sh = tag[9];
    if (sh != 'A' && sh != 'B' && sh != 'C') return "SHIFT";
    *outShift = sh;

    // 5. SKILL: digit 1..5 at index 10
    if (!isdigit(tag[10])) return "SKILL";
    int sk = tag[10] - '0';
    if (sk < 1 || sk > NUM_SKILLS) return "SKILL";
    *outSkill = sk;

    // 6. CHECK: weighted sum of 5 digits mod 11
    int sum = (tag[4] - '0') * 1 + (tag[5] - '0') * 2 + (tag[6] - '0') * 3 +
              (tag[7] - '0') * 4 + (tag[10] - '0') * 5;
    int rem = sum % CHECK_MOD;
    char expected = (rem == 10) ? 'X' : (char)('0' + rem);
    *outExpectedCheck = expected;
    if (tag[12] != expected) return "CHECK";

    return "OK";
}

// Menu handler to type a miner tag and display its decoded details or error.
// Parameters: none. Returns: void.
void runTagDecoderMenu() {
    cout << "Enter miner tag: ";
    string raw;
    getline(cin, raw);

    string cleanTag, mine;
    int empNum = 0, skill = 0;
    char shift = ' ', expectedCheck = ' ';

    string status = decodeTag(raw, &cleanTag, &mine, &empNum, &shift, &skill, &expectedCheck);
    if (status == "OK") {
        cout << "Valid (" << cleanTag << "): Mine " << mine
             << ", Employee " << empNum
             << ", Shift " << shift
             << ", " << SKILL_NAMES[skill - 1] << ".\n";
    } else if (status == "CHECK") {
        cout << "CHECK error, should be " << expectedCheck << ".\n";
    } else {
        cout << status << " error.\n";
    }
}

#endif
