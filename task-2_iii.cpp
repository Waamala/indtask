#include <iostream>
#include <string>
#include <vector>
#include <set>

using namespace std;

// ============================================================
// НКА M_1^{ND} для слова w1 = "000"
// Состояния: 0 (начальное), 1, 2, 3 (финальное)
// ============================================================

// delta[state][symbol] = множество следующих состояний
vector<set<int>> nka_delta[4];

void init_nka_000() {
    for (int i = 0; i < 4; i++)
        for (int s = 0; s <= 5; s++)
            nka_delta[i].push_back(set<int>());

    // q0: по 0 -> {q0, q1}, по остальным -> {q0}
    nka_delta[0][0] = { 0, 1 };
    for (int s = 1; s <= 5; s++) nka_delta[0][s] = { 0 };

    // q1: по 0 -> {q2}
    nka_delta[1][0] = { 2 };

    // q2: по 0 -> {q3}
    nka_delta[2][0] = { 3 };

    // q3: финальное, переходов нет (клон умирает)
}

// Подсчёт вхождений "000" через НКА
int count_nka_000(const string& s) {
    set<int> states = { 0 }; // начальное состояние
    int count = 0;

    for (char c : s) {
        int symbol = c - '0';
        if (symbol < 0 || symbol > 5) continue;

        set<int> new_states;
        for (int state : states) {
            for (int ns : nka_delta[state][symbol]) {
                new_states.insert(ns);
            }
        }
        states = new_states;

        // Если клон достиг финального состояния q3 — вхождение найдено
        if (states.count(3)) {
            count++;
            states.erase(3); // клон в q3 умирает (переходов нет)
            // Клон в q0 продолжает "угадывать" начало следующего вхождения
        }
    }
    return count;
}

// ============================================================
// ДКА M_4^{D} для слова w4 = "3334"
// Состояния: p0 (начальное), p1, p2, p3, p4 (финальное)
// ============================================================

int dka_delta[5][6]; // [state][symbol]

void init_dka_3334() {
    // p0
    for (int s = 0; s <= 5; s++) dka_delta[0][s] = 0;
    dka_delta[0][3] = 1;

    // p1
    for (int s = 0; s <= 5; s++) dka_delta[1][s] = 0;
    dka_delta[1][3] = 2;

    // p2
    for (int s = 0; s <= 5; s++) dka_delta[2][s] = 0;
    dka_delta[2][3] = 3;

    // p3: по 3 -> p3 (петля), по 4 -> p4
    for (int s = 0; s <= 5; s++) dka_delta[3][s] = 0;
    dka_delta[3][3] = 3;
    dka_delta[3][4] = 4;

    // p4 (финальное): по 3 -> p1, по остальным -> p0
    for (int s = 0; s <= 5; s++) dka_delta[4][s] = 0;
    dka_delta[4][3] = 1;
}

// Подсчёт вхождений "3334" через ДКА
int count_dka_3334(const string& s) {
    int state = 0; // начальное состояние p0
    int count = 0;

    for (char c : s) {
        int symbol = c - '0';
        if (symbol < 0 || symbol > 5) continue;

        state = dka_delta[state][symbol];

        if (state == 4) { // финальное состояние
            count++;
            state = 0; // сброс (для "3334" перекрывающихся вхождений нет)
        }
    }
    return count;
}

// ============================================================
// Подсчёт вхождений произвольной подстроки (эквивалент ДКА)
// ============================================================

int count_substring(const string& s, const string& w) {
    int count = 0;
    size_t pos = 0;
    while ((pos = s.find(w, pos)) != string::npos) {
        count++;
        pos++; // учёт перекрывающихся вхождений
    }
    return count;
}

// ============================================================
// Главная функция
// ============================================================

int main() {
    setlocale(LC_ALL, "RUSSIAN");
    init_nka_000();
    init_dka_3334();

    string s;
    cout << "========================================" << endl;
    cout << "  Подсчёт вхождений слов из A = {000, 010, 221, 3334, 0110}" << endl;
    cout << "========================================" << endl;
    cout << "Введите строку над алфавитом {0, 1, 2, 3, 4, 5}: ";
    cin >> s;

    // Проверка алфавита
    for (char c : s) {
        if (c < '0' || c > '5') {
            cout << "Ошибка: символ '" << c << "' вне алфавита {0,1,2,3,4,5}." << endl;
            return 1;
        }
    }

    cout << "\nРезультаты подсчёта вхождений:" << endl;
    cout << "------------------------------" << endl;

    // w1 = "000" — через НКА M_1^{ND}
    int count_000 = count_nka_000(s);
    cout << "000  : " << count_000 << "  (НКА M_1^{ND})" << endl;

    // w2 = "010"
    int count_010 = count_substring(s, "010");
    cout << "010  : " << count_010 << endl;

    // w3 = "221"
    int count_221 = count_substring(s, "221");
    cout << "221  : " << count_221 << endl;

    // w4 = "3334" — через ДКА M_4^{D}
    int count_3334 = count_dka_3334(s);
    cout << "3334 : " << count_3334 << "  (ДКА M_4^{D})" << endl;

    // w5 = "0110"
    int count_0110 = count_substring(s, "0110");
    cout << "0110 : " << count_0110 << endl;

    cout << "------------------------------" << endl;

    return 0;
}