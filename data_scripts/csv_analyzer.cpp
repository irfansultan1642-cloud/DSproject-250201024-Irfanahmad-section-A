#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

void summarizeBenchmarkCSV(const string& csvPath) {
    ifstream file(csvPath);
    if (!file.is_open()) {
        file.open("../" + csvPath);
    }

    if (!file.is_open()) {
        cout << "Error: Could not open " << csvPath << '\n';
        cout << "Run Option 11 in src/main.exe first to generate the CSV log.\n";
        return;
    }

    string header;
    getline(file, header);

    cout << "\n================ BENCHMARK CSV SUMMARY ================\n";
    cout << left << setw(12) << "Structure"
         << setw(10) << "Records"
         << setw(14) << "Build (us)"
         << setw(12) << "MixedOps"
         << setw(16) << "OpsTime (us)"
         << setw(14) << "Memory (KB)" << '\n';
    cout << "-------------------------------------------------------\n";

    string structure, recordsStr, buildStr, opsCountStr, opsTimeStr, memStr;
    while (getline(file, structure, ',')) {
        getline(file, recordsStr, ',');
        getline(file, buildStr, ',');
        getline(file, opsCountStr, ',');
        getline(file, opsTimeStr, ',');
        getline(file, memStr);

        cout << left << setw(12) << structure
             << setw(10) << recordsStr
             << setw(14) << buildStr
             << setw(12) << opsCountStr
             << setw(16) << opsTimeStr
             << setw(14) << memStr << '\n';
    }

    file.close();
    cout << "=======================================================\n";
}

void generateSampleDatasetCSV(const string& outPath, int count) {
    ofstream out(outPath);
    if (!out.is_open()) {
        out.open("../" + outPath);
    }

    if (!out.is_open()) {
        cout << "Error: Could not create " << outPath << '\n';
        return;
    }

    out << "ReservationID,EventID,Price,EventName,Seat,Section,Status\n";
    for (int i = 1; i <= count; i++) {
        int id = 1000 + i;
        int eventId = (i % 5) + 1;
        int price = (i % 3 == 0) ? 2500 : 1000;
        string section = (i % 3 == 0) ? "VIP" : "General";
        out << id << ',' << eventId << ',' << price << ','
            << "Stadium_Match_" << eventId << ','
            << "S" << i << ',' << section << ",Reserved\n";
    }

    out.close();
    cout << "Generated " << count << " sample records in " << outPath << '\n';
}

int main() {
    summarizeBenchmarkCSV("benchmarks/benchmark_results.csv");
    generateSampleDatasetCSV("data_scripts/sample_dataset_1000.csv", 1000);
    return 0;
}
