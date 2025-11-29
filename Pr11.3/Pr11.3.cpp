#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <Windows.h>
using namespace std;

// Структура студента
struct Student {
    string surname;
    int physics;
    int math;
    int informatics;
};

// Безпечне введення числа
int inputInt(const string& msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) return x;

        cout << "Помилка! Введіть число.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// Введення студента
Student inputStudent() {
    Student s;
    cout << "Прізвище: ";
    cin >> s.surname;
    s.physics = inputInt("Фізика: ");
    s.math = inputInt("Математика: ");
    s.informatics = inputInt("Інформатика: ");
    return s;
}

// Створення нового файлу (перезапис)
bool createFile(const string& filename) {
    ofstream f(filename);
    if (!f.is_open()) return false;
    cout << "Файл створено.\n";
    return true;
}

// Додавання студента у кінець файла
bool appendStudent(const string& filename) {
    ofstream f(filename, ios::app);
    if (!f.is_open()) return false;

    Student s = inputStudent();
    f << s.surname << " "
        << s.physics << " "
        << s.math << " "
        << s.informatics << "\n";

    cout << "Студента додано.\n";
    return true;
}

// Перегляд записів
bool printFile(const string& filename) {
    ifstream f(filename);
    if (!f.is_open()) return false;

    cout << left << setw(15) << "Прізвище"
        << setw(8) << "Фіз"
        << setw(8) << "Мат"
        << setw(10) << "Інформ" << "\n";

    Student s;
    while (f >> s.surname >> s.physics >> s.math >> s.informatics) {
        cout << left << setw(15) << s.surname
            << setw(8) << s.physics
            << setw(8) << s.math
            << setw(10) << s.informatics << "\n";
    }

    return true;
}

// Видалення студента за прізвищем (демонстрація роботи з файлом)
bool deleteStudent(const string& filename) {
    ifstream f(filename);
    if (!f.is_open()) return false;

    string delSurname;
    cout << "Прізвище для видалення: ";
    cin >> delSurname;

    ofstream temp("temp.txt");

    Student s;
    bool found = false;

    while (f >> s.surname >> s.physics >> s.math >> s.informatics) {
        if (s.surname == delSurname) {
            found = true;
            continue; // пропускаємо запис
        }
        temp << s.surname << " "
            << s.physics << " "
            << s.math << " "
            << s.informatics << "\n";
    }

    f.close();
    temp.close();

    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if (found) cout << "Студента видалено.\n";
    else cout << "Студента не знайдено.\n";

    return true;
}

// Редагування студента
bool editStudent(const string& filename) {
    ifstream f(filename);
    if (!f.is_open()) return false;

    string editSurname;
    cout << "Прізвище для редагування: ";
    cin >> editSurname;

    ofstream temp("temp.txt");
    Student s;
    bool found = false;

    while (f >> s.surname >> s.physics >> s.math >> s.informatics) {
        if (s.surname == editSurname) {
            cout << "Введіть нові дані:\n";
            s = inputStudent();
            found = true;
        }
        temp << s.surname << " "
            << s.physics << " "
            << s.math << " "
            << s.informatics << "\n";
    }

    f.close();
    temp.close();

    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if (found) cout << "Запис оновлено.\n";
    else cout << "Студента не знайдено.\n";

    return true;
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string filename;
    cout << "Введіть ім'я файлу: ";
    cin >> filename;

    int choice;

    do {
        cout << "\nМЕНЮ\n";
        cout << "1 - Створити файл\n";
        cout << "2 - Додати студента\n";
        cout << "3 - Переглянути список\n";
        cout << "4 - Видалити студента\n";
        cout << "5 - Редагувати студента\n";
        cout << "0 - Вихід\n";

        choice = inputInt("Ваш вибір: ");

        switch (choice) {
        case 1:
            if (!createFile(filename)) cout << "Помилка створення файлу.\n";
            break;
        case 2:
            if (!appendStudent(filename)) cout << "Помилка додавання.\n";
            break;
        case 3:
            if (!printFile(filename)) cout << "Помилка читання.\n";
            break;
        case 4:
            deleteStudent(filename);
            break;
        case 5:
            editStudent(filename);
            break;
        case 0:
            cout << "Вихід...\n";
            break;
        default:
            cout << "Невірний вибір!\n";
        }
    } while (choice != 0);

    return 0;
}
