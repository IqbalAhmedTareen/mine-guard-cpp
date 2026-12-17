#ifndef MODULE7_SECTIONS_H
#define MODULE7_SECTIONS_H

// ============================================================
// MODULE 7: SECTION REGISTRY AND CREW DEMAND - PROTOTYPES
// ============================================================
bool loadSectionsAndDemand(string sectionNames[], int sectionDepths[], int sectionTonnes[], int sectionScores[], int sectionOrder[], int crewDemand[][NUM_SKILLS], bool* sectionsLoaded);
void computePriorityOrder(const int sectionDepths[], const int sectionTonnes[], int sectionScores[], int sectionOrder[]);
void showSectionsAndDemand(const string sectionNames[], const int sectionDepths[], const int sectionTonnes[], const int sectionScores[], const int sectionOrder[], const int crewDemand[][NUM_SKILLS], bool sectionsLoaded);

// ============================================================
// MODULE 7: IMPLEMENTATION
// ============================================================

// Computes each section's priority score and sorts sectionOrder (0..4) by higher score, then deeper depth.
// Parameters: sectionDepths[], sectionTonnes[], sectionScores[], sectionOrder[]. Returns: void.
void computePriorityOrder(const int sectionDepths[], const int sectionTonnes[],
                          int sectionScores[], int sectionOrder[]) {
    for (int i = 0; i < NUM_SECTIONS; i++) {
        sectionScores[i] = (sectionDepths[i] / PRIORITY_DEPTH_DIV) * PRIORITY_DEPTH_MULT
                         + (sectionTonnes[i] / PRIORITY_TONNES_DIV);
        sectionOrder[i] = i;
    }

    // Simple selection sort on sectionOrder[] (keeps original section arrays in index order 1..5)
    for (int i = 0; i < NUM_SECTIONS - 1; i++) {
        int best = i;
        for (int j = i + 1; j < NUM_SECTIONS; j++) {
            int a = sectionOrder[j];
            int b = sectionOrder[best];
            if (sectionScores[a] > sectionScores[b] ||
                (sectionScores[a] == sectionScores[b] && sectionDepths[a] > sectionDepths[b])) {
                best = j;
            }
        }
        int tmp = sectionOrder[i];
        sectionOrder[i] = sectionOrder[best];
        sectionOrder[best] = tmp;
    }
}

// Loads sections.txt and crew_requests.txt into parallel arrays and a 2D demand matrix.
// Parameters: section arrays, 2D crewDemand, sectionsLoaded pointer. Returns: true if both files loaded.
bool loadSectionsAndDemand(string sectionNames[], int sectionDepths[], int sectionTonnes[],
                           int sectionScores[], int sectionOrder[],
                           int crewDemand[][NUM_SKILLS], bool* sectionsLoaded) {
    ifstream fsec(SECTIONS_FILE.c_str());
    if (!fsec.is_open()) {
        cout << "Error: Could not open " << SECTIONS_FILE << ".\n";
        return false;
    }
    int idx = 0, depth = 0, tonnes = 0;
    string name = "";
    int loadedCount = 0;
    while (fsec >> idx >> name >> depth >> tonnes) {
        if (idx >= 1 && idx <= NUM_SECTIONS) {
            sectionNames[idx - 1] = name;
            sectionDepths[idx - 1] = depth;
            sectionTonnes[idx - 1] = tonnes;
            loadedCount++;
        }
    }
    fsec.close();
    if (loadedCount < NUM_SECTIONS) {
        cout << "Error: Incomplete section data in " << SECTIONS_FILE << ".\n";
        return false;
    }

    // Clear 2D demand array before reading crew_requests.txt
    for (int s = 0; s < NUM_SECTIONS; s++) {
        for (int k = 0; k < NUM_SKILLS; k++) {
            crewDemand[s][k] = 0;
        }
    }

    ifstream freq(REQUESTS_FILE.c_str());
    if (!freq.is_open()) {
        cout << "Error: Could not open " << REQUESTS_FILE << ".\n";
        return false;
    }
    int reqSec = 0, reqSkill = 0, reqCount = 0, linesRead = 0;
    while (linesRead < MAX_REQUEST_LINES && (freq >> reqSec >> reqSkill >> reqCount)) {
        if (reqSec >= 1 && reqSec <= NUM_SECTIONS && reqSkill >= 1 && reqSkill <= NUM_SKILLS && reqCount > 0) {
            crewDemand[reqSec - 1][reqSkill - 1] += reqCount;
        }
        linesRead++;
    }
    freq.close();

    computePriorityOrder(sectionDepths, sectionTonnes, sectionScores, sectionOrder);
    *sectionsLoaded = true;
    cout << "Loaded sections and " << linesRead << " crew request line(s).\n";
    return true;
}

// Displays sections in priority order with scores, followed by the 2D demand table with row and column totals.
// Parameters: section arrays, 2D crewDemand, sectionsLoaded. Returns: void.
void showSectionsAndDemand(const string sectionNames[], const int sectionDepths[], const int sectionTonnes[],
                           const int sectionScores[], const int sectionOrder[],
                           const int crewDemand[][NUM_SKILLS], bool sectionsLoaded) {
    if (!sectionsLoaded) {
        cout << "Sections not loaded yet.\n";
        return;
    }

    cout << "\n--- Sections in Priority Order ---\n";
    cout << left << setw(6) << "Rank" << setw(6) << "Idx" << setw(18) << "Section"
         << setw(10) << "Depth(m)" << setw(10) << "Tonnes" << "Score\n";
    cout << "-----------------------------------------------------------\n";
    for (int i = 0; i < NUM_SECTIONS; i++) {
        int s = sectionOrder[i];
        cout << left << setw(6) << (i + 1) << setw(6) << (s + 1) << setw(18) << sectionNames[s]
             << setw(10) << sectionDepths[s] << setw(10) << sectionTonnes[s] << sectionScores[s] << "\n";
    }

    cout << "\n--- Crew Demand Table ---\n";
    cout << left << setw(18) << "Section";
    for (int k = 0; k < NUM_SKILLS; k++) cout << setw(10) << SKILL_NAMES[k];
    cout << "Total\n";
    cout << "--------------------------------------------------------------------------\n";

    int colTotals[NUM_SKILLS] = {0, 0, 0, 0, 0};
    int grandTotal = 0;
    for (int s = 0; s < NUM_SECTIONS; s++) {
        int rowTotal = 0;
        cout << left << setw(18) << sectionNames[s];
        for (int k = 0; k < NUM_SKILLS; k++) {
            cout << setw(10) << crewDemand[s][k];
            rowTotal += crewDemand[s][k];
            colTotals[k] += crewDemand[s][k];
        }
        grandTotal += rowTotal;
        cout << rowTotal << "\n";
    }
    cout << "--------------------------------------------------------------------------\n";
    cout << left << setw(18) << "Total";
    for (int k = 0; k < NUM_SKILLS; k++) cout << setw(10) << colTotals[k];
    cout << grandTotal << "\n";
}

#endif
