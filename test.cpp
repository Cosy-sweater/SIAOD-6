#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;


struct Corp {
    long long license;
    string name;
    string founder;
};

class HashTable {
    vector<Corp> table;
    size_t elementCount = 0;

private:
    size_t hashLicense(const long long& license, size_t size) {
        return license % size;
    }

    void rehash() {
        size_t newSize = table.size() * 2;
        vector<Corp> oldTable = table;

        table.assign(newSize, Corp{-1, "", ""});
        elementCount = 0;

        for (const Corp& corp : oldTable) {
            if (corp.license != -1)
                insert(corp);
        }
    }

public:
    HashTable() {
        table.assign(8, Corp{-1, "", ""});
    }

    void insert(const Corp& corp) {
        if (search(corp.license))
            return;

        if (static_cast<double>(elementCount + 1) / table.size() > 0.75) {
            cout << "Превышено заполнение таблицы; размер увеличен до "
                 << table.size() * 2 << endl;
            rehash();
        }

        size_t hash = hashLicense(corp.license, table.size());

        for (size_t i = 0; i < table.size(); ++i) {
            size_t index = (hash + i * i) % table.size();

            if (table[index].license == -1) {
                table[index] = corp;
                ++elementCount;
                return;
            }
        }
    }

    int remove(long long license) { // 0 - удалён, 1 - не найден
        size_t hash = hashLicense(license, table.size());

        for (size_t i = 0; i < table.size(); ++i) {
            size_t index = (hash + i * i) % table.size();

            if (table[index].license == -1)
                return 1;

            if (table[index].license == license) {
                table[index] = Corp{-1, "", ""};
                --elementCount;
                return 0;
            }
        }

        return 1;
    }

    const Corp* search(long long license) {
        size_t hash = hashLicense(license, table.size());

        for (size_t i = 0; i < table.size(); ++i) {
            size_t index = (hash + i * i) % table.size();

            if (table[index].license == -1)
                return nullptr;

            if (table[index].license == license)
                return &table[index];
        }

        return nullptr;
    }

    void print() {
        for (size_t i = 0; i < table.size(); ++i) {
            cout << i << ":\n\t";

            if (table[i].license != -1) {
                cout << "Номер лицензии: " << table[i].license << "\n\t";
                cout << "Название организации: " << table[i].name << "\n\t";
                cout << "Основатель: " << table[i].founder << "\n\n\t";
            }

            cout << "---------------------------------\n";
        }
    }
};
