#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>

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

            if (static_cast<double>(elementCount + 1) / table.size() >= 0.75) {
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

                if (i == 0)
                    cout << "Обнаружена коллизия для хэша " << hash << endl;

                cout << "Смещение " << i * i << endl;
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
    cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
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
    } else {
        cout << "Запись удалена\n";
    }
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