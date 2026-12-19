#ifndef PRESENTATION_CONSOLE_MENU_H
#define PRESENTATION_CONSOLE_MENU_H

#include "../core/ClinicEngine.h"
#include "../core/Models.h"
#include "../persistence/CsvStorage.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>


class ConsoleMenu {
private:
    ClinicEngine& engine;
    std::string dataFilename;

    static void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    // Doc so nguyen an toan, chong nhap sai chu thay vi so va kiem tra khoang [minVal, maxVal]
    static int readInt(const std::string& prompt, int minVal, int maxVal) {
        while (true) {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line)) {
                return minVal;
            }
            std::stringstream ss(line);
            int value;
            char extra;
            if ((ss >> value) && !(ss >> extra) && value >= minVal && value <= maxVal) {
                return value;
            }
            std::cout << "LOI: Vui long nhap so nguyen hop le trong khoang ["
                      << minVal << ", " << maxVal << "]!\n";
        }
    }

    static std::string readNonEmptyString(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string s;
            if (!std::getline(std::cin, s)) return "";
            // Cat khoang trang dau/cuoi
            size_t first = s.find_first_not_of(" \t\r\n");
            if (first == std::string::npos) {
                std::cout << "LOI: Khong duoc de trong!\n";
                continue;
            }
            size_t last = s.find_last_not_of(" \t\r\n");
            return s.substr(first, last - first + 1);
        }
    }

    static std::string trangThaiToString(TrangThai t) {
        switch (t) {
            case CHO_KHAM:  return "CHO_KHAM";
            case TAM_HOAN:  return "TAM_HOAN";
            case DANG_KHAM: return "DANG_KHAM";
            case DA_KHAM:   return "DA_KHAM";
        }
        return "CHO_KHAM";
    }

    // Nhap ngay gio co kiem tra dinh dang HH:MM, DD/MM/YYYY va nam nhuan
    static Date readDate(const std::string& label) {
        std::cout << label << "\n";
        while (true) {
            std::cout << "  Nhap thoi gian (HH:MM): ";
            std::string timeLine;
            if (!std::getline(std::cin, timeLine)) return Date();

            int hour = -1, minute = -1;
            char sepTime = 0, extraTime = 0;
            std::stringstream ssTime(timeLine);
            bool timeFormatOk = static_cast<bool>(ssTime >> hour >> sepTime >> minute) &&
                                !(ssTime >> extraTime) && sepTime == ':';

            std::cout << "  Nhap ngay thang (DD/MM/YYYY): ";
            std::string dateLine;
            if (!std::getline(std::cin, dateLine)) return Date();

            int day = -1, month = -1, year = -1;
            char sep1 = 0, sep2 = 0, extraDate = 0;
            std::stringstream ssDate(dateLine);
            bool dateFormatOk = static_cast<bool>(ssDate >> day >> sep1 >> month >> sep2 >> year) &&
                                !(ssDate >> extraDate) && sep1 == '/' && sep2 == '/';

            if (timeFormatOk && dateFormatOk && isValidDate(hour, minute, day, month, year)) {
                Date d;
                d.nam = year;
                d.thang = month;
                d.ngay = day;
                d.gio = hour;
                d.phut = minute;
                return d;
            }

            std::cout << "LOI: Ngay gio khong hop le! Vui long nhap dung HH:MM (00-23:00-59) "
                      << "va DD/MM/YYYY (co kiem tra nam nhuan, nam >= 1900).\n";
        }
    }

    static void printDate(const Date& d) {
        std::cout << std::setfill('0') << std::setw(2) << d.gio << ":"
                  << std::setfill('0') << std::setw(2) << d.phut << " ngay "
                  << std::setfill('0') << std::setw(2) << d.ngay << "/"
                  << std::setfill('0') << std::setw(2) << d.thang << "/"
                  << std::setfill(' ') << d.nam;
    }

    static void printPatient(const Patient* p) {
        if (p == nullptr) return;
        std::cout << "------------------------------------------\n";
        std::cout << "Ma benh nhan    : " << p->maBN << "\n";
        std::cout << "Ho ten          : " << p->hoTen << "\n";
        std::cout << "Muc do khan cap : " << p->mucDoKhanCap << " / 5\n";
        std::cout << "Uu tien quay lai: " << (p->isPriority ? "Co" : "Khong") << "\n";
        std::cout << "Trang thai      : " << trangThaiToString(p->trangThai) << "\n";
        std::cout << "Thoi diem DK    : ";
        printDate(p->thoiDiemDangKy);
        std::cout << "\n";
    }

    void showMenuHeader() const {
        std::cout << "\n==========================================\n";
        std::cout << "   HE THONG QUAN LY PHONG KHAM (DSA)\n";
        std::cout << "==========================================\n";
        std::cout << " 1. Dang ky kham benh\n";
        std::cout << " 2. Tra cuu ho so theo ma BN\n";
        std::cout << " 3. Kiem tra tinh trang qua tai\n";
        std::cout << " 4. Goi benh nhan tiep theo (Triage)\n";
        std::cout << " 5. Hoan tat kham (Ghi nhan da kham)\n";
        std::cout << " 6. Huy luot kham\n";
        std::cout << " 7. Tam hoan benh nhan dang kham\n";
        std::cout << " 8. Tiep tuc kham (benh nhan tam hoan)\n";
        std::cout << " 9. Cap nhat muc do khan cap (1-5)\n";
        std::cout << "10. Loc lich hen theo khung gio\n";
        std::cout << "11. Xem danh sach vua duoc kham (gan day)\n";
        std::cout << "12. Hien thi toan bo ho so\n";
        std::cout << "13. Luu du lieu ra CSV\n";
        std::cout << " 0. Luu du lieu va Thoat\n";
        std::cout << "==========================================\n";
    }

    void handleRegister() {
        if (engine.isOverloaded()) {
            std::cout << "CANH BAO: Phong kham dang qua tai (" << engine.amountWaiting()
                      << "/" << engine.getMaxQueueLimit() << ")! Khong the nhan them.\n";
            return;
        }
        std::string id = readNonEmptyString("Nhap ma BN: ");
        std::string name = readNonEmptyString("Nhap ho ten: ");
        int urgency = readInt("Nhap muc do khan cap (1-5): ", 1, 5);
        Date ts = readDate("Nhap thoi diem dang ky:");

        if (engine.dangKyKham(id, name, urgency, ts)) {
            std::cout << "Dang ky kham thanh cong!\n";
        } else {
            std::cout << "That bai: Ma benh nhan da ton tai hoac du lieu khong hop le.\n";
        }
    }

    void handleLookup() const {
        std::string id = readNonEmptyString("Nhap ma BN can tra cuu: ");
        Patient* p = engine.traCuuHoSo(id);
        if (p != nullptr) {
            printPatient(p);
        } else {
            std::cout << "Khong tim thay ho so benh nhan co ma '" << id << "'.\n";
        }
    }

    void handleCheckOverload() const {
        int waiting = engine.amountWaiting();
        std::cout << "So luong benh nhan dang cho kham: " << waiting
                  << " / " << engine.getMaxQueueLimit() << "\n";
        if (engine.isOverloaded()) {
            std::cout << "CANH BAO: Phong kham dang QUA TAI!\n";
        } else {
            std::cout << "Tinh trang phong kham binh thuong.\n";
        }
    }

    void handleCallNext() {
        if (engine.getCurrentPatient() != nullptr) {
            std::cout << "CANH BAO: Benh nhan '" << engine.getCurrentPatient()->maBN
                      << "' van dang kham! Hay Hoan tat kham (5) hoac Tam hoan (7) truoc.\n";
            return;
        }
        Patient* p = engine.goiBNTiepTheo();
        if (p != nullptr) {
            std::cout << "Benh nhan duoc goi vao kham:\n";
            printPatient(p);
        } else {
            std::cout << "Hang cho hien dang rong!\n";
        }
    }

    void handleFinishExam() {
        Patient* cur = engine.getCurrentPatient();
        std::string id;
        if (cur != nullptr) {
            id = cur->maBN;
        } else {
            id = readNonEmptyString("Nhap ma BN can ghi nhan da kham: ");
        }
        if (engine.ghiNhanDaKham(id)) {
            std::cout << "Da ghi nhan benh nhan '" << id << "' hoan tat kham (da them vao danh sach vua kham).\n";
        } else {
            std::cout << "Khong the ghi nhan da kham (khong tim thay hoac trang thai khong hop le).\n";
        }
    }

    void handleCancel() {
        std::string id = readNonEmptyString("Nhap ma BN can huy luot kham: ");
        if (engine.huyLuotKham(id)) {
            std::cout << "Huy luot kham thanh cong!\n";
        } else {
            std::cout << "Khong the huy (khong tim thay hoac benh nhan khong o trang thai CHO_KHAM).\n";
        }
    }

    void handlePause() {
        if (engine.tamHoan()) {
            std::cout << "Da tam hoan benh nhan dang kham (bat co uu tien quay lai).\n";
        } else {
            std::cout << "Loi: Hien khong co benh nhan nao dang duoc kham!\n";
        }
    }

    void handleResume() {
        std::string id = readNonEmptyString("Nhap ma BN can tiep tuc kham: ");
        if (engine.tiepTucKham(id)) {
            std::cout << "Da dua benh nhan quay lai hang cho voi quyen uu tien!\n";
        } else {
            std::cout << "Khong the tiep tuc (khong tim thay hoac khong o trang thai TAM_HOAN).\n";
        }
    }

    void handleUpdateUrgency() {
        std::string id = readNonEmptyString("Nhap ma BN can cap nhat: ");
        int newLevel = readInt("Nhap muc do khan cap moi (1-5): ", 1, 5);
        if (engine.capNhatMucDoUuTien(id, newLevel)) {
            std::cout << "Cap nhat muc do khan cap thanh cong!\n";
        } else {
            std::cout << "Cap nhat that bai (khong tim thay, khong o CHO_KHAM, hoac muc moi trung muc cu).\n";
        }
    }

    void handleRangeFilter() const {
        Date fromDate = readDate("Nhap moc thoi gian BAT DAU:");
        Date toDate = readDate("Nhap moc thoi gian KET THUC:");
        if (toDate < fromDate) {
            std::cout << "LOI: Thoi gian bat dau lon hon thoi gian ket thuc!\n";
            return;
        }
        int cap = engine.getAllPatientsCount();
        if (cap == 0) {
            std::cout << "Khong co lich hen nao trong khung gio da chon.\n";
            return;
        }
        Patient** list = new Patient*[cap];
        int count = engine.findInRange(fromDate, toDate, list, cap);
        if (count == 0) {
            std::cout << "Khong co lich hen nao trong khung gio da chon.\n";
        } else {
            std::cout << "\nCo " << count << " lich hen trong khung gio:\n";
            for (int i = 0; i < count; ++i) {
                printPatient(list[i]);
            }
        }
        delete[] list;
    }

    void handleShowRecent() const {
        int total = engine.recentCount();
        if (total == 0) {
            std::cout << "Chua co benh nhan nao trong danh sach vua duoc kham.\n";
            return;
        }
        int k = readInt("Nhap so luong k benh nhan gan nhat muon xem (1-50): ", 1, 50);
        Patient* recent[50];
        int count = engine.getRecentVisited(k, recent, 50);
        std::cout << "\n=== DANH SACH " << count << " BENH NHAN VUA DUOC KHAM (MOI NHAT -> CU HON) ===\n";
        for (int i = 0; i < count; ++i) {
            std::cout << "#" << (i + 1) << ":\n";
            printPatient(recent[i]);
        }
    }

    void handleShowAll() const {
        int total = engine.getAllPatientsCount();
        if (total == 0) {
            std::cout << "He thong hien chua co ho so benh nhan nao.\n";
            return;
        }
        std::cout << "\n=== TOAN BO HO SO BENH NHAN (" << total << ") ===\n";
        for (int i = 0; i < total; ++i) {
            printPatient(engine.getPatientAt(i));
        }
    }

    bool handleSave() const {
        if (engine.getCurrentPatient() != nullptr) {
            std::cout << "CANH BAO: Van con benh nhan dang kham ("
                      << engine.getCurrentPatient()->maBN
                      << "). Hay Hoan tat kham (5) hoac Tam Hoan (7) truoc khi luu!\n";
            return false;
        }
        if (CsvStorage::saveToCSV(engine, dataFilename)) {
            std::cout << "Luu du lieu vao '" << dataFilename << "' thanh cong!\n";
            return true;
        }
        std::cout << "LOI: Khong the luu du lieu vao '" << dataFilename << "'!\n";
        return false;
    }

public:
    static bool isLeapYear(int y) {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    static bool isValidDate(int gio, int phut, int ngay, int thang, int nam) {
        if (gio < 0 || gio > 23 || phut < 0 || phut > 59) return false;
        if (nam < 1900 || thang < 1 || thang > 12) return false;
        int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (isLeapYear(nam)) daysInMonth[2] = 29;
        return ngay >= 1 && ngay <= daysInMonth[thang];
    }

    ConsoleMenu(ClinicEngine& eng, const std::string& filename = "patients.csv")
        : engine(eng), dataFilename(filename) {}

    void run() {
        std::cout << "Dang khoi tao he thong phong kham...\n";
        if (CsvStorage::loadFromCSV(engine, dataFilename)) {
            std::cout << "Khoi tao du lieu tu '" << dataFilename << "' hoan tat.\n";
        }

        while (true) {
            showMenuHeader();
            int choice = readInt("Chon chuc nang (0-13): ", 0, 13);

            switch (choice) {
                case 1:  handleRegister(); break;
                case 2:  handleLookup(); break;
                case 3:  handleCheckOverload(); break;
                case 4:  handleCallNext(); break;
                case 5:  handleFinishExam(); break;
                case 6:  handleCancel(); break;
                case 7:  handlePause(); break;
                case 8:  handleResume(); break;
                case 9:  handleUpdateUrgency(); break;
                case 10: handleRangeFilter(); break;
                case 11: handleShowRecent(); break;
                case 12: handleShowAll(); break;
                case 13: handleSave(); break;
                case 0:
                    if (handleSave()) {
                        std::cout << "Tam biet!\n";
                        return;
                    }
                    break;
                default:
                    break;
            }
        }
    }
};

#endif // PRESENTATION_CONSOLE_MENU_H
