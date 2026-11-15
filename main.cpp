#include <iostream>
#include <vector>

void shellSort(std::vector<int>& array) {
    for (int gap = static_cast<int>(array.size()) / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < static_cast<int>(array.size()); ++i) {
            int current = array[i];
            int j = i;

            while (j >= gap && array[j - gap] > current) {
                array[j] = array[j - gap];
                j -= gap;
            }

            array[j] = current;
        }
    }
}

int main() {
    int n;
    std::cout << "Number of elements: ";
    std::cin >> n;

    if (n < 0) {
        std::cout << "Array size cannot equal to a negative number.\n";
        return 1;
    }

    std::vector<int> array(n);
    std::cout << "Type " << n << " whole numbers:\n";
    for (int& value : array) {
        std::cin >> value;
    }

    shellSort(array);

    std::cout << "Sorted array: ";
    for (int value : array) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}
