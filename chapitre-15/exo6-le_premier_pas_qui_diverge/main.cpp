#include <iostream>

using namespace std;

int main() {
    long long tolerance, N;
    if (!(cin >> tolerance >> N)) return 0;

    long long premier = 0;
    long long divergents = 0;
    long long ecartFinal = 0;

    for (long long pas = 1; pas <= N; pas++) {
        long long original, rejeu;
        cin >> original >> rejeu;

        long long ecart = original - rejeu;
        if (ecart < 0) ecart = -ecart;

        ecartFinal = ecart;

        if (ecart > tolerance) {
            cout << pas << ' ' << original << ' ' << rejeu << ' ' << ecart << '\n';
            divergents++;
            if (premier == 0) premier = pas;
        }
    }

    cout << "PREMIER " << premier << '\n';
    cout << "DIVERGENTS " << divergents << '\n';
    cout << "ECART FINAL " << ecartFinal << '\n';

    return 0;
}