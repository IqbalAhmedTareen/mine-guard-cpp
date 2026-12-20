#ifndef MODULE7_SECTIONS_H
#define MODULE7_SECTIONS_H

// Reads sections.txt and crew_requests.txt into arrays and 2D demand; params: section arrays, demand, loaded; returns: bool
bool loadSections(string sectionNames[], int sectionDepths[], int sectionTonnes[], int sectionScores[], int sectionOrder[], int crewDemand[][NUM_SKILLS], bool* sectionsLoaded);
// Computes section priority scores and sorts sectionOrder by score then depth; params: depths, tonnes, scores, order; returns: void
void sortSectionPriority(const int sectionDepths[], const int sectionTonnes[], int sectionScores[], int sectionOrder[]);
// Shows sections in priority order and the 2D crew demand table; params: section arrays, demand, loaded; returns: void
void displaySections(const string sectionNames[], const int sectionDepths[], const int sectionTonnes[], const int sectionScores[], const int sectionOrder[], const int crewDemand[][NUM_SKILLS], bool sectionsLoaded);

// Computes section priority scores and sorts sectionOrder by score then depth; params: depths, tonnes, scores, order; returns: void
void sortSectionPriority(const int sectionDepths[], const int sectionTonnes[],
                         int sectionScores[], int sectionOrder[]) {
    for (int i = 0; i < NUM_SECTIONS; i++) {
        sectionScores[i] = (sectionDepths[i] / PRIORITY_DEPTH_DIV) * PRIORITY_DEPTH_MULT
                         + (sectionTonnes[i] / PRIORITY_TONNES_DIV);
        sectionOrder[i] = i;
    }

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

// Reads sections.txt and crew_requests.txt into arrays and 2D demand; params: section arrays, demand, loaded; returns: bool
bool loadSections(string sectionNames[], int sectionDepths[], int sectionTonnes[],
                  int sectionScores[], int sectionOrder[],
                  int crewDemand[][NUM_SKILLS], bool* sectionsLoaded) {
    ifstream fsec(SECTIONS_FILE.c_str());
    if (!fsec.is_open()) {
        cout << "Error: Could not open " << SECTIONS_FILE << ".\n";
        return false;
    }

    int idx = 0;
    int depth = 0;
    int tonnes = 0;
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

    int reqSec = 0;
    int reqSkill = 0;
    int reqCount = 0;
    int linesRead = 0;

    while (linesRead < MAX_REQUEST_LINES && (freq >> reqSec >> reqSkill >> reqCount)) {
        if (reqSec >= 1 && reqSec <= NUM_SECTIONS && reqSkill >= 1 && reqSkill <= NUM_SKILLS && reqCount > 0) {
            crewDemand[reqSec - 1][reqSkill - 1] += reqCount;
        }
        linesRead++;
    }
    freq.close();

    sortSectionPriority(sectionDepths, sectionTonnes, sectionScores, sectionOrder);
    *sectionsLoaded = true;

    cout << "Loaded sections and " << linesRead << " crew request line(s).\n";
    return true;
}

// Shows sections in priority order and the 2D crew demand table; params: section arrays, demand, loaded; returns: void
void displaySections(const string sectionNames[], const int sectionDepths[], const int sectionTonnes[],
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
    for (int k = 0; k < NUM_SKILLS; k++) {
        cout << setw(10) << SKILL_NAMES[k];
    }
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
    for (int k = 0; k < NUM_SKILLS; k++) {
        cout << setw(10) << colTotals[k];
    }
    cout << grandTotal << "\n";
}

#endif
