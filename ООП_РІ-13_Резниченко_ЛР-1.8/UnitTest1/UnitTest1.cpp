#include "pch.h"
#include "CppUnitTest.h"
#include "../ООП_РІ-13_Резниченко_ЛР-1.8/Goods.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			// Arrange: підготовка даних
			Goods item;
			Goods::Date date;
			date.Init(2024, 3, 5);

			// Назва, дата, ціна (10.5), кількість (2), накладна
			item.Init("Тест", date, 10.5, 2, "№123");

			// Act: дія, яку ми тестуємо
			// Згідно з Варіантом 18, toString має повертати вартість товару
			std::string result = item.toString();

			// Assert: перевірка результату
			// Очікуємо 10.5 * 2 = 21.000000 (точність залежить від реалізації std::to_string)
			// Використовуємо Assert::IsTrue або Assert::AreEqual
			Assert::AreEqual(std::string("21.000000"), result);
		}
	};
}
