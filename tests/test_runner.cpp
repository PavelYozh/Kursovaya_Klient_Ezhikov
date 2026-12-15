/**
 * @file test_runner.cpp
 * @brief Точка входа модульных тестов с подробным выводом результатов
 * @author Ежиков П.Д.
 * @date 2026
 */

#include <UnitTest++/UnitTest++.h>
#include <UnitTest++/TestReporter.h>
#include <UnitTest++/TestDetails.h>
#include <iostream>
#include <iomanip>

/**
 * @brief Подробный репортёр результатов тестирования
 * @details Выводит каждый тест с результатом [PASS]/[FAIL],
 *          а в конце — итоговую сводку с общим числом тестов.
 */
class DetailedReporter : public UnitTest::TestReporter {
private:
    int totalTests   = 0;   ///< Общее число тестов
    int passedTests  = 0;   ///< Число пройденных тестов
    int failedTests  = 0;   ///< Число проваленных тестов
    bool currentFailed = false; ///< Флаг: текущий тест провален

    /// Вызывается перед началом каждого теста
    void ReportTestStart(const UnitTest::TestDetails& /*test*/) override {
        currentFailed = false;
        totalTests++;
    }

    /// Вызывается при каждой неудачной проверке (может быть несколько на тест)
    void ReportFailure(const UnitTest::TestDetails& test, const char* message) override {
        currentFailed = true;
        std::cout << "  [FAIL] " << test.suiteName << "::" << test.testName
                  << "\n         Причина: " << message << std::endl;
    }

    /// Вызывается после завершения каждого теста
    void ReportTestFinish(const UnitTest::TestDetails& test, float secondsElapsed) override {
        const std::string name = std::string(test.suiteName) + "::" + test.testName;
        if (currentFailed) {
            failedTests++;
            std::cout << "[FAIL] " << std::left << std::setw(45) << name << std::endl;
        } else {
            passedTests++;
            std::cout << "[PASS] " << std::left << std::setw(45) << name
                      << " (" << std::fixed << std::setprecision(1)
                      << (secondsElapsed * 1000.0f) << " мс)" << std::endl;
        }
    }

    /// Вызывается в конце всех тестов — выводит итоговую сводку
    void ReportSummary(int totalTestCount, int failedTestCount,
                       int failureCount, float secondsElapsed) override {
        std::cout << "\n==========================================" << std::endl;
        std::cout << "  ИТОГИ МОДУЛЬНОГО ТЕСТИРОВАНИЯ" << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << "  Всего тестов:       " << totalTestCount << std::endl;
        std::cout << "  Пройдено успешно:   " << (totalTestCount - failedTestCount) << std::endl;
        std::cout << "  Провалено:          " << failedTestCount << std::endl;
        std::cout << "  Замечаний (ошибок): " << failureCount << std::endl;
        std::cout << "  Время выполнения:   " << std::fixed << std::setprecision(3)
                  << secondsElapsed << " сек" << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << (failedTestCount == 0
                      ? "  РЕЗУЛЬТАТ: ВСЕ ТЕСТЫ ПРОЙДЕНЫ"
                      : "  РЕЗУЛЬТАТ: ЕСТЬ ПРОВАЛЕННЫЕ ТЕСТЫ") << std::endl;
        std::cout << "==========================================" << std::endl;
    }
};

/**
 * @brief Главная функция запуска тестов
 */
int main() {
    DetailedReporter reporter;
    UnitTest::TestRunner runner(reporter);
    return runner.RunTestsIf(UnitTest::Test::GetTestList(),
                             nullptr,
                             [](const UnitTest::Test*) { return true; },
                             0);
}
