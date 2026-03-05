#ifndef GOODS_H
#define GOODS_H

#include <string>

class Goods {
public:
    // Вкладений клас Date
    class Date {
    private:
        unsigned int year, month, day;
        bool isValid(unsigned int y, unsigned int m, unsigned int d) const;
        unsigned int daysInMonth(unsigned int y, unsigned int m) const;

    public:
        Date() : year(2000), month(1), day(1) {} // Конструктор ініціалізації

        // Три функції ініціалізації за умовою варіанту 18
        bool Init(unsigned int y, unsigned int m, unsigned int d); // Числами
        bool Init(const std::string& dateStr);                     // Рядком
        bool Init(const Date& other);                             // Датою

        void Read();
        void Display() const;
        std::string toString() const;

        // Гетери (отримання окремих частин)
        unsigned int getYear() const { return year; }
        unsigned int getMonth() const { return month; }
        unsigned int getDay() const { return day; }

        // Обов'язкові операції
        bool isLeap(unsigned int y) const;
        bool isLeap() const { return isLeap(year); }
        void addDays(int days);
        void subtractDays(int days);
        static int daysBetween(const Date& d1, const Date& d2);
        int compare(const Date& other) const;
    };

private:
    std::string name;
    Date arrivalDate; // Об'єкт вкладеного класу
    double price;
    int quantity;
    std::string invoice;

public:
    Goods();

    // Обов'язкові методи за загальною умовою ЛР 1.7
    bool Init(std::string n, Date d, double p, int q, std::string inv);
    void Read();
    void Display() const;
    std::string toString() const; // Повертає вартість товару (Варіант 18)

    // Методи доступу з контролем коректності
    void setName(std::string n) { if (!n.empty()) name = n; }
    void setPrice(double p) { if (p >= 0) price = p; }
    void setQuantity(int q) { if (q >= 0) quantity = q; }

    // Специфічні методи варіанту 18
    void changePrice(double newPrice);
    void changeQuantity(int delta);
    double calculateTotalValue() const;
    int getStorageDuration(const Date& currentDate) const;
};

#endif