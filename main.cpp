#include <algorithm>
#include <array>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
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

const std::array<GapSequence, 3> SEQUENCES = {
    GapSequence::Shell, GapSequence::Hibbard, GapSequence::Knuth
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

const char* sequenceName(GapSequence sequence) {
    switch (sequence) {
        case GapSequence::Shell: return "Shell";
        case GapSequence::Hibbard: return "Hibbard";
        case GapSequence::Knuth: return "Knuth";
    }
    return "Unknown";
}

bool readArray(const TestDescription& test, std::vector<int>& array) {
    std::ifstream file(fs::path("test_data") / testFileName(test));
    size_t size;
    if (!(file >> size) || size != static_cast<size_t>(test.size)) {
        return false;
    }

    array.resize(size);
    for (int& value : array) {
        if (!(file >> value) || value < test.minimum || value > test.maximum) {
            return false;
        }
    }
    return true;
}

double averageSortTime(const std::vector<int>& source, GapSequence sequence) {
    double totalMilliseconds = 0.0;

    for (int run = 0; run < 3; ++run) {
        std::vector<int> array = source;
        const auto start = std::chrono::steady_clock::now();
        shellSort(array, sequence);
        const auto finish = std::chrono::steady_clock::now();

        if (!isSorted(array)) {
            return -1.0;
        }
        totalMilliseconds +=
            std::chrono::duration<double, std::milli>(finish - start).count();
    }

    return totalMilliseconds / 3;
}

bool runBenchmark() {
    std::ofstream report("benchmark_report.md");
    if (!report) {
        std::cout << "Cannot create benchmark_report.md\n";
        return false;
    }

    report << "# Shell sort benchmark\n\n"
           << "Each value is the average of three runs in milliseconds.\n\n"
           << "| Size | Range | Sequence | Average time, ms |\n"
           << "|---:|:---:|:---|---:|\n";
    report << std::fixed << std::setprecision(3);
    std::cout << std::fixed << std::setprecision(3);

    for (const TestDescription& test : TESTS) {
        std::vector<int> source;
        if (!readArray(test, source)) {
            std::cout << "Cannot read " << testFileName(test) << '\n';
            return false;
        }

        for (GapSequence sequence : SEQUENCES) {
            const double milliseconds = averageSortTime(source, sequence);
            if (milliseconds < 0) {
                std::cout << "Sorting error\n";
                return false;
            }
            std::cout << testFileName(test) << "; " << sequenceName(sequence)
                      << "; " << milliseconds << " ms\n";
            report << "| " << test.size << " | [" << test.minimum << "; "
                   << test.maximum << "] | " << sequenceName(sequence)
                   << " | " << milliseconds << " |\n";
        }
    }

    report.close();
    if (!report) {
        std::cout << "Cannot write benchmark_report.md\n";
        return false;
    }
    std::cout << "Report saved to benchmark_report.md\n";
    return true;
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        if (argc == 2 && std::string(argv[1]) == "--benchmark") {
            return runBenchmark() ? 0 : 1;
        }
        std::cout << "Usage: program [--benchmark]\n";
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
