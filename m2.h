#ifndef MODULE2_TAG_H
#define MODULE2_TAG_H

// Validates a miner tag and returns "OK" or first error; params: rawTag and output pointers; returns: status string
string checkTag(const string& rawTag, string* outCleanTag, string* outMine, int* outEmpNum, char* outShift, int* outSkill, char* outExpectedCheck);
void testTag();

// Validates a miner tag and returns "OK" or first error; params: rawTag and output pointers; returns: status string
string checkTag(const string& rawTag, string* outCleanTag, string* outMine,
                int* outEmpNum, char* outShift, int* outSkill, char* outExpectedCheck) {
    string tag = cleanUpper(rawTag);

    *outCleanTag = tag;
    *outMine = "";
    *outEmpNum = 0;
    *outShift = ' ';
    *outSkill = 0;
    *outExpectedCheck = ' ';

    if ((int)tag.length() != TAG_LENGTH || tag[3] != '-' || tag[8] != '-' || tag[11] != '-') {
        return "FORMAT";
    }

    for (int i = 0; i < 3; i++) {
        if (!isalpha(tag[i])) {
            return "MINE";
        }
    }
    *outMine = tag.substr(0, 3);

    int emp = 0;
    for (int i = 4; i <= 7; i++) {
        if (!isdigit(tag[i])) {
            return "EMPLOYEE";
        }
        emp = emp * 10 + (tag[i] - '0');
    }

    if (emp < EMP_MIN || emp > EMP_MAX) {
        return "EMPLOYEE";
    }
    *outEmpNum = emp;

    char sh = tag[9];
    if (sh != 'A' && sh != 'B' && sh != 'C') {
        return "SHIFT";
    }
    *outShift = sh;

    if (!isdigit(tag[10])) {
        return "SKILL";
    }

    int sk = tag[10] - '0';
    if (sk < 1 || sk > NUM_SKILLS) {
        return "SKILL";
    }
    *outSkill = sk;

    int sum = (tag[4] - '0') * 1 + (tag[5] - '0') * 2 + (tag[6] - '0') * 3
            + (tag[7] - '0') * 4 + (tag[10] - '0') * 5;
    int rem = sum % CHECK_MOD;
    char expected = (rem == 10) ? 'X' : (char)('0' + rem);
    *outExpectedCheck = expected;

    if (tag[12] != expected) {
        return "CHECK";
    }

    return "OK";
}

// Lets the user type a tag and prints its decoded fields or error; params: none; returns: void
void testTag() {
    cout << "Enter miner tag: ";
    string raw;
    getline(cin, raw);

    string cleanTag;
    string mine;
    int empNum = 0;
    int skill = 0;
    char shift = ' ';
    char expectedCheck = ' ';

    string status = checkTag(raw, &cleanTag, &mine, &empNum, &shift, &skill, &expectedCheck);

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
