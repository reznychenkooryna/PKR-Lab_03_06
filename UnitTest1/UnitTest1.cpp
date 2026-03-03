#include "pch.h"
#include "CppUnitTest.h"
#include "../ПКР РІ-13 Резниченко ЛР-3.6/ПКР РІ-13 Резниченко ЛР-3.6.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        TEST_METHOD(TestFindWordsByLength)
        {
            // 1. Підготовка (Arrange)
            Queue testQueue;
            testQueue.head = nullptr;
            testQueue.tail = nullptr;

            // Додаємо слова: "cat" (3), "house" (5), "dog" (3)
            enqueue(testQueue, "cat");
            enqueue(testQueue, "house");
            enqueue(testQueue, "dog");

            // 2. Дія (Act)
            // Шукаємо слова довжиною 3
            Queue result = findWordsByLength(testQueue, 3);

            // 3. Перевірка (Assert)
            // Маємо отримати 2 слова: "cat" та "dog"
            Assert::AreEqual(2, countElements(result));

            // Перевіряємо конкретні значення
            Assert::AreEqual(std::string("cat"), result.head->word);
            Assert::AreEqual(std::string("dog"), result.head->next->word);

            // Очищення пам'яті
            destroyQueue(testQueue);
            destroyQueue(result);
        }
	};
}
