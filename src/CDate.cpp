#include "CDate.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <cctype> // isspace

using namespace std;

// ===============================================================================
// HẰNG SỐ NỘI BỘ
// ===============================================================================

static constexpr int MONTH_MAX = 12; // Số tháng trong năm
static constexpr int DAY_MIN   =  1; // Ngày tối thiểu hợp lệ
static constexpr int MONTH_MIN =  1; // Tháng tối thiểu hợp lệ
static constexpr int YEAR_MIN  =  1; // Năm tối thiểu hợp lệ

// ===============================================================================
// HÀM HỖ TRỢ NỘI BỘ (static — không xuất ra ngoài file)
// ===============================================================================

/* Hàm: readPosInt
 * Giải thuật: 1. In prompt ra màn hình.
 *             2. Đọc toàn bộ dòng bằng getline (tránh kẹt buffer).
 *             3. Parse bằng stoi; bỏ qua khoảng trắng cuối (isspace).
 *             4. Kiểm tra val > 0; nếu không hợp lệ: thông báo, lặp lại.
 * Input     : prompt — chuỗi nhắc nhập (const char*)
 * Output    : int > 0 hợp lệ
 */
static int readPosInt(const char* prompt)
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
            int val = stoi(line, &pos);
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

/* Hàm: isLeapYear
 * Giải thuật: Năm nhuận khi chia hết 400, hoặc chia hết 4 nhưng không chia hết 100.
 * Input     : nam — năm cần kiểm tra (int)
 * Output    : bool — true nếu là năm nhuận
 */
static bool isLeapYear(int nam)
{
    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
}

/* Hàm: dayLimit
 * Giải thuật: Tra bảng số ngày tối đa theo tháng và năm nhuận.
 *             Tháng 2: 29 (nhuận) hoặc 28. Tháng 4,6,9,11: 30. Còn lại: 31.
 * Input     : thang — tháng [1,12] (int); nam — năm (int)
 * Output    : int — số ngày tối đa của tháng đó
 */
static int dayLimit(int thang, int nam)
{
    if (thang == 2)
        return isLeapYear(nam) ? 29 : 28;
    if (thang == 4 || thang == 6 || thang == 9 || thang == 11)
        return 30;
    return 31;
}

/* Hàm: isValid
 * Giải thuật: Kiểm tra tuần tự: năm >= 1, tháng [1,12], ngày [1, dayLimit].
 * Input     : ngay — int, thang — int, nam — int
 * Output    : bool — true nếu bộ (ngay, thang, nam) hợp lệ
 */
static bool isValid(int ngay, int thang, int nam)
{
    if (nam < YEAR_MIN) return false;
    if (thang < MONTH_MIN || thang > MONTH_MAX) return false;
    if (ngay < DAY_MIN || ngay > dayLimit(thang, nam)) return false;
    return true;
}

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo: CDate
 * Giải thuật: Gán qua initializer list, gọi format() để chuẩn hoá wrap-around.
 *             Constructor đánh dấu explicit để tránh chuyển đổi ngầm từ int.
 * Input     : d — ngày (int), m — tháng (int), y — năm (int, mặc định 1)
 * Output    : Không có
 */
CDate::CDate(int d, int m, int y)
    : ngay(d), thang(m), nam(y)
{
    format();
}

// ===============================================================================
// GETTER
// ===============================================================================

/* Phương thức: getNgay
 * Giải thuật: Trả về thành viên ngay.
 * Input     : Không có
 * Output    : int — ngày [1, 31]
 */
int CDate::getNgay() const { return ngay; }

/* Phương thức: getThang
 * Giải thuật: Trả về thành viên thang.
 * Input     : Không có
 * Output    : int — tháng [1, 12]
 */
int CDate::getThang() const { return thang; }

/* Phương thức: getNam
 * Giải thuật: Trả về thành viên nam.
 * Input     : Không có
 * Output    : int — năm [1, ...]
 */
int CDate::getNam() const { return nam; }

// ===============================================================================
// HELPER RIÊNG CỦA LỚP
// ===============================================================================

/* Phương thức: format
 * Giải thuật:
 *   BƯỚC 1 — Chuẩn hoá tháng → năm (O(1), dùng floor-division):
 *     Đưa thang về 0-based, chia lấy carry (floor), cộng vào nam, đổi lại 1-based.
 *   BƯỚC 2 — Cộng ngày thừa sang tháng tiếp (lặp ngắn):
 *     Khi ngay > dayLimit: trừ đi và tăng tháng, chuẩn hoá tháng nếu vượt 12.
 *   BƯỚC 3 — Bù ngày thiếu từ tháng trước (lặp ngắn):
 *     Khi ngay < 1: giảm tháng, cộng dayLimit của tháng vừa giảm vào ngay.
 *   BƯỚC 4 — Clamp năm về YEAR_MIN nếu bị âm/bằng 0.
 * Input     : Không có (thao tác trực tiếp trên ngay, thang, nam)
 * Output    : Không có
 */
void CDate::format()
{
    // ── BƯỚC 1: Chuẩn hoá tháng → năm (O(1)) ────────────────────────────────
    {
        int t0 = thang - 1; // chuyển về 0-based
        int carry = t0 / MONTH_MAX;
        if (t0 % MONTH_MAX < 0) --carry; // floor-division cho số âm
        nam   += carry;
        thang  = t0 - carry * MONTH_MAX + 1; // về lại 1-based
    }

    // ── BƯỚC 2: Cộng ngày thừa sang tháng tiếp ───────────────────────────────
    while (ngay > dayLimit(thang, nam))
    {
        ngay -= dayLimit(thang, nam);
        if (++thang > MONTH_MAX) { thang = MONTH_MIN; ++nam; }
    }

    // ── BƯỚC 3: Bù ngày thiếu từ tháng trước ─────────────────────────────────
    while (ngay < DAY_MIN)
    {
        if (--thang < MONTH_MIN) { thang = MONTH_MAX; --nam; }
        ngay += dayLimit(thang, nam);
    }

    // ── BƯỚC 4: Clamp năm về YEAR_MIN ────────────────────────────────────────
    if (nam < YEAR_MIN) { ngay = DAY_MIN; thang = MONTH_MIN; nam = YEAR_MIN; }
}

/* Phương thức: toJulianDay
 * Giải thuật: Công thức Richards — chính xác cho lịch Gregorian từ năm 1.
 *   a = (14 - thang) / 12
 *   y = nam + 4800 - a
 *   m = thang + 12*a - 3
 *   JDN = ngay + (153*m+2)/5 + 365*y + y/4 - y/100 + y/400 - 32045
 * Input     : Không có
 * Output    : long long — Julian Day Number tương ứng
 */
long long CDate::toJulianDay() const
{
    int a = (14 - thang) / 12;
    int y = nam + 4800 - a;
    int m = thang + 12 * a - 3;
    return static_cast<long long>(ngay) + (153 * m + 2) / 5 + 365LL * y + y / 4 - y / 100 + y / 400 - 32045;
}

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Hàm bạn: operator>>
 * Giải thuật: 1. Đọc ngày, tháng, năm qua readPosInt.
 *             2. Kiểm tra isValid; nếu không hợp lệ: thông báo, lặp lại.
 *             Ghi chú: readPosInt dùng cin trực tiếp; tham số in
 *             được giữ để đúng signature chuẩn C++ của operator>>.
 * Input     : in   — luồng nhập (istream&)
 *             date — ngày cần gán (CDate&)
 * Output    : istream& để hỗ trợ chuỗi nhập
 */
istream& operator>>(istream& in, CDate& date)
{
    while (true)
    {
        int d = readPosInt("  Nhap ngay  (1-31)  : ");
        int m = readPosInt("  Nhap thang (1-12)  : ");
        int y = readPosInt("  Nhap nam           : ");

        if (isValid(d, m, y))
        {
            date = CDate(d, m, y);
            break;
        }
        cout << "  [!] Ngay khong hop le. Vui long nhap lai.\n\n";
    }
    return in;
}

/* Hàm bạn: operator<<
 * Giải thuật: In dạng DD/MM/YYYY, đệm '0' cho ngày/tháng < 10,
 *             đệm '0' cho năm để luôn có ít nhất 4 chữ số.
 * Input     : out  — luồng xuất (ostream&)
 *             date — ngày cần in (const CDate&)
 * Output    : ostream& để hỗ trợ chuỗi xuất
 */
ostream& operator<<(ostream& out, const CDate& date)
{
    if (date.ngay < 10) out << '0';
    out << date.ngay << '/';

    if (date.thang < 10) out << '0';
    out << date.thang << '/';

    if      (date.nam <   10) out << "000";
    else if (date.nam <  100) out << "00";
    else if (date.nam < 1000) out << '0';
    out << date.nam;
    return out;
}

// ===============================================================================
// TOÁN TỬ SỐ HỌC
// ===============================================================================

/* Phương thức: operator+ (CDate + d ngày)
 * Giải thuật: Tạo CDate mới với ngay + d; constructor tự format().
 * Input     : d — số ngày cộng thêm (int, có thể âm)
 * Output    : CDate mới đã chuẩn hoá
 */
CDate CDate::operator+(int d) const
{
    return CDate(ngay + d, thang, nam);
}

/* Phương thức: operator- (CDate - d ngày)
 * Giải thuật: Tạo CDate mới với ngay - d; constructor tự format().
 * Input     : d — số ngày trừ đi (int, có thể âm)
 * Output    : CDate mới đã chuẩn hoá
 */
CDate CDate::operator-(int d) const
{
    return CDate(ngay - d, thang, nam);
}

/* Phương thức: operator- (CDate - CDate)
 * Giải thuật: Hiệu Julian Day Number của hai ngày → số ngày chênh lệch.
 * Input     : b — ngày trừ (const CDate&)
 * Output    : long long — số ngày (*this - b), âm nếu *this sớm hơn b
 */
long long CDate::operator-(const CDate& b) const
{
    return toJulianDay() - b.toJulianDay();
}

/* Hàm bạn: operator+ (d + CDate)
 * Giải thuật: Uỷ quyền cho date.operator+(d).
 * Input     : d — số ngày (int); date — ngày gốc (const CDate&)
 * Output    : CDate mới đã chuẩn hoá
 */
CDate operator+(int d, const CDate& date) { return date + d; }

/* Phương thức: operator++ (prefix)
 * Giải thuật: Tăng ngay lên 1, gọi format(), trả về *this.
 * Input     : Không có
 * Output    : CDate& — tham chiếu đến đối tượng sau khi tăng
 */
CDate& CDate::operator++()
{
    ++ngay;
    format();
    return *this;
}

/* Phương thức: operator-- (prefix)
 * Giải thuật: Giảm ngay xuống 1, gọi format(), trả về *this.
 * Input     : Không có
 * Output    : CDate& — tham chiếu đến đối tượng sau khi giảm
 */
CDate& CDate::operator--()
{
    --ngay;
    format();
    return *this;
}

/* Phương thức: operator++ (postfix)
 * Giải thuật: Lưu bản sao, gọi prefix ++, trả về bản sao cũ.
 * Input     : int — tham số giả phân biệt postfix
 * Output    : CDate — bản sao trước khi tăng
 */
CDate CDate::operator++(int)
{
    CDate tmp = *this;
    ++(*this);
    return tmp;
}

/* Phương thức: operator-- (postfix)
 * Giải thuật: Lưu bản sao, gọi prefix --, trả về bản sao cũ.
 * Input     : int — tham số giả phân biệt postfix
 * Output    : CDate — bản sao trước khi giảm
 */
CDate CDate::operator--(int)
{
    CDate tmp = *this;
    --(*this);
    return tmp;
}

// ===============================================================================
// TOÁN TỬ SO SÁNH
// ===============================================================================

/* Phương thức: operator==
 * Giải thuật: So sánh Julian Day Number (bao hàm cả ngay, thang, nam).
 * Input     : b — ngày so sánh (const CDate&)
 * Output    : bool — true nếu hai ngày giống nhau hoàn toàn
 */
bool CDate::operator==(const CDate& b) const
{
    return toJulianDay() == b.toJulianDay();
}

/* Phương thức: operator<
 * Giải thuật: So sánh Julian Day Number.
 * Input     : b — ngày so sánh (const CDate&)
 * Output    : bool — true nếu *this sớm hơn b
 */
bool CDate::operator<(const CDate& b) const
{
    return toJulianDay() < b.toJulianDay();
}

/* Phương thức: operator>
 * Giải thuật: Uỷ quyền cho b.operator<(*this).
 * Input     : b — ngày so sánh (const CDate&)
 * Output    : bool — true nếu *this muộn hơn b
 */
bool CDate::operator>(const CDate& b)  const { return b < *this;     }

/* Phương thức: operator<=
 * Giải thuật: Phủ định của operator>.
 * Input     : b — ngày so sánh (const CDate&)
 * Output    : bool — true nếu *this <= b
 */
bool CDate::operator<=(const CDate& b) const { return !(b < *this);  }

/* Phương thức: operator>=
 * Giải thuật: Phủ định của operator<.
 * Input     : b — ngày so sánh (const CDate&)
 * Output    : bool — true nếu *this >= b
 */
bool CDate::operator>=(const CDate& b) const { return !(*this < b);  }

/* Phương thức: operator!=
 * Giải thuật: Phủ định của operator==.
 * Input     : b — ngày so sánh (const CDate&)
 * Output    : bool — true nếu hai ngày khác nhau
 */
bool CDate::operator!=(const CDate& b) const { return !(*this == b); }
