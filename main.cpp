#include <iostream> // Для ввода/вывода через консоль (cin, cout)
#include <cstring>  // Для работы со строками (char[]) 

using namespace std;

void deleteMassive(float **p, int d)
{
    for (int i = 0; i < d; ++i) delete [] *(p + i);
    delete [] p;
    
    return;
}

void inputData(float **p, int d, int h)
{
    string str;
    
    for (int i = 0; i < d; ++i) {
        cout << "Day " << i + 1 << ": ";
        
        for (int j = 0; j < h; ++j) {
            cin >> *(*(p + i) + j);
            if (cin.fail()) throw "Incorrect enter data!";
        }

        getline(cin, str);
        if (!str.empty()) throw "Incorrect enter data!\n";
    }
    
    return;
}

float overallAverage(float **p, int d, int h)
{
    float ave = 0;

    for (int i = 0; i < d; ++i) {
        for (int j = 0; j < h; ++j) {
            ave += *(*(p + i) + j); // Находим сумму всех значений
        }
    }
    ave /= (d * h); // Делим на кол-во значений и получаем среднее значение

    return ave;
}

float dayAverage(float* row, int h)
{
    float ave = 0;

    for (int i = 0; i < h; ++i) {
        ave += *(row + i); //Сумма всех температур за день
    }
    ave /= h; // Находим среднюю температуру за день
    
    return ave;
}

void showHotDays(float** p, int d, int h, float overall_average)
{
    float ave = 0;

    cout << "Hot days:\n";
    for (int i = 0; i < d; ++i) {
        ave = dayAverage(*(p + i), h);
        if (overall_average < ave) cout << "Day " << i + 1 << " (average = " << ave << ")\n";
    }

    return;
}

// --- Главная функция программы ---
int main()
{
    string str;
    int d = 0, h = 0;
    float ave;
    float **p;
    
    cout << "Enter number of days: ";

    cin >> d;
    getline(cin, str);
    if (!str.empty() || !d) {
        cout << "Incorrect enter data!\n";
        return 0;
    }
    
    cout << "Enter number of measurements per day: ";

    cin >> h;
    getline(cin, str);
    if (!str.empty() || !h) {
        cout << "Incorrect enter data!\n";
        return 0;
    }

    p = new float *[d]; // Выделяем память под адреса строк двумерного массива
    if (!p) {
        cout << "Memory not allocate!\n";
        return 0;
    }

    for (int i = 0; i < d; ++i) {
        *(p + i) = new float[h]; // Выделяем память под значения температур
        if (!*(p + i)) {
            for (int j = 0; j < i; ++j) delete [] *(p + j);
            delete [] p;
            return 0;
        }
    }

    try
    {
        inputData(p, d, h);
    }
    catch(const char *error)
    {
        cout << error;
        deleteMassive(p, d);
        return 0;
    }
    
    ave = overallAverage(p, d, h);
    
    cout << "\n" << "Overall average temperature: " << ave << "\n";
    
    showHotDays(p, d, h, ave);

    deleteMassive(p, d);
    return 0;
}
