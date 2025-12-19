#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cstring>

int main()
{
    std::ifstream file("Sonnets.txt");
    if (!file)
    {
        std::cerr << "Cannot open file!\n";
        return 1;
    }

    std::map<std::string, int> wordCount;
    const size_t MAXLEN = 1000;
    char line[MAXLEN];

    // Парсим каждую строку
    while (file.getline(line, MAXLEN))
    {
        char* nextToken = nullptr;
        // Делим строку на слова по заданным разделителям
        char* token = strtok_s(line, " .,;:!-?\'\"\n", &nextToken);

        while (token != nullptr)
        {
            std::string word(token);
            // Унифицируем регистр
            std::transform(word.begin(), word.end(), word.begin(), ::tolower);

            // Фильтр по длине (только > 3 символов)
            if (word.length() > 3)
            {
                wordCount[word]++;  // инкрементируем счётчик
            }

            token = strtok_s(nullptr, " .,;:!-?\'\"\n", &nextToken);
        }
    }

    // map сортирует по алфавиту, а нужна сортировка по частоте
    std::vector<std::pair<std::string, int>> sortedWords(wordCount.begin(), wordCount.end());

    // Сортируем по убыванию частоты
    std::sort(sortedWords.begin(), sortedWords.end(),
        [](const auto& a, const auto& b)
        {
            return a.second > b.second;
        });

    // Вывод слов, встречающихся 7+ раз
    for (const auto& p : sortedWords)
    {
        if (p.second >= 7)
            std::cout << p.first << " " << p.second << "\n";
    }

    return 0;
}