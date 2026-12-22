
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <cstdint>
#include <fstream>
#include <sstream>
#include "../core/Models.h"
#include "../core/HashTable.h"
#include "../core/TriageQueue.h"
#include "../core/AppointmentIndex.h"

using namespace std;
using namespace chrono;

volatile uintptr_t benchmarkSink = 0;

Date makeDate(int year, int month, int day) {
    Date d;
    d.nam = year;
    d.thang = month;
    d.ngay = day;
    return d;
}

TrangThai parseTrangThai(const string& s) {
    if (s == "TAM_HOAN") return TAM_HOAN;
    if (s == "DANG_KHAM") return DANG_KHAM;
    if (s == "DA_KHAM") return DA_KHAM;
    if (s == "CHO_KHAM") return CHO_KHAM;
    if (s == "1") return TAM_HOAN;
    if (s == "2") return DANG_KHAM;
    if (s == "3") return DA_KHAM;
    return CHO_KHAM;
}

vector<Patient> loadPatientsRaw(const string& filename) {
    vector<Patient> patients;
    ifstream in(filename);
    if (!in.is_open()) {
        return patients;
    }

    string line;
    getline(in, line); // Bo qua dong tieu de

    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string maBN, hoTen, mucDoStr, namStr, thangStr, ngayStr, gioStr, phutStr, trangThaiStr, isPriorityStr;

        getline(ss, maBN, ',');
        getline(ss, hoTen, ',');
        getline(ss, mucDoStr, ',');
        getline(ss, namStr, ',');
        getline(ss, thangStr, ',');
        getline(ss, ngayStr, ',');
        getline(ss, gioStr, ',');
        getline(ss, phutStr, ',');
        getline(ss, trangThaiStr, ',');
        getline(ss, isPriorityStr, ',');

        if (maBN.empty()) continue;

        Patient p;
        p.maBN = maBN;
        p.hoTen = hoTen;
        p.mucDoKhanCap = stoi(mucDoStr);
        p.thoiDiemDangKy.nam = stoi(namStr);
        p.thoiDiemDangKy.thang = stoi(thangStr);
        p.thoiDiemDangKy.ngay = stoi(ngayStr);
        p.thoiDiemDangKy.gio = stoi(gioStr);
        p.thoiDiemDangKy.phut = stoi(phutStr);
        p.trangThai = parseTrangThai(trangThaiStr);
        p.isPriority = (stoi(isPriorityStr) != 0);
        p.heapIndex = -1;

        patients.push_back(p);
    }

    in.close();
    return patients;
}

Patient* linearFind(const vector<Patient>& patients, const string& id) {
    for (const auto& p : patients) {
        if (p.maBN == id) return const_cast<Patient*>(&p);
    }
    return nullptr;
}

Patient* linearHighest(const vector<Patient>& patients, const TriageQueue& comparator) {
    Patient* best = nullptr;
    for (const auto& p : patients) {
        if (p.trangThai != CHO_KHAM) continue;
        Patient* current = const_cast<Patient*>(&p);
        if (best == nullptr || comparator.isHigherPriority(current, best)) {
            best = current;
        }
    }
    return best;
}

vector<Patient*> linearRange(const vector<Patient>& patients, const Date& from, const Date& to) {
    vector<Patient*> result;
    for (const auto& p : patients) {
        if (!(p.thoiDiemDangKy < from) && !(to < p.thoiDiemDangKy)) {
            result.push_back(const_cast<Patient*>(&p));
        }
    }
    return result;
}

template<typename Function>
double averageTime(Function func) {
    double total = 0;
    for (int i = 0; i < 10; i++) {
        auto start = steady_clock::now();
        func();
        auto finish = steady_clock::now();
        total += duration<double, milli>(finish - start).count();
    }
    return total / 10.0;
}

void runBenchmark(const string& filename) {
    cout << "\n========================================\n";
    cout << "DATASET: " << filename << endl;
    cout << "========================================\n";

    vector<Patient> patients = loadPatientsRaw(filename);

    if (patients.empty()) {
        cout << "Khong doc duoc du lieu!\n";
        return;
    }

    int n = static_cast<int>(patients.size());
    cout << "So benh nhan: " << n << endl;

    // Tao 100 ma benh nhan de truy van
    vector<string> queryIds;
    int queryCount = min(100, n);

    for (int i = 0; i < queryCount; i++) {
        queryIds.push_back(patients[(i * n) / queryCount].maBN);
    }

    // =====================================
    // 1. HASH TABLE VS LINEAR SEARCH
    // =====================================

    HashTable hashTable;

    for (auto& p : patients) {
        hashTable.insert(p.maBN, &p);
    }

    double hashTime = averageTime([&]() {
        for (const auto& id : queryIds) {
            Patient* result = hashTable.find(id);
            benchmarkSink = benchmarkSink + reinterpret_cast<uintptr_t>(result);
        }
        });

    double linearFindTime = averageTime([&]() {
        for (const auto& id : queryIds) {
            Patient* result = linearFind(patients, id);
            benchmarkSink = benchmarkSink + reinterpret_cast<uintptr_t>(result);
        }
        });

    cout << "\n[1] HASH TABLE VS LINEAR SEARCH\n";
    cout << "Hash Table: " << hashTime << " ms\n";
    cout << "Linear Search: " << linearFindTime << " ms\n";

    // =====================================
    // 2. INDEXED HEAP VS LINEAR SCAN
    // =====================================

    TriageQueue queue;

    for (auto& p : patients) {
        if (p.trangThai == CHO_KHAM) {
            queue.add(&p);
        }
    }

    double heapTime = averageTime([&]() {
        for (int i = 0; i < queryCount; i++) {
            Patient* result = queue.peek();
            benchmarkSink = benchmarkSink + reinterpret_cast<uintptr_t>(result);
        }
        });

    double linearHeapTime = averageTime([&]() {
        for (int i = 0; i < queryCount; i++) {
            Patient* result = linearHighest(patients, queue);
            benchmarkSink = benchmarkSink + reinterpret_cast<uintptr_t>(result);
        }
        });

    cout << "\n[2] INDEXED HEAP VS LINEAR SCAN\n";
    cout << "Indexed Heap: " << heapTime << " ms\n";
    cout << "Linear Scan: " << linearHeapTime << " ms\n";

    // =====================================
    // 3. BALANCED TREE VS LINEAR SCAN
    // =====================================

    AppointmentIndex appointmentIndex;

    for (auto& p : patients) {
        appointmentIndex.insert(&p);
    }

    Date from = makeDate(2026, 6, 1);
    Date to = makeDate(2026, 6, 7);

    double treeTime = averageTime([&]() {
        for (int i = 0; i < 10; i++) {
            vector<Patient*> result = appointmentIndex.queryRange(from, to);
            benchmarkSink = benchmarkSink + result.size();
        }
        });

    double linearRangeTime = averageTime([&]() {
        for (int i = 0; i < 10; i++) {
            vector<Patient*> result = linearRange(patients, from, to);
            benchmarkSink = benchmarkSink + result.size();
        }
        });

    cout << "\n[3] BALANCED TREE VS LINEAR SCAN\n";
    cout << "Balanced Tree: " << treeTime << " ms\n";
    cout << "Linear Scan: " << linearRangeTime << " ms\n";

    cout << "\n----------------------------------------\n";
    cout << "HOAN THANH BENCHMARK: " << filename << endl;
}

int main() {
    cout << "========================================\n";
    cout << "       CLINIC SYSTEM BENCHMARK\n";
    cout << "========================================\n";

    runBenchmark("patients_10k.csv");
    runBenchmark("patients_100k.csv");

    cout << "\nBenchmark da hoan tat!\n";
    cout << "Checksum: " << benchmarkSink << endl;

    return 0;
}
