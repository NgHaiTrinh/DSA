#include "../core/Models.h"
#include "../core/RecentList.h"
#include "../presentation/ConsoleMenu.h"
#include <cassert>
#include <iostream>
#include <string>

// Bo test tu dong cho RecentList & ConsoleMenu (Thanh vien 4 - KHONG dung std::vector)
// Tuong thich 100% voi Models.h cua nhom (nam/thang/ngay/gio/phut, khong co constructor rieng).

static Date makeDate(int gio, int phut, int ngay, int thang, int nam) {
    Date d;
    d.nam = nam;
    d.thang = thang;
    d.ngay = ngay;
    d.gio = gio;
    d.phut = phut;
    return d;
}

static Patient makePatient(const std::string& id, const std::string& name, int urgency, const Date& ts) {
    Patient p;
    p.maBN = id;
    p.hoTen = name;
    p.mucDoKhanCap = urgency;
    p.thoiDiemDangKy = ts;
    p.trangThai = CHO_KHAM;
    p.isPriority = false;
    p.heapIndex = -1;
    return p;
}

static void testEmptyList() {
    RecentList rl(50);
    Patient* out[50];
    assert(rl.isEmpty());
    assert(rl.size() == 0);
    assert(rl.getRecent(5, out, 50) == 0);
    assert(rl.getRecent(0, out, 50) == 0);
    assert(rl.getRecent(-3, out, 50) == 0);

    // Ghi nhan nullptr khong gay loi
    rl.recordVisited(nullptr);
    assert(rl.isEmpty());
    std::cout << "[PASS] Test 1: Danh sach rong & tham so bien (k <= 0, nullptr)\n";
}

static void testOrderNewestFirst() {
    RecentList rl(50);
    Patient p1 = makePatient("BN01", "Nguyen Van A", 2, makeDate(8, 0, 15, 12, 2026));
    Patient p2 = makePatient("BN02", "Tran Thi B", 3, makeDate(8, 10, 15, 12, 2026));
    Patient p3 = makePatient("BN03", "Le Van C", 1, makeDate(8, 20, 15, 12, 2026));

    rl.recordVisited(&p1);
    rl.recordVisited(&p2);
    rl.recordVisited(&p3);

    assert(rl.size() == 3);
    Patient* top2[2];
    int n1 = rl.getRecent(2, top2, 2);
    assert(n1 == 2);
    assert(top2[0]->maBN == "BN03");
    assert(top2[1]->maBN == "BN02");

    Patient* all[10];
    int n2 = rl.getRecent(10, all, 10); // k > size
    assert(n2 == 3);
    assert(all[2]->maBN == "BN01");
    std::cout << "[PASS] Test 2: Thu tu moi nhat -> cu hon & k > size\n";
}

static void testRevisitMoveToFrontNoDuplicate() {
    RecentList rl(50);
    Patient p1 = makePatient("BN01", "A", 1, makeDate(8, 0, 15, 12, 2026));
    Patient p2 = makePatient("BN02", "B", 2, makeDate(8, 5, 15, 12, 2026));
    Patient p3 = makePatient("BN03", "C", 3, makeDate(8, 10, 15, 12, 2026));

    rl.recordVisited(&p1);
    rl.recordVisited(&p2);
    rl.recordVisited(&p3);
    // Thu tu: BN03, BN02, BN01

    Patient* out[3];

    // BN01 (o cuoi) tai kham -> day len dau, khong trung
    rl.recordVisited(&p1);
    assert(rl.size() == 3);
    assert(rl.getRecent(3, out, 3) == 3);
    assert(out[0]->maBN == "BN01");
    assert(out[1]->maBN == "BN03");
    assert(out[2]->maBN == "BN02");

    // BN03 (o giua) tai kham -> day len dau
    rl.recordVisited(&p3);
    assert(rl.size() == 3);
    assert(rl.getRecent(3, out, 3) == 3);
    assert(out[0]->maBN == "BN03");
    assert(out[1]->maBN == "BN01");
    assert(out[2]->maBN == "BN02");

    // BN03 (dang o dau) tai kham lan nua -> van giu nguyen
    rl.recordVisited(&p3);
    assert(rl.size() == 3);
    assert(rl.getRecent(3, out, 3) == 3);
    assert(out[0]->maBN == "BN03");
    assert(out[1]->maBN == "BN01");
    assert(out[2]->maBN == "BN02");

    std::cout << "[PASS] Test 3: Benh nhan tai kham (cuoi/giua/dau) duoc day len dau, khong trung\n";
}

static void testCapacityEviction50To51() {
    RecentList rl(50);
    Patient* pool[51];
    for (int i = 0; i < 51; ++i) {
        std::string id = "BN" + std::to_string(i + 1);
        pool[i] = new Patient(makePatient(id, "Ten " + std::to_string(i + 1), 1, makeDate(8, (i + 1) % 60, 15, 12, 2026)));
    }

    for (int i = 0; i < 50; ++i) {
        rl.recordVisited(pool[i]);
    }
    assert(rl.size() == 50);

    // Them nguoi thu 51 -> nguoi thu 1 (BN1) phai bi loai bo khoi cuoi danh sach
    rl.recordVisited(pool[50]);
    assert(rl.size() == 50);

    Patient* all[50];
    int count = rl.getRecent(50, all, 50);
    assert(count == 50);
    assert(all[0]->maBN == "BN51");
    assert(all[49]->maBN == "BN2");

    // Kiem tra BN1 khong con trong danh sach
    for (int i = 0; i < count; ++i) {
        assert(all[i]->maBN != "BN1");
    }

    for (int i = 0; i < 51; ++i) delete pool[i];
    std::cout << "[PASS] Test 4: Du 50 nguoi, them nguoi thu 51 thi loai bo nguoi cuoi cung (BN1)\n";
}

static void testEvictedPatientCanReEnter() {
    RecentList rl(3); // Dung capacity nho de kiem tra nhanh
    Patient p1 = makePatient("BN1", "A", 1, makeDate(8, 0, 15, 12, 2026));
    Patient p2 = makePatient("BN2", "B", 1, makeDate(8, 1, 15, 12, 2026));
    Patient p3 = makePatient("BN3", "C", 1, makeDate(8, 2, 15, 12, 2026));
    Patient p4 = makePatient("BN4", "D", 1, makeDate(8, 3, 15, 12, 2026));

    rl.recordVisited(&p1);
    rl.recordVisited(&p2);
    rl.recordVisited(&p3);
    rl.recordVisited(&p4); // p1 bi day ra

    // p1 quay lai kham -> vao lai dau danh sach, p2 bi day ra
    rl.recordVisited(&p1);
    assert(rl.size() == 3);
    Patient* res[3];
    assert(rl.getRecent(3, res, 3) == 3);
    assert(res[0]->maBN == "BN1");
    assert(res[1]->maBN == "BN4");
    assert(res[2]->maBN == "BN3");

    std::cout << "[PASS] Test 5: Benh nhan tung bi day ra van co the tai kham va vao lai dau danh sach\n";
}

static void testDateLeapYearValidation() {
    assert(ConsoleMenu::isValidDate(8, 30, 29, 2, 2024) == true);   // Nam nhuan
    assert(ConsoleMenu::isValidDate(8, 30, 29, 2, 2026) == false);  // Khong phai nam nhuan
    assert(ConsoleMenu::isValidDate(8, 30, 29, 2, 2000) == true);   // Chia het 400
    assert(ConsoleMenu::isValidDate(8, 30, 29, 2, 1900) == false);  // Chia het 100 nhung khong chia het 400
    assert(ConsoleMenu::isValidDate(24, 0, 15, 12, 2026) == false);
    assert(ConsoleMenu::isValidDate(12, 60, 15, 12, 2026) == false);
    std::cout << "[PASS] Test 6: Kiem tra ngay gio & nam nhuan trong ConsoleMenu::isValidDate\n";
}

int main() {
    std::cout << "=== CHAY BO TEST TU DONG - THANH VIEN 4 (RECENT LIST) ===\n";
    testEmptyList();
    testOrderNewestFirst();
    testRevisitMoveToFrontNoDuplicate();
    testCapacityEviction50To51();
    testEvictedPatientCanReEnter();
    testDateLeapYearValidation();
    std::cout << "=== TAT CA 6/6 TEST DEU DAT (PASS) ===\n";
    return 0;
}
