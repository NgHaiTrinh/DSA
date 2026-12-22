#include <iostream>
#include <string>
#include "../core/Models.h"
#include "../core/HashTable.h"
#include "../core/TriageQueue.h"
#include "../core/AppointmentIndex.h"
#include "../core/RecentList.h"
#include "../core/ClinicEngine.h"

using namespace std;

int totalTests = 0;
int passedTests = 0;

void check(bool condition, const string& testName) {
    totalTests++;
    if (condition) {
        passedTests++;
        cout << "[PASS] " << testName << endl;
    }
    else {
        cout << "[FAIL] " << testName << endl;
    }
}

Date makeDate(int year, int month, int day, int hour = 8, int minute = 0) {
    Date d;
    d.nam = year;
    d.thang = month;
    d.ngay = day;
    d.gio = hour;
    d.phut = minute;
    return d;
}

Patient makePatient(string id, string name, int level, Date date, bool priority = false) {
    Patient p;
    p.maBN = id;
    p.hoTen = name;
    p.mucDoKhanCap = level;
    p.thoiDiemDangKy = date;
    p.trangThai = CHO_KHAM;
    p.isPriority = priority;
    return p;
}

void testHashTable() {
    cout << "\n===== HASH TABLE =====\n";
    Patient p1 = makePatient("BN001", "An", 3, makeDate(2026, 1, 1));
    Patient p2 = makePatient("BN002", "Binh", 4, makeDate(2026, 1, 2));
    HashTable ht;
    check(ht.insert(p1.maBN, &p1), "Insert patient");
    check(ht.insert(p2.maBN, &p2), "Insert second patient");
    check(ht.find("BN001") == &p1, "Find existing patient");
    check(ht.find("BN999") == nullptr, "Find missing patient");
    check(!ht.insert("BN001", &p2), "Reject duplicate ID");
    check(ht.erase("BN001"), "Delete existing patient");
    check(ht.find("BN001") == nullptr, "Patient deleted successfully");
}

void testTriageQueue() {
    cout << "\n===== TRIAGE QUEUE =====\n";
    Patient p1 = makePatient("BN001", "An", 3, makeDate(2026, 1, 1));
    Patient p2 = makePatient("BN002", "Binh", 5, makeDate(2026, 1, 2));
    Patient p3 = makePatient("BN003", "Cuong", 2, makeDate(2026, 1, 3), true);
    TriageQueue queue;
    check(queue.add(&p1), "Add first patient");
    check(queue.add(&p2), "Add second patient");
    check(queue.add(&p3), "Add priority patient");
    check(queue.peek() == &p3, "Priority patient is at top");
    check(queue.getSize() == 3, "Queue size is 3");
    check(queue.updatePriority(&p1, 5), "Update urgency level");
    check(queue.poll() == &p3, "Poll highest priority patient");
    check(queue.removeAt(&p1), "Remove patient from queue");
    check(queue.getSize() == 1, "Queue size after removal");
}

void testAppointmentIndex() {
    cout << "\n===== APPOINTMENT INDEX =====\n";
    Patient p1 = makePatient("BN001", "An", 3, makeDate(2026, 1, 1));
    Patient p2 = makePatient("BN002", "Binh", 3, makeDate(2026, 1, 5));
    Patient p3 = makePatient("BN003", "Cuong", 3, makeDate(2026, 1, 10));
    AppointmentIndex index;
    index.insert(&p1);
    index.insert(&p2);
    index.insert(&p3);
    check(index.size() == 3, "Insert 3 appointments");
    auto result = index.queryRange(makeDate(2026, 1, 1), makeDate(2026, 1, 5));
    check(result.size() == 2, "Range query returns 2 patients");
    check(index.remove(&p2), "Remove appointment");
    check(index.size() == 2, "Index size after removal");
    index.clear();
    check(index.size() == 0, "Clear appointment index");
}

void testRecentList() {
    cout << "\n===== RECENT LIST =====\n";
    Patient p1 = makePatient("BN001", "An", 3, makeDate(2026, 1, 1));
    Patient p2 = makePatient("BN002", "Binh", 3, makeDate(2026, 1, 2));
    Patient p3 = makePatient("BN003", "Cuong", 3, makeDate(2026, 1, 3));
    RecentList recent(2);
    recent.recordVisited(&p1);
    recent.recordVisited(&p2);
    check(recent.size() == 2, "Record 2 visited patients");
    recent.recordVisited(&p3);
    check(recent.size() == 2, "Capacity limit is maintained");
    Patient* result[3] = { nullptr, nullptr, nullptr };
    int count = recent.getRecent(3, result, 3);
    check(count == 2, "Get recent patients");
    check(result[0] == &p3, "Newest patient is first");
    recent.recordVisited(&p2);
    recent.getRecent(3, result, 3);
    check(result[0] == &p2, "Existing patient moves to front");
    recent.clear();
    check(recent.isEmpty(), "Clear recent list");
}

void testClinicEngine() {
    cout << "\n===== CLINIC ENGINE =====\n";
    ClinicEngine clinic;
    check(clinic.dangKyKham("BN001", "An", 3, makeDate(2026, 1, 1)), "Add patient 1");
    check(clinic.dangKyKham("BN002", "Binh", 5, makeDate(2026, 1, 2)), "Add patient 2");
    check(clinic.dangKyKham("BN003", "Cuong", 4, makeDate(2026, 1, 3)), "Add patient 3");
    check(!clinic.dangKyKham("BN001", "An", 3, makeDate(2026, 1, 1)), "Reject duplicate patient");

    Patient* found = clinic.traCuuHoSo("BN001");
    check(found != nullptr && found->maBN == "BN001", "Search patient");
    check(clinic.tonTaiHoSo("BN002"), "Check patient existence");
    check(clinic.soLichHen() == 3, "Appointment count");

    Patient* highest = clinic.xemBenhNhanUuTien();
    check(highest != nullptr && highest->maBN == "BN002", "View highest priority patient");

    check(clinic.capNhatMucDoKhanCap("BN001", 5), "Update urgency");
    check(clinic.tamHoanKham("BN001"), "Temporarily postpone examination");
    check(clinic.tiepTucKham("BN001"), "Resume examination");
    check(clinic.ghiNhanDaKham("BN001"), "Record completed examination");
    check(clinic.soBenhNhanVuaKham() == 1, "Recent patient count");
    check(clinic.xoaHoSo("BN002"), "Delete patient record");
    check(!clinic.tonTaiHoSo("BN002"), "Deleted patient no longer exists");
}

int main() {
    cout << "====================================\n";
    cout << "       UNIT TEST - CLINIC SYSTEM\n";
    cout << "====================================\n";
    testHashTable();
    testTriageQueue();
    testAppointmentIndex();
    testRecentList();
    testClinicEngine();
    cout << "\n====================================\n";
    cout << "TOTAL: " << totalTests << endl;
    cout << "PASSED: " << passedTests << endl;
    cout << "FAILED: " << totalTests - passedTests << endl;
    cout << "====================================\n";
    return (passedTests == totalTests) ? 0 : 1;
}