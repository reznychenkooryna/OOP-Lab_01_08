//#include "pch.h"
#include "Goods.h"
#include <iostream>
#include <vector>

int main() {
    setlocale(LC_ALL, "Ukrainian");

    // 1. Створення об'єкта через Init
    Goods g1;
    Goods::Date d1;
    d1.Init(2023, 10, 1); // Ініціалізація числами
    g1.Init("Монітор", d1, 5000.0, 10, "INV-001");
    std::cout << "--- Об'єкт 1 (Init) ---";
    g1.Display();

    // 2. Демонстрація операцій з датою
    Goods::Date current;
    current.Init("2024.03.05"); // Ініціалізація рядком
    std::cout << "\nПоточна дата: " << current.toString();
    std::cout << "\nТермін зберігання: " << g1.getStorageDuration(current) << " днів";
    std::cout << "\nЧи рік " << current.getYear() << " високосний? " << (current.isLeap() ? "Так" : "Ні") << "\n";

    // 3. Масив об'єктів
    std::cout << "\n--- Робота з масивом товарів --- \n";
    const int SIZE = 2;
    Goods storage[SIZE];
    for (int i = 0; i < SIZE; i++) {
        std::cout << "Заповнення товару #" << i + 1 << ":\n";
        storage[i].Read();
    }

    std::cout << "\nРезультати складу:";
    for (int i = 0; i < SIZE; i++) storage[i].Display();

    return 0;
}