#ifndef CDATE_H
#define CDATE_H

#include <iosfwd> // Forward-declare stream, không kéo toàn bộ <iostream>


class CDate
{
private:
    int ngay;  // Ngày  [1, 28/29/30/31] tuỳ tháng
    int thang; // Tháng [1, 12]
    int nam;   // Năm   [1, ...]

    void      format();          // Chuẩn hoá wrap-around — chỉ dùng nội bộ
    long long toJulianDay() const; // Đổi sang Julian Day Number — chỉ dùng nội bộ

public:
    // === THIẾT LẬP ============================================================

    explicit CDate(int d = 1, int m = 1, int y = 1); // Khởi tạo, tự chuẩn hoá nếu vượt miền

    // === GETTER ===============================================================

    int getNgay()  const; // Trả về ngày  [1, 31]
    int getThang() const; // Trả về tháng [1, 12]
    int getNam()   const; // Trả về năm   [1, ...]

    // === NHẬP / XUẤT ==========================================================

    friend std::istream& operator>>(std::istream& in, CDate& date);        // Nhập DD MM YYYY, lặp đến khi hợp lệ
    friend std::ostream& operator<<(std::ostream& out, const CDate& date); // Xuất dạng DD/MM/YYYY

    // === TOÁN TỬ SỐ HỌC =======================================================

    CDate operator+(int d) const; // Cộng d ngày, trả về đối tượng mới
    CDate operator-(int d) const; // Trừ  d ngày, trả về đối tượng mới
    long long operator-(const CDate& b) const; // Số ngày chênh lệch (this - b), có dấu

    CDate& operator++(); // Prefix  ++: cộng 1 ngày, trả về *this
    CDate& operator--(); // Prefix  --: trừ  1 ngày, trả về *this
    CDate  operator++(int); // Postfix ++: trả về bản sao trước khi cộng
    CDate  operator--(int); // Postfix --: trả về bản sao trước khi trừ

    friend CDate operator+(int d, const CDate& date); // Hỗ trợ d + date

    // === TOÁN TỬ SO SÁNH ======================================================

    bool operator==(const CDate& b) const; // Cùng ngày/tháng/năm
    bool operator<(const CDate& b) const; // Sớm hơn (dùng Julian Day)
    bool operator>(const CDate& b) const; // Muộn hơn
    bool operator<=(const CDate& b) const; // Sớm hơn hoặc bằng
    bool operator>=(const CDate& b) const; // Muộn hơn hoặc bằng
    bool operator!=(const CDate& b) const; // Khác nhau
};

#endif // CDATE_H
