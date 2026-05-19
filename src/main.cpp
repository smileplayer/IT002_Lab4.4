#include <iostream>
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <cctype>
#include "CDate.h"

using namespace std;

/* Hàm: readDouble
 * Giải thuật: 1. In prompt ra màn hình.
 *             2. Đọc toàn bộ dòng bằng getline (tránh kẹt buffer).
 *             3. Parse bằng stod; bỏ qua khoảng trắng cuối (isspace).
 *             4. Kiểm tra val > 0; nếu không hợp lệ: thông báo, lặp lại.
 * Input     : prompt — chuỗi nhắc nhập (const char*)
 * Output    : double hợp lệ
 */
static double readDouble(const char* prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            throw runtime_error("Loi doc du lieu (EOF).");
        try
        {
            size_t pos = 0;
            double val = stod(line, &pos);
            // Bỏ qua mọi ký tự trắng cuối dòng (\t, \r, space)
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                ++pos;
            if (pos == line.size() && !line.empty() && val > 0)
                return val;
        }
        catch (...) {}

        cout << "  [!] Vui long nhap so thuc.\n";
    }
}

/* Hàm: readPosLL
 * Giải thuật: Giống readPosInt
 * Input     : prompt — chuỗi nhắc nhập (const char*)
 * Output    : long long > 0 hợp lệ
 */
static long long readPosLL(const char* prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            throw runtime_error("Loi doc du lieu (EOF).");
        try
        {
            size_t pos = 0;
            long long val = stoll(line, &pos);
            // Bỏ qua mọi ký tự trắng cuối dòng (\t, \r, space)
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                ++pos;
            if (pos == line.size() && val > 0)
                return val;
        }
        catch (...) {}

        cout << "  [!] Vui long nhap so nguyen duong.\n";
    }
}


int main()
{
    // ── Tính lãi suất ngân hàng ────────────────────────────────────────────────────
    long long money;
    double laiSuat;
    CDate gui, rut;

    try
    {
        money = readPosLL("Nhap so tien gui (don vi dong): ");
        laiSuat =  readDouble("Nhap lai suat nam (thap phan > 0): ");
        while (true)
        {
            cout << "Nhap ngay gui:\n";
            cin >> gui;
            cout << "Nhap ngay rut:\n";
            cin >> rut;
            if (rut > gui) break;
            cout << "\n [!] Ngay rut phai lon hon ngay gui.\n";
        }

    }
    catch (const runtime_error& e)
    {
        cout << "\n  [!] " << e.what() << endl;
        return 1;
    }

    long long hieuSo = rut - gui;
    double interest = money * laiSuat * static_cast<double>(hieuSo) / 365.0;

    cout << "\n=== TINH LAI SUAT NGAN HANG ===\n"
         << " So tien gui: " << money  << " dong"<< endl
         << " Lai suat 1 nam: " << laiSuat << endl
         << " Ngay gui: " << gui << endl
         << " Ngay rut: " << rut << endl
         << " So ngay gui trong ngan hang: " << hieuSo << " ngay"<< endl
         << " So tien lai nhan duoc: " <<  fixed << setprecision(4) << interest << endl
         << " Tong tien nhan duoc: " << fixed << setprecision(4) << interest + double(money);

}
