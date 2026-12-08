#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

enum class GapSequence {
    Shell = 1,
    Hibbard = 2,
    Knuth = 3
};

std::vector<int> makeGaps(int size, GapSequence sequence) {
    std::vector<int> gaps;

    if (sequence == GapSequence::Shell) {
        for (int gap = size / 2; gap > 0; gap /= 2) {
            gaps.push_back(gap);
        }
    } else if (sequence == GapSequence::Hibbard) {
        for (long long gap = 1; gap < size; gap = 2 * gap + 1) {
            gaps.push_back(static_cast<int>(gap));
        }
        std::reverse(gaps.begin(), gaps.end());
    } else {
        for (long long gap = 1; gap < size; gap = 3 * gap + 1) {
            gaps.push_back(static_cast<int>(gap));
        }
        std::reverse(gaps.begin(), gaps.end());
    }

    return gaps;
}

void shellSort(std::vector<int>& array, GapSequence sequence) {
    const std::vector<int> gaps = makeGaps(static_cast<int>(array.size()), sequence);

    for (int gap : gaps) {
        for (int i = gap; i < static_cast<int>(array.size()); ++i) {
            const int current = array[i];
            int j = i;

            while (j >= gap && array[j - gap] > current) {
                array[j] = array[j - gap];
                j -= gap;
            }
            array[j] = current;
        }
    }
}

bool isSorted(const std::vector<int>& array) {
    for (size_t i = 1; i < array.size(); ++i) {
        if (array[i - 1] > array[i]) {
            return false;
        }
    }
    return true;
}

namespace fs = std::filesystem;

struct TestDescription {
    int size;
    int minimum;
    int maximum;
};

const std::array<TestDescription, 9> TESTS = {{
    {10000, -10, 10},
    {10000, -1000, 1000},
    {10000, -100000, 100000},
    {100000, -10, 10},
    {100000, -1000, 1000},
    {100000, -100000, 100000},
    {1000000, -10, 10},
    {1000000, -1000, 1000},
    {1000000, -100000, 100000}
}};

std::string testFileName(const TestDescription& test) {
    return "array_" + std::to_string(test.size) + "_" +
           std::to_string(test.minimum) + "_" +
           std::to_string(test.maximum) + ".txt";
}

bool generateTestFiles() {
    std::error_code error;
    fs::create_directories("test_data", error);
    if (error) {
        std::cout << "Cannot create test_data: " << error.message() << '\n';
        return false;
    }

    std::mt19937 generator(std::random_device{}());

    for (const TestDescription& test : TESTS) {
        std::uniform_int_distribution<int> distribution(test.minimum, test.maximum);
        std::vector<int> array(test.size);
        for (int& value : array) {
            value = distribution(generator);
        }

        const fs::path fileName = fs::path("test_data") / testFileName(test);
        std::ofstream file(fileName);
        if (!file) {
            std::cout << "Cannot write " << fileName << '\n';
            return false;
        }
        file << array.size() << '\n';
        for (int value : array) {
            file << value << ' ';
        }
        if (!file) {
            std::cout << "Cannot write " << fileName << '\n';
            return false;
        }
        std::cout << "Created " << fileName << '\n';
    }
    return true;
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        if (argc == 2 && std::string(argv[1]) == "--generate") {
            return generateTestFiles() ? 0 : 1;
        }
        std::cout << "Usage: program [--generate]\n";
        return 1;
    }

    int n;
    int choice;
    std::cout << "Number of elements: ";
    std::cin >> n;

    if (n < 0) {
        std::cout << "Array size cannot be a negative number.\n";
        return 1;
    }

    std::vector<int> array(n);
    std::cout << "Type " << n << " whole numbers:\n";
    for (int& value : array) {
        std::cin >> value;
    }

    std::cout << "Choose sequence of intervals:\n"
              << "1 - Shell (n / 2, n / 4, ...)\n"
              << "2 - Hibbard (2^k - 1)\n"
              << "3 - Knuth ((3^k - 1) / 2)\n"
              << "Your choice: ";
    std::cin >> choice;

    if (choice < 1 || choice > 3) {
        std::cout << "There is no such sequence.\n";
        return 1;
    }

    shellSort(array, static_cast<GapSequence>(choice));

    std::cout << "Sorted array: ";
    for (int value : array) {
        std::cout << value << ' ';
    }
    std::cout << "\nTesting if array is sorted: "
              << (isSorted(array) ? "Array is sorted." : "ERROR") << '\n';
}
