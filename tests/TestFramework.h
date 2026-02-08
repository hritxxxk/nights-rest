#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <iostream>
#include <string>

// Simple test framework
class TestFramework {
public:
    static int totalTests;
    static int passedTests;
    
    static void assertTrue(bool condition, const std::string& testName) {
        totalTests++;
        if (condition) {
            passedTests++;
            std::cout << "[PASS] " << testName << std::endl;
        } else {
            std::cout << "[FAIL] " << testName << std::endl;
        }
    }
    
    static void assertEquals(float expected, float actual, const std::string& testName) {
        totalTests++;
        const float epsilon = 0.001f;
        if (abs(expected - actual) < epsilon) {
            passedTests++;
            std::cout << "[PASS] " << testName << std::endl;
        } else {
            std::cout << "[FAIL] " << testName 
                      << " - Expected: " << expected 
                      << ", Actual: " << actual << std::endl;
        }
    }
    
    static void runTest(void (*testFunction)(), const std::string& testName) {
        std::cout << "\nRunning test: " << testName << std::endl;
        testFunction();
    }
    
    static void printSummary() {
        std::cout << "\n--- Test Summary ---" << std::endl;
        std::cout << "Total tests: " << totalTests << std::endl;
        std::cout << "Passed: " << passedTests << std::endl;
        std::cout << "Failed: " << (totalTests - passedTests) << std::endl;
        std::cout << "Success rate: " << (passedTests * 100.0 / totalTests) << "%" << std::endl;
    }
};

int TestFramework::totalTests = 0;
int TestFramework::passedTests = 0;

#endif // TEST_FRAMEWORK_H