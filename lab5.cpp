#include <iostream>
#include <cmath>
using namespace std;



bool validDouble (double x) {
    return !cin.fail();
}

bool validNatural(int x) {
    return (!cin.fail() && x > 0);
}

long long fact(int x) {
    long long f = 1;
    for (int i = 1; i <= x; i++)
        f *= i;
    return f;    
}

void task1() {
    double r;
    int n;
    cout << "task1 \n";
    cout << "Введіть радіус: \n";
    cin >> r;
    
    if (!validDouble(r) || r <= 0) {
        cout << "Некоректне значення радіусу! \n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
}

cin.ignore(1000, '\n');
    
    cout << "Введіть кількість точок: \n";
    cin >> n;

if (!validNatural(n)) {
    cout << "Некоректне значення! \n";
    cin.clear();
    cin.ignore(1000, '\n');
    return;
}

int count = 0;
float eps = 1e-9;

for (int i = 1; i <= n; i++) {
    double x, y;
    cout << "Точка номер " << i << "\n Введіть значення x, y: ";
    cin >> x >> y;
    
    if (!validDouble(x) || !validDouble(y)) {
        cout << "Некоректні координати! \n";
        cin.clear();
        cin.ignore(1000, '\n');
        continue;
    }
    
    bool at_upper_right = (-r < x && x <= 0) && (0 < y && y <= r);
    double dist2 = pow(x + r, 2) + pow(y, 2);
    bool outside_circle = dist2 > pow(r, 2) + eps;
    
    bool in_triangle = false;
    {
        double Ax = -2 * r, Ay = 0;
        double Bx = -r, By = 0;
        double Cx = -r, Cy = -r;
        
        double v0x = Bx - Ax, v0y = By - Ay;
        double v1x = Cx - Ax, v1y = Cy - Ay;
        double v2x = x - Ax, v2y = y - Ay;
        
        double det = v0x * v1y - v1x * v0y;
        
        if (fabs(det) > eps) {
            double u = (v2x * v1y - v1x * v2y) / det;
            double v = (v0x * v2y - v2x * v0y) / det;
            in_triangle = (u >= -eps) && (v >= - eps) && (u + v <= 1 + eps);
        }
    }
    
    if (in_triangle || (at_upper_right && outside_circle)) {
        cout << "Точка належить фігурі \n" ;
        count ++;
    } 
    
    else {
        cout << "Точка не належить фігурі \n";
    }
}

cout << "Кількість точок у фігурі: " << count << endl;
}

void task2() {
    cout << "task2 \n";
    
    double x;
    int n;
    
    cout << "Введіть x = ";
    cin >> x;
    cout << "Введіть n = ";
    cin >> n;
    
    if (!validDouble(x) || !validNatural(n)) {
        cout << "Некоректні дані! \n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    
    double sum = 0;
    
    for (int k = 1; k <= n; k++) {
        double elem = pow(-1, k) * pow(-1 + cos(x), k) / k;
        sum -=elem;
        
        if (k % 3 == 0)
            cout << "elem[" << k << "] = " << elem << endl;
    }
    
    cout << "Сума = " << sum << endl;
}

void task3() {
    cout << "task3 \n";
    
    int x;
    double eps = 1e-10;
    
    cout << "Введіть x ( натуральне число >= 1 ): \n ";
    cin >> x;
    if (!validNatural(x)) {
        cout << "Некоректне число! \n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    
    long long xf = fact(x);
    double sum = 0;
    int n = 1;
    double u = 0;
    
    while (true) {
        u = pow(n + 2, 3) / (xf * pow(2, 2 * n + 1));
        
        if (fabs(u) < eps)
            break;
            
        cout << "u[" << n << "] = " << u << endl;
        
        sum += u;
        n++;
    }
    
    cout << "Останній член u = " << u;
    cout << "\n Сума = " << sum << endl;
}

int main() {
    int menu;
    
    do {
        cout << "Виберіть номер завдання (1 - 3) \n" ;
        cout << "Для виходу введіть -1 \n";
        
        cin >> menu;
        
        if (!cin) {
            cout << "Помилка вводу! \n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        
        switch (menu) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case -1: cout << "Вихід... \n"; break;
            default: cout << "Невірний пункт меню! \n";
        }
    } while (menu != -1);
}