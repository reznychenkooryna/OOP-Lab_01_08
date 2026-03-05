//#include "pch.h"
#include "Goods.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>

// --- Реалізація вкладеного класу Date ---

bool Goods::Date::isValid(unsigned int y, unsigned int m, unsigned int d) const {
    return (m >= 1 && m <= 12 && d >= 1 && d <= daysInMonth(y, m));
}

unsigned int Goods::Date::daysInMonth(unsigned int y, unsigned int m) const {
    static const unsigned int days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m == 2 && isLeap(y)) return 29;
    return (m >= 1 && m <= 12) ? days[m - 1] : 0;
}

bool Goods::Date::isLeap(unsigned int y) const {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

bool Goods::Date::Init(unsigned int y, unsigned int m, unsigned int d) {
    if (isValid(y, m, d)) {
        year = y; month = m; day = d;
        return true;
    }
    return false;
}

bool Goods::Date::Init(const std::string& s) {
    std::stringstream ss(s);
    unsigned int y, m, d;
    char dot1, dot2;
    if (ss >> y >> dot1 >> m >> dot2 >> d && dot1 == '.' && dot2 == '.')
        return Init(y, m, d);
    return false;
}

bool Goods::Date::Init(const Date& other) {
    year = other.year; month = other.month; day = other.day;
    return true;
}

void Goods::Date::addDays(int days) {
    for (int i = 0; i < days; ++i) {
        day++;
        if (day > daysInMonth(year, month)) {
            day = 1; month++;
            if (month > 12) { month = 1; year++; }
        }
    }
}

void Goods::Date::subtractDays(int days) {
    for (int i = 0; i < days; ++i) {
        if (day == 1) {
            if (month == 1) { month = 12; year--; }
            else month--;
            day = daysInMonth(year, month);
        }
        else day--;
    }
}

int Goods::Date::daysBetween(const Date& d1, const Date& d2) {
    auto toDays = [](const Date& d) {
        long total = d.day;
        for (unsigned int y = 1; y < d.year; ++y)
            total += ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) ? 366 : 365;
        for (unsigned int m = 1; m < d.month; ++m) {
            static const unsigned int ds[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
            total += ds[m - 1];
            if (m == 2 && ((d.year % 4 == 0 && d.year % 100 != 0) || (d.year % 400 == 0))) total++;
        }
        return total;
        };
    return static_cast<int>(std::abs(toDays(d1) - toDays(d2)));
}

int Goods::Date::compare(const Date& other) const {
    if (year != other.year) return year > other.year ? 1 : -1;
    if (month != other.month) return month > other.month ? 1 : -1;
    if (day != other.day) return day > other.day ? 1 : -1;
    return 0;
}

void Goods::Date::Read() {
    std::string s;
    do {
        std::cout << "Введіть дату (рррр.мм.дд): "; std::cin >> s;
    } while (!Init(s));
}

std::string Goods::Date::toString() const {
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(4) << year << "."
        << std::setw(2) << month << "." << std::setw(2) << day;
    return ss.str();
}

void Goods::Date::Display() const { std::cout << toString(); }

// --- Реалізація класу Goods ---

Goods::Goods() : name(""), price(0.0), quantity(0), invoice("") {}

bool Goods::Init(std::string n, Date d, double p, int q, std::string inv) {
    if (p < 0 || q < 0 || n.empty()) return false; // Контроль коректності
    name = n; arrivalDate = d; price = p; quantity = q; invoice = inv;
    return true;
}

void Goods::changePrice(double newPrice) { if (newPrice >= 0) price = newPrice; } //

void Goods::changeQuantity(int delta) { if (quantity + delta >= 0) quantity += delta; } //

double Goods::calculateTotalValue() const { return price * quantity; } //

std::string Goods::toString() const {
    return std::to_string(calculateTotalValue()); // Повертає вартість
}

int Goods::getStorageDuration(const Date& currentDate) const {
    return Date::daysBetween(arrivalDate, currentDate); //
}

void Goods::Read() {
    std::string n, inv; double p; int q; Date d;
    std::cout << "Назва: "; std::cin >> n;
    d.Read();
    std::cout << "Ціна: "; std::cin >> p;
    std::cout << "Кількість: "; std::cin >> q;
    std::cout << "Накладна: "; std::cin >> inv;
    if (!Init(n, d, p, q, inv)) std::cout << "Помилка даних!\n";
}

void Goods::Display() const {
    std::cout << "\nТовар: " << name << " | Накладна: " << invoice;
    std::cout << "\nДата надходження: " << arrivalDate.toString();
    std::cout << "\nВартість: " << toString() << " грн" << std::endl;
}