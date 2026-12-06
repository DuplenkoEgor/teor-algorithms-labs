#include <iostream>
using namespace std;

const int MAXN = 15000;

int startArr[MAXN], endArr[MAXN];

int main() {
// Читання і перетворення на відрізки
    int n, stop;
    cin >> n >> stop;

    int m = 0;
    for (int i = 0; i < n; i++) {
        int x, t;
        cin >> x >> t;
        if (x + t <= stop) {
            startArr[m] = x;
            endArr[m] = x + t;
            m++;
        }
    }
// Сортування за кінцем
    for (int i = 1; i < m; i++) 
    {
        int keyS = startArr[i];
        int keyE = endArr[i];
        int j = i - 1;
        while (j >= 0 && endArr[j] > keyE) {
            startArr[j + 1] = startArr[j];
            endArr[j + 1] = endArr[j];
            j--;
        }
        startArr[j + 1] = keyS;
        endArr[j + 1] = keyE;
    }
// Жадібний вибір
    int count = 0;
    int lastEnd = 0;
    for (int i = 0; i < m; i++) {
        if (startArr[i] >= lastEnd) {
            count++;
            lastEnd = endArr[i];
        }
    }

    cout << count << endl;
    return 0;
}