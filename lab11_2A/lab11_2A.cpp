#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

enum Speciality { COMPUTER_SCIENCE, INFORMATICS, MATH_ECONOMICS, PHYSICS_INFORMATICS, LABOUR_TRAINING };
string specialityStr[] = { "Comp. Science", "Informatics", "Math & Econ", "Phys & Inf", "Labour Tr." };
struct Student {
    char prizv[51];
    int kurs;
    Speciality spec;
    int fizyka;
    int matemat;
    int inform;
};

void Create(char* fname);
void Print(char* fname);
int CountWithoutThrees(char* fname);
double PercentAverageBelowFour(char* fname);

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100];
    int menuItem;
    cout << "Введіть ім'я файлу: "; cin >> fname;

    do {
        cout << "1 - Створити або додати дані у файл" << endl;
        cout << "2 - Вивести вміст файлу у вигляді таблиці" << endl;
        cout << "3 - Обчислити кількість студентів без трійок (4 та 5)" << endl;
        cout << "4 - Обчислити відсоток студентів із середнім балом < 4" << endl;
        cout << "0 - Вихід" << endl;
        cout << "Ваш вибір: "; cin >> menuItem;

        switch (menuItem) {
        case 1: Create(fname); break;
        case 2: Print(fname); break;
        case 3:
            cout << "Кількість студентів без трійок: " << CountWithoutThrees(fname) << endl;
            break;
        case 4:
            cout << "Відсоток студентів (сер. бал < 4): " << fixed << setprecision(2)
                << PercentAverageBelowFour(fname) << "%" << endl;
            break;
        }
    } while (menuItem != 0);
    return 0;
}

void Create(char* fname) {
    ofstream f(fname, ios::binary | ios::app);
    char ch;
    Student s;
    do {
        cout << "Прізвище: "; cin >> s.prizv;
        cout << "Курс: "; cin >> s.kurs;
        int spec;
        cout << "Спеціальність (0-КН, 1-ІНФ, 2-МЕ, 3-ФІ, 4-ТН): "; cin >> spec;
        s.spec = (Speciality)spec;
        cout << "Оцінка з фізики: "; cin >> s.fizyka;
        cout << "Оцінка з математики: "; cin >> s.matemat;
        cout << "Оцінка з інформатики: "; cin >> s.inform;
        f.write((char*)&s, sizeof(Student));
        cout << "Продовжити введення? (y/n): "; cin >> ch;
    } while (ch == 'y');
    f.close();
}

void Print(char* fname) {
    ifstream f(fname, ios::binary);
    Student s;
    int i = 1;
    cout << "=================================================================================" << endl;
    cout << "| №  | Прізвище   | Курс | Спеціальність | Фізика | Матем. | Інформ. |" << endl;
    cout << "---------------------------------------------------------------------------------" << endl;
    while (f.read((char*)&s, sizeof(Student))) {
        cout << "| " << setw(2) << right << i++ << " | "
            << setw(10) << left << s.prizv << " | "
            << setw(4) << right << s.kurs << " | "
            << setw(13) << left << specialityStr[s.spec] << " | "
            << setw(6) << s.fizyka << " | "
            << setw(6) << s.matemat << " | "
            << setw(7) << s.inform << " |" << endl;
    }
    cout << "=================================================================================" << endl;
    f.close();
}

int CountWithoutThrees(char* fname) {
    ifstream f(fname, ios::binary);
    Student s;
    int count = 0;
    while (f.read((char*)&s, sizeof(Student))) {
        if (s.fizyka >= 4 && s.matemat >= 4 && s.inform >= 4)
            count++;
    }
    f.close();
    return count;
}

double PercentAverageBelowFour(char* fname) {
    ifstream f(fname, ios::binary);
    Student s;
    int total = 0, found = 0;
    while (f.read((char*)&s, sizeof(Student))) {
        total++;
        double avg = (s.fizyka + s.matemat + s.inform) / 3.0;

        if (avg < 4.0) found++;
    }
    f.close();
    return (total > 0) ? (found * 100.0 / total) : 0;
}