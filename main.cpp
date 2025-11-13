#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

//Допоміжні функції

// Детермінант 3x3 (для задачі 2)
double det3(double a[3][3]) {
    return
        a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) -
        a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
        a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
}

// очищення вводу
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//  ЗАВДАННЯ 1 (варіант 15)
//  Сортування квадратної матриці N×N “змійкою” по стовпцях

void task1_sort_matrix_snake() {
    while (true) {
        cout << "Завдання 1\n";
        cout << "Сортування квадратного масиву N×N за схемою (вар.15)\n\n";

        int N;
        cout << "Введiть розмiр квадратного масиву N (N > 5): ";
        cin >> N;

        if (!cin || N <= 5) {
            clearInput();
            cout << "\nПомилка: N має бути бiльше за 5.\n\n";
            continue;
        }

        vector<vector<int>> a(N, vector<int>(N));

        cout << "\nВведiть елементи масиву (" << N * N
             << " цiлих чисел, по рядках):\n";
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                cout << "A[" << i + 1 << "][" << j + 1 << "] = ";
                cin >> a[i][j];
            }
        }

        cout << "\nПочатковий масив:\n";
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j)
                cout << setw(6) << a[i][j];
            cout << "\n";
        }

        // збираємо всі елементи в один вектор
        vector<int> elems;
        elems.reserve(N * N);
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                elems.push_back(a[i][j]);

        // сортуємо
        sort(elems.begin(), elems.end());

        // записуємо назад “змійкою” по стовпцях
        int idx = 0;
        for (int j = 0; j < N; ++j) {
            if (j % 2 == 0) {
                for (int i = 0; i < N; ++i)
                    a[i][j] = elems[idx++];
            } else {
                for (int i = N - 1; i >= 0; --i)
                    a[i][j] = elems[idx++];
            }
        }

        cout << "\nМасив пiсля сортування:\n";
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j)
                cout << setw(6) << a[i][j];
            cout << "\n";
        }

        cout << "Повторити Завдання 1? (y/n): ";
        char again;
        cin >> again;
        if (again == 'y' || again == 'Y') {
            cout << "\n";
            continue;
        }
        break;
    }
}

//  ЗАВДАННЯ 2 (варіант 15)
//  Визначник 4×4 -> видаляємо 3-й стовпець -> det матриці 3×3

void task2_determinant_minor() {
    while (true) {
        cout << "Завдання 2\n";
        cout << "Визначник: зменшення порядку (вар.15)\n";
        cout << "n = 4, видаляємо 3-й стовпець.\n\n";

        const int n = 4;
        const int k = 3; // номер стовпця

        double A[n][n];

        cout << "Введiть елементи матрицi 4x4 (по рядках):\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cout << "A[" << i + 1 << "][" << j + 1 << "] = ";
                cin >> A[i][j];
            }
        }

        cout << "\nПочаткова матриця 4x4:\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j)
                cout << setw(8) << A[i][j];
            cout << "\n";
        }

        // матриця 4×3 без 3-го стовпця
        double B[4][3];
        for (int i = 0; i < n; ++i) {
            int col = 0;
            for (int j = 0; j < n; ++j) {
                if (j != k - 1) {
                    B[i][col] = A[i][j];
                    ++col;
                }
            }
        }

        cout << "\nМатриця пiсля видалення 3-го стовпця (4x3):\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < 3; ++j)
                cout << setw(8) << B[i][j];
            cout << "\n";
        }

        // беремо перші 3 рядки -> 3×3
        double C[3][3];
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                C[i][j] = B[i][j];

        cout << "\nМатриця 3x3 для обчислення det:\n";
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j)
                cout << setw(8) << C[i][j];
            cout << "\n";
        }

        double D = det3(C);
        cout << "\nВизначник det(3x3) = " << D << "\n";

        cout << "Повторити Завдання 2? (y/n): ";
        char again;
        cin >> again;
        if (again == 'y' || again == 'Y') {
            cout << "\n";
            continue;
        }
        break;
    }
}

//  ЗАВДАННЯ 3 (варіант 15)
//  Середнє арифметичне елементів кожного стовпця заданої матриці 4×4

void task3_column_average() {
    while (true) {
        cout << "Завдання 3\n";
        cout << "Середнє арифметичне кожного стовпця (вар.15)\n\n";

        const int rows = 4;
        const int cols = 4;

        double M[rows][cols] = {
            {  3.97,   4.89,  11.17,  5.67 },
            { -7.52, -11.67,  -5.80,  4.12 },
            { 15.96,  12.90, -14.20,  8.50 },
            { 11.70,  -4.50,   2.94,  2.17 }
        };

        cout << "Задана матриця 4x4:\n";
        cout << fixed << setprecision(2);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j)
                cout << setw(8) << M[i][j];
            cout << "\n";
        }

        cout << "\nСереднє арифметичне по стовпцях:\n";
        for (int j = 0; j < cols; ++j) {
            double sum = 0.0;
            for (int i = 0; i < rows; ++i)
                sum += M[i][j];
            double avg = sum / rows;
            cout << "Стовпець " << j + 1 << ": " << avg << "\n";
        }

        cout << "Повторити Завдання 3? (y/n): ";
        char again;
        cin >> again;
        if (again == 'y' || again == 'Y') {
            cout << "\n";
            continue;
        }
        break;
    }
}

// ЗАВДАННЯ 4 (варіант 15)
// Матриця 7×5, добуток між кількістю додатних і від’ємних елементів

void task4_count_pos_neg() {
    while (true) {
        cout << "Завдання 4\n";
        cout << "Матриця 7x5. Добуток к-стi додатних i вiд'ємних елементiв.\n\n";

        const int rows = 7, cols = 5;
        double A[rows][cols];

        cout << "Введiть матрицю 7×5 (дiйснi числа):\n";
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                cout << "A[" << i + 1 << "][" << j + 1 << "] = ";
                cin >> A[i][j];
            }
        }

        cout << "\nМатриця A:\n";
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j)
                cout << setw(8) << A[i][j];
            cout << "\n";
        }

        int pos = 0, neg = 0;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (A[i][j] > 0) pos++;
                else if (A[i][j] < 0) neg++;
            }
        }

        cout << "\nКiлькiсть додатних: " << pos << "\n";
        cout << "Кiлькiсть вiд'ємних: " << neg << "\n";

        int result = pos * neg;
        cout << "\nДобуток додатних i вiд'ємних = " << result << "\n";

        cout << "Повторити Завдання 4? (y/n): ";
        char again;
        cin >> again;
        if (again == 'y' || again == 'Y') {
            cout << "\n";
            continue;
        }
        break;
    }
}

//меню

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        cout << "          Робота 5 — Двовимiрнi масиви      \n";
        cout << "1 - Завдання 1: сортування квадратного масиву (вар.15)\n";
        cout << "2 - Завдання 2: визначник з видаленням стовпця (вар.15)\n";
        cout << "3 - Завдання 3: середнє арифметичне стовпцiв (вар.15)\n";
        cout << "4 - Завдання 4: добуток к-стi додатних i вiд'ємних (вар.15)\n";
        cout << "0 - Вихiд\n";
        cout << "Ваш вибiр: ";

        int choice;
        if (!(cin >> choice)) {
            clearInput();
            cout << "\nНекоректний ввiд. Спробуйте ще раз.\n\n";
            continue;
        }

        if (choice == 1) {
            task1_sort_matrix_snake();
        } else if (choice == 2) {
            task2_determinant_minor();
        } else if (choice == 3) {
            task3_column_average();
        } else if (choice == 4) {
            task4_count_pos_neg();
        } else if (choice == 0) {
            break;
        } else {
            cout << "\nНевiрний пункт меню.\n\n";
        }
    }

    cout << "\nНатиснiть Enter, щоб завершити...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    return 0;
}
