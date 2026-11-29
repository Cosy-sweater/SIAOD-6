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
    vector<Corp> records;
    vector<vector<size_t>> table;
    size_t elementCount = 0;

    private:
        void createSlots(size_t size) {
            if (table.size() >= size) return;
            for (int i=table.size(); i<size; ++i) {
                table.push_back({});
            }
        }

        size_t hashLicense(const long long& license, size_t size) {
            return license % size;
        }

        void rehash() {
            size_t newSize = table.size() * 2;
            table.clear();
            createSlots(newSize);

            for (size_t i = 0; i < records.size(); ++i) {
                size_t hash = hashLicense(records[i].license, newSize);

                table[hash].push_back(i);
            }
        }

    public:
        HashTable() { createSlots(8); }

        void insert(const Corp& corp) {
            if (search(corp.license))
                return;
            if (static_cast<double>(elementCount + 1) / table.size() > 0.75) {
                cout << "Превышено заполнение таблицы; размер увеличен до " << table.size() * 2 << endl;
                rehash();
            }
            records.push_back(corp);
            size_t hash = hashLicense(corp.license, table.size());
            table[hash].push_back(records.size()-1);
            ++elementCount;
        }

        int remove(long long license) { // 0, 1 - не найдено
            size_t hash = hashLicense(license, table.size());

            for (size_t j = 0; j < table[hash].size(); ++j) {
                size_t recordIndex = table[hash][j];

                if (records[recordIndex].license == license) {
                    table[hash].erase(table[hash].begin() + j);

                    records.erase(records.begin() + recordIndex);

                    for (auto& bucket : table) {
                        for (size_t& index : bucket) {
                            if (index > recordIndex)
                                --index;
                        }
                    }

                    --elementCount;
                    return 0;
                }
            }
            return 1;
        }

        const Corp* search(long long license) {
            size_t hash = hashLicense(license, table.size());
            const vector<size_t>& targets = table[hash];

            for (size_t target : targets) {
                if (records[target].license == license)
                    return &records[target];
            }

            return nullptr;
        }

        void print() {
            int index = 0;
            for (const vector<size_t>& i: table) {
                cout << index++ << ":\n\t";
                for (size_t j: i) {
                    cout << "Номер лицензии: " << records[j].license << "\n\t";
                    cout << "Название организации: " << records[j].name << "\n\t";
                    cout << "Основатель: " << records[j].founder << "\n\n\t";
                }
                cout << "---------------------------------\n";
            }
        }
};

void autoFill(HashTable& table) {
    vector<Corp> sample = {
        {2234728476, "Bober Inc.", "Bober"},
        {2234572572, "Vasya Inc.", "Vasya"},
        {2234478375, "Steam Inc.", "Gabe Newell"},
        {2255193857, "Содружество огородников 'Крыжовник'", "Петрович"},
        {2203352763, "ИП АвтоПаркинг", "Аркадий Паровозов"},
        {2203681460, "ИП БОПС", "Т-64"},
    };
    for (const Corp& corp: sample)
        table.insert(corp);

    cout << "Таблица заполнена\n";
}

void addElement(HashTable* table) {
    long long license;
    string name, founder;

    cout << "Создание новой записи:\n\tВведите номер лицензии (4-10 цифр): ";
    cin >> license;
    if ((license / 1000 < 1) || (license / 10000000000LL > 1)) {
        cout << "Неверный диапазон\n"; return;
    }
    if (table->search(license)) {
        cout << "Указанный номер лицензии уже занят компанией '" << table->search(license)->name << "'\n";
        return;
    }
    cout << "\tВведите название организации: ";
    getline(cin, name);
    cout << "\tВведите имя основателя: ";
    getline(cin, founder);

    Corp newCorp;
    newCorp.license = license;
    newCorp.name = name;
    newCorp.founder = founder;

    table->insert(newCorp);
    cout << "Элемент успешно добавлен\n";
    return;
}

void eraseElement(HashTable* table) {
    long long license;
    cout << "Удаление записи:\n\tВведите номер лицензии: ";
    cin >> license;
    if(table->remove(license)) {
        cout << "Номер лицензии не найден\n";
    }
    cout << "Запись удалена\n";
}

void findElement(HashTable* table) {
    long long license;
    const Corp* corp;
    cout << "Поиск записи:\n\tВведите номер лицензии: ";
    cin >> license;

    corp = table->search(license);
    if(!corp) {
        cout << "Организцаия не найдена\n";
        return;
    }
    cout << "\n\tНомер лицензии: " << corp->license << "\n\t";
    cout << "Название организации: " << corp->name << "\n\t";
    cout << "Основатель: " << corp->founder << "\n";
}

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    HashTable *table = new HashTable();
    bool running = true;
    autoFill(*table);
    int choice;

    while(running){
        cout << "\nВыбор действия:\n"
        "  1) Добавить элемент\n"
        "  2) Удалить элемент\n"
        "  3) Найти элемент\n"
        "  4) Вывести таблицу\n"
        "  0) Выход\n>> ";
        cin >> choice;
        switch (choice)
        {
        case 1: {addElement(table);break;}
        case 2: {eraseElement(table);break;}
        case 3: {findElement(table);break;}
        case 4: {table->print();break;}
        case 0: {running=false;break;}

        default: {cout << "Неверный ввод\n";break;}
        }
    }
    table->print();
    delete table;
}