#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <functional>
#include <clocale>

std::vector<int> load(const std::string& fileName) {
    std::ifstream fin(fileName);
    if (!fin) {
        std::cerr << "Не удалось открыть " << fileName << '\n';
        return {};
    }
    return std::vector<int>(std::istream_iterator<int>(fin),
        std::istream_iterator<int>());
}

void printVec(const std::vector<int>& v, const std::string& label) {
    std::cout << label;
    std::copy(v.cbegin(), v.cend(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << '\n';
}

int main() {
    std::setlocale(LC_ALL, "ru");

    auto v = load("text.txt");
    if (v.empty()) {
        std::cerr << "Читать нечего\n";
        return 1;
    }

    printVec(v, "Исходный набор: ");

    int n;
    std::cout << "Введите n: ";
    std::cin >> n;

    // ---------- Задание 1 ----------
    std::cout << "\n--- Задание 1 ---\n";
    auto cnt = std::count(v.cbegin(), v.cend(), n);
    std::cout << "Число " << n << " встречается " << cnt << " раз(а).\n";
    if (cnt > 0) {
        std::cout << "Позиции: ";
        for (auto it = std::find(v.cbegin(), v.cend(), n);
            it != v.cend();
            it = std::find(it + 1, v.cend(), n)) {
            std::cout << (it - v.cbegin()) << ' ';
        }
        std::cout << '\n';
    }
    else {
        std::cout << "Такого числа в наборе нет.\n";
    }

    // ---------- Задание 2 ----------
    std::cout << "\n--- Задание 2 ---\n";
    auto isEven = [](int x) { return (x & 1) == 0; };  

    auto evenCnt = std::count_if(v.cbegin(), v.cend(), isEven);
    auto oddCnt = static_cast<long long>(v.size()) - evenCnt;
    std::cout << "Четных: " << evenCnt << ", нечетных: " << oddCnt << '\n';

    std::cout << "Номера четных: ";
    for (std::size_t i = 0; i < v.size(); ++i)
        if (isEven(v[i])) std::cout << i << ' ';
    std::cout << '\n';

    auto firstEven = std::find_if(v.cbegin(), v.cend(), isEven);
    if (firstEven != v.cend())
        std::cout << "Первый четный: " << *firstEven
        << " (позиция " << (firstEven - v.cbegin()) << ")\n";
    else
        std::cout << "Четных нет\n";

    long long sum = 0;
    if (evenCnt > oddCnt) {
        for (int x : v) if (isEven(x)) sum += x;
        std::cout << "Сумма четных = " << sum << '\n';
    }
    else {
        for (int x : v) sum += x;
        std::cout << "Сумма всех = " << sum << '\n';
    }

    // ---------- Задание 3 ----------
    std::cout << "\n--- Задание 3 ---\n";
    auto asc = v;
    auto desc = v;
    std::sort(asc.begin(), asc.end());
    std::sort(desc.begin(), desc.end(), std::greater<int>());

    printVec(v, "Исходный:       ");
    printVec(asc, "По возрастанию: ");
    printVec(desc, "По убыванию:    ");

    // ---------- Задание 4 ----------
    std::cout << "\n--- Задание 4 ---\n";
    auto swapped = v;
    if (swapped.size() >= 2)
        std::swap(swapped.front(), swapped.back());
    printVec(swapped, "После обмена первого и последнего: ");

    return 0;
}