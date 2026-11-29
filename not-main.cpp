#include <iostream>
#include <string>
#include <vector>
#include <optional>
#include <sstream>

using namespace std;

struct Book {
    string isbn;
    string author;
    string title;
};

class BookHashTable {
    private:

        vector<optional<Book>> records;
        vector<vector<size_t>> table;
        size_t elementCount = 0;

        static size_t hashISBN(const string& isbn, size_t capacity) {
            size_t hash = 0;
            for (char digit : isbn) {
                hash = (hash * 10 + static_cast<size_t>(digit - '0')) % capacity;
            }
            return hash;
        }

        optional<size_t> findRecordIndex(const string& isbn) const {
            const size_t bucket = hashISBN(isbn, table.size());
            for (size_t index : table[bucket]) {
                if (records[index].has_value() && records[index]->isbn == isbn) {
                    return index;
                }
            }
            return nullopt;
        }

        void rehash(size_t newCapacity) {
            vector<vector<size_t>> newTable(newCapacity);
            for (size_t i = 0; i < records.size(); i++) {
                if (records[i].has_value()) {
                    const size_t newBucket = hashISBN(records[i]->isbn, newCapacity);
                    newTable[newBucket].push_back(i);
                }
            }
            table.swap(newTable);
            cout << "\n[РЕХЕШИРОВАНИЕ] Размер хеш-таблицы увеличен до "
                << table.size() << " ячеек. Цепочки пересчитаны.\n";
        }

        size_t allocateRecordSlot(const Book& book) {
            for (size_t i = 0; i < records.size(); i++) {
                if (!records[i].has_value()) {
                    records[i] = book;
                    return i;
                }
            }
            records.push_back(book);
            return records.size() - 1;
        }

    public:

        BookHashTable(size_t initialCapacity = 5) 
            : table(max<size_t>(initialCapacity, 1)) {}

        static bool isValidISBN(const string& isbn) {
            bool flag = true;
            for (auto ch : isbn) {
                if (ch < '0' || ch > '9') {
                    flag = false;
                    break;
                }
            }
            return flag && isbn.size() == 12;
        }

        bool insert(const Book& book) {
            if (!isValidISBN(book.isbn)) {
                cout << "Ошибка: ISBN должен состоять ровно из 12 цифр.\n";
                return false;
            }
            if (book.author.empty() || book.title.empty()) {
                cout << "Ошибка: автор и название не должны быть пустыми.\n";
                return false;
            }
            if (findRecordIndex(book.isbn).has_value()) {
                cout << "Книга с ISBN " << book.isbn << " уже существует. Вставка отменена.\n";
                return false;
            }

            const size_t index = allocateRecordSlot(book);
            const size_t bucket = hashISBN(book.isbn, table.size());
            const bool collision = !table[bucket].empty();
            table[bucket].push_back(index);
            elementCount++;

            cout << "Книга добавлена. Индекс массива данных: " << index
                << ", хеш-ячейка: " << bucket << ".";
            if (collision) {
                cout << " Возникла коллизия; запись добавлена в цепочку.";
            }
            cout << '\n';

            const double loadFactor = static_cast<double>(elementCount) / table.size();
            if (loadFactor >= 0.75) {
                rehash(table.size() * 2);
            }
            return true;
        }

        bool remove(const string& isbn) {
            if (!isValidISBN(isbn)) {
                cout << "Ошибка: ISBN должен состоять ровно из 12 цифр.\n";
                return false;
            }
            const size_t bucket = hashISBN(isbn, table.size());
            auto& chain = table[bucket];
            for (auto it = chain.begin(); it != chain.end(); it++) {
                const size_t index = *it;
                if (records[index].has_value() && records[index]->isbn == isbn) {
                    chain.erase(it);
                    records[index].reset();
                    elementCount--;
                    cout << "Книга с ISBN " << isbn << " удалена.\n";
                    return true;
                } 
            }
            cout << "Книга с ISBN " << isbn << " не найдена. Удаление не выполнено.\n";
            return false;
        }

        const Book* find(const string& isbn) const {
            if (!isValidISBN(isbn)) {
                cout << "Ошибка: ISBN должен состоять ровно из 12 цифр.\n";
                return nullptr;
            }

            const auto index = findRecordIndex(isbn);
            if (!index.has_value()) {
                cout << "Книга с ISBN " << isbn << " не найдена.\n";
                return nullptr;
            }

            cout << "Книга найдена (индекс массива данных: " << *index << ").\n";
            return &records[*index].value();
        }

        void printRecords() const {
            cout << "\n=== МАССИВ ПОЛЕЗНЫХ ДАННЫХ ===\n";
            if (elementCount == 0) {
                cout << "Массив не содержит активных записей.\n";
                return;
            }

            for (size_t i = 0; i < records.size(); i++) {
                if (records[i].has_value()) {
                    cout << "Индекс: " << i
                        << " | ISBN: " << records[i]->isbn
                        << " | Автор: " << records[i]->author
                        << " | Название: " << records[i]->title << '\n';
                }
            }
            cout << "Всего активных записей: " << elementCount << '\n';
        }

        void printHashTable() const {
            cout << "\n=== ХЕШ-ТАБЛИЦА (ЦЕПОЧНОЕ ХЕШИРОВАНИЕ) ===\n";
            cout << "Размер таблицы: " << table.size()
                << ", число записей: " << elementCount
                << ", коэффициент нагрузки: "
                << static_cast<double>(elementCount) / table.size() << '\n';

            for (size_t bucket = 0; bucket < table.size(); bucket++) {
                cout << '[' << bucket << "] -> ";
                if (table[bucket].empty()) {
                    cout << "пусто";
                } else {
                    for (size_t pos = 0; pos < table[bucket].size(); pos++) {
                        const size_t index = table[bucket][pos];
                        cout << "(индекс " << index << ", ISBN "
                            << records[index]->isbn << ')';
                        if (pos + 1 < table[bucket].size()) {
                            cout << " -> ";
                        }
                    }
                }
                cout << '\n';
            }
        }

        size_t size() const { return elementCount; }
        size_t capacity() const { return table.size(); }
};

string readline(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

int readMenuChoise() {
    const string input = readline("\nВыберите команду: ");
    istringstream stream(input);
    int choice;
    char extra;
    if (!(stream >> choice) || (stream >> extra)) {
        return -1;
    }
    return choice;
}

void fillWithSampleBooks(BookHashTable& books) {
    const vector<Book> samples = {
        {"978000000001", "А.С. Пушкин", "Капитанская дочка"},
        {"978000000011", "М.А. Булгаков", "Мастер и Маргарита"},
        {"978000000021", "Л.Н. Толстой", "Война и мир"},
        {"978000000031", "Ф.М. Достоевский", "Преступление и наказание"},
        {"978000000041", "И.С. Тургенев", "Отцы и дети"},
        {"978000000051", "Н.В. Гоголь", "Мёртвые души"}
    };
    cout << "Автоматическое заполнение таблицы шестью записями...\n";
    for (const Book& book : samples) {
        books.insert(book);
    }
    cout << "Автозаполнение завершено. Введите команды для работы с таблицей.\n";
}

int main() {
    
    BookHashTable books(5);
    fillWithSampleBooks(books);

    while (true) {
        cout << "\n========== МЕНЮ =========="
             << "\n1. Добавить книгу"
             << "\n2. Найти книгу по ISBN"
             << "\n3. Удалить книгу по ISBN"
             << "\n4. Вывести все книги"
             << "\n5. Вывести хеш-таблицу и цепочки"
             << "\n0. Завершить программу\n";
        
        const int choice = readMenuChoise();
        if (choice == 0) {
            cout << "Работа программы завершена.\n";
            break;
        }

        switch (choice) {
            case 1: {
                Book book;
                book.isbn = readline("Введите ISBN (12 цифр): ");
                book.author = readline("Введите автора: ");
                book.title = readline("Введите название книги: ");
                books.insert(book);
                break;
            }
            case 2: {
                const string isbn = readline("Введите ISBN для поиска: ");
                const Book* found = books.find(isbn);
                if (found != nullptr) {
                    cout << "ISBN: " << found->isbn
                         << "\nАвтор: " << found->author
                         << "\nНазвание: " << found->title << '\n';
                }
                break;
            }
            case 3: {
                const string isbn = readline("Введите ISBN для удаления: ");
                books.remove(isbn);
                break;
            }
            case 4:
                books.printRecords();
                break;
            case 5:
                books.printHashTable();
                break;
            default:
                cout << "Неизвестная команда. Выберите номер из меню.\n";
                break; 
        }
    }

    return 0;
}
