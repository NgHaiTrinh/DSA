
#include "../core/Models.h"
#include "../persistence/CsvStorage.h"
#include <iostream>
#include <vector>
#include <random>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

vector<Patient> generatePatients(int n) {
    vector<Patient> patients;
    mt19937 rng(random_device{}());
    uniform_int_distribution<int> khan_cap(1, 5);
    uniform_int_distribution<int> ngay(1, 28);
    uniform_int_distribution<int> thang(1, 12);
    uniform_int_distribution<int> gio(7, 19);
    uniform_int_distribution<int> phut(0, 59);
    uniform_int_distribution<int> trang_thai(0, 3);
    uniform_int_distribution<int> uu_tien(0, 1);
    string ho[] = { "Nguyen","Tran","Le","Pham","Hoang","Vo","Dang","Bui" };
    string ten[] = { "An","Binh","Cuong","Dung","Giang","Hanh","Khanh","Linh","Minh","Nam" };
    for (int i = 1;i <= n;i++) {
        Patient p;
        stringstream ma;
        ma << "BN" << setw(6) << setfill('0') << i;
        p.maBN = ma.str();
        p.hoTen = ho[rng() % 8] + " " + ten[rng() % 10];
        p.mucDoKhanCap = khan_cap(rng);
        p.thoiDiemDangKy.nam = 2026;
        p.thoiDiemDangKy.thang = thang(rng);
        p.thoiDiemDangKy.ngay = ngay(rng);
        p.thoiDiemDangKy.gio = gio(rng);
        p.thoiDiemDangKy.phut = phut(rng);
        p.trangThai = static_cast<TrangThai>(trang_thai(rng));
        p.isPriority = uu_tien(rng);
        p.heapIndex = -1;
        patients.push_back(p);
    }
    return patients;
}

int main() {
    vector<Patient> patients10k = generatePatients(10000);
    vector<Patient> patients100k = generatePatients(100000);
    CsvStorage::saveToCSV("patients_10k.csv", patients10k);
    CsvStorage::saveToCSV("patients_100k.csv", patients100k);
    cout << "Da tao xong 2 bo du lieu!\n";
    return 0;
}
