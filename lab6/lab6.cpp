// lab6.cpp: определяет точку входа для приложения.
#include "lab6.h"
#include <iostream>
#include <cstdlib>
using std::cout;
using std::cin;
using std::endl;

void processMatrix();
void processPointers();

int* findZeroRows(int** arr, int rows, int cols, int& count);
void removeMatrixRow(int**& arr, int& rows, int cols, int rowToDelete);
void displayMatrix(int** arr, int rows, int cols);
void swapValues(int*& a, int*& b);

int main() {
    setlocale(LC_ALL, "");
    processMatrix();
    processPointers();
    return 0;
}
void processMatrix() {
    cout << "обработка матрицы" << endl;

    // ввод с проверкой
    int A, B, C, D;
    do {
        cout << "введите матрицу 2x2:" << endl;
        cin >> A >> B >> C >> D;

        if (A < 0 || B < 0) {
            cout << "ошибка: A и B не могут быть отрицательными. повторите ввод." << endl;
        }
    } while (A < 0 || B < 0);

    // создание расширенной матрицы
    int r = 2 + A;
    int c = 2 + B;
    int** new_arry = (int**)calloc(r, sizeof(int*));
    for (int i = 0; i < r; ++i) {
        new_arry[i] = (int*)calloc(c, sizeof(int));
    }
    // заполнение расширенной матрицы
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            new_arry[i][j] = i * C + j * D;
        }
    }
    // сохранение исходной матрицы в правом нижнем углу
    new_arry[A][B] = A;
    new_arry[A][B + 1] = B;
    new_arry[A + 1][B] = C;
    new_arry[A + 1][B + 1] = D;

    cout << "расширенная матрица:" << endl;
    displayMatrix(new_arry, r, c);

    // поиск и удаление строк с нулями
    int count = 0;
    int* zeroRows = findZeroRows(new_arry, r, c, count);

    cout << "найдено " << count << " строк с нулями: ";
    for (int i = 0; i < count; ++i) {
        cout << zeroRows[i] << " ";
    }
    cout << endl;

    // удаление строк, содержащих нули
    for (int i = count - 1; i >= 0; --i) {
        removeMatrixRow(new_arry, r, c, zeroRows[i]);
    }

    cout << "финальная матрица после удаления строк с нулями:" << endl;
    displayMatrix(new_arry, r, c);

    // освобождение памяти
    free(zeroRows);
    for (int i = 0; i < r; ++i) {
        free(new_arry[i]);
    }
    free(new_arry);
}

int* findZeroRows(int** arr, int rows, int cols, int& count) {
    int* zeroRows = NULL;
    count = 0;

    // поиск по строкам и столбцам
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (arr[i][j] == 0) {

                ++count;

                if (zeroRows == NULL) {
                    zeroRows = (int*)malloc(count * sizeof(int));
                }
                else {
                    zeroRows = (int*)realloc(zeroRows, count * sizeof(int));
                }
                zeroRows[count - 1] = i;
                break;
            }
        }
    }

    return zeroRows;
}


void removeMatrixRow(int**& arr, int& rows, int cols, int rowToDelete) {

    if (rowToDelete < 0 || rowToDelete >= rows) {
        return;
    }
    free(arr[rowToDelete]);

    // cдвигаем указатели строки 
    for (int i = rowToDelete; i < rows - 1; ++i) {
        arr[i] = arr[i + 1];
    }
    rows--;
    arr = (int**)realloc(arr, rows * sizeof(int*));
}

// вывод
void displayMatrix(int** arr, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            cout << arr[i][j] << "\t";
        }
        cout << endl;
    }
}

void processPointers() {
    cout << endl << "указатели" << endl;
    int valueA, valueB;
    cout << "введите a ";
    cin >> valueA;
    cout << "введите b ";
    cin >> valueB;

    int* a = new int(valueA);
    int* b = new int(valueB);
    cout << "начальные a " << *a << " b " << *b << endl;
    *a = *a * 2;
    cout << "после удвоения a " << *a << endl;

    swapValues(a, b);
    cout << "после обмена a " << *a << ", b " << *b << endl;


}


void swapValues(int*& a, int*& b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
