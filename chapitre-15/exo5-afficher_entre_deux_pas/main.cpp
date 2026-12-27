#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    long long pasSimulation, pasAffichage;
    if (!(cin >> pasSimulation >> pasAffichage)) return 0;

    long long N;
    cin >> N;

    vector<long long> positions;
    for (long long i = 0; i < N; i++) {
        long long p;
        cin >> p;
        positions.push_back(p);
    }

    if (N < 2) {
        cout << "IMAGES 0\n";
        cout << "SANS INTERPOLATION 0\n";
        return 0;
    }

    long long sansInterpolation = 0;
    for (long long i = 1; i < N; i++) {
        long long ecart = positions[i] - positions[i - 1];
        if (ecart < 0) ecart = -ecart;
        if (ecart > sansInterpolation) sansInterpolation = ecart;
    }

    long long fin = (N - 1) * pasSimulation;
    long long images = 0;

    for (long long i = 0; ; i++) {
        long long instant = i * pasAffichage;
        if (instant >= fin) break;

        long long pas = instant / pasSimulation;
        long long fraction = (instant % pasSimulation) * 1000 / pasSimulation;

        long long depart = positions[pas];
        long long arrivee = positions[pas + 1];
        long long affichee = depart + (arrivee - depart) * fraction / 1000;

        cout << i << ' ' << instant << ' ' << fraction << ' ' << affichee << '\n';
        images++;
    }

    cout << "IMAGES " << images << '\n';
    cout << "SANS INTERPOLATION " << sansInterpolation << '\n';

    return 0;
}