// lab6.cpp: определяет точку входа для приложения.
#include "lab6.h"
#include <iostream>

using namespace std;

void matrix();
void pointers();

int* findZeroRows(int** arr, int rows, int cols, int& count);
void remove_row(int**& arr, int& rows, int cols, int rowDel);
void displayMatrix(int** arr, int rows, int cols);
void swapValues(int*& a, int*& b);

int main() {
    setlocale(LC_ALL, "");
    matrix();
    pointers();
    return 0;
}
void matrix() {
    cout << "обработка матрицы" << endl;

    // ввод с проверкой
    int** array = (int**)malloc(sizeof(int*) * 2);
    for (int i = 0; i < 2; i++) {
        array[i] = (int*)malloc(sizeof(int) * 2);
    }
    
    do {
        cout << "введите матрицу 2x2" << endl;
        cin >> array[0][0] >> array[0][1] >> array[1][0] >> array[1][1];

        if (array[0][0] < 0 || array[0][1] < 0) {
            cout << "ошибка, повторите ввод" << endl;
        }
    } while (array[0][0] < 0 || array[0][1] < 0);



    //  расширяем матрицу
    int r = 2 + array[0][0];
    int c = 2 + array[0][1];

    array = (int**)realloc(array, r * sizeof(int*));
    for (int i = 2; i < r; i++) {
        array[i] = (int*)malloc( c*sizeof(int));
    }
   
    // сохранение исходной матрицы в правом нижнем углу
    array[r-2][c-2] = array[0][0];
    array[r-2][c-1] = array[0][1];
    array[r-1][c-2] = array[1][0];
    array[r-1][c-1] = array[1][1];
    
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            if (i >= r - 2 and j >= c - 2) {}
            else {
                array[i][j] = i * array[r - 1][c - 2] + j * array[r - 1][c - 1];
            }
        }

    }

    cout << "расширенная матрица" << endl;
    displayMatrix(array, r, c);

    // поиск и удаление строк с нулями
    int count = 0;
    int* zeroRows = findZeroRows(array, r, c, count);

    cout << "найдено " << count << " строк с нулями  ";
    for (int i = 0; i < count; ++i) {
        cout << zeroRows[i] << " ";
    }
    cout << endl;

    // удаление строк, содержащих нули
    for (int i = count - 1; i >= 0; --i) {
        remove_row(array, r, c, zeroRows[i]);
    }

    cout << "финальная " << endl;
    displayMatrix(array, r, c);

    // освобождение памяти
    
    
    free(array);
    
    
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

void remove_row(int**& arr, int& rows, int cols, int r_del) {
    for (int i = r_del + 1; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            arr[i - 1][j] = arr[i][j];
        }
    }
    rows--;
    arr = (int**)realloc(arr, rows * cols * sizeof(int*));
}

// вывод
void displayMatrix(int** arr, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j =0; j < cols; ++j) {
            cout << arr[i][j] << "\t";
        }
        cout << endl;
    }
}

void pointers() {
    cout << endl << "указатели" << endl;
    int valA, valB;
    cout << "введите a ";
    cin >> valA;
    cout << "введите b ";
    cin >> valB;

    int* a = new int(valA);
    int* b = new int(valB);

    cout << "начальные a " << *a << " b " << *b << endl;
    *a *= 2;
    cout << "после удвоения a " << *a << endl;

    int t = *a;
    *a = *b;
    *b = t;

    cout << "после обмена a " << *a << ", b " << *b << endl;

    delete a;
    delete b;
}

