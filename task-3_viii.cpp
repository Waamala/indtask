#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <queue>

using namespace std;

// ============================================================
// ДКА для L1 ∩ L2 = a*(a + b+)
// Состояния: 0 (начальное), 1 (допускающее: a+), 
//            2 (допускающее: a*b+), 3 (тупик)
// ============================================================
// Переходы:
// 0 -a-> 1, 0 -b-> 2
// 1 -a-> 1, 1 -b-> 2
// 2 -a-> 3, 2 -b-> 2
// 3 -a,b-> 3
// ============================================================

int dka_intersect_delta[4][2];
bool dka_intersect_final[4];

void init_dka_intersect() {
    // Состояние 0: начало
    dka_intersect_delta[0][0] = 1; // a
    dka_intersect_delta[0][1] = 2; // b
    dka_intersect_final[0] = false;

    // Состояние 1: a+ (допускающее)
    dka_intersect_delta[1][0] = 1; // a
    dka_intersect_delta[1][1] = 2; // b
    dka_intersect_final[1] = true;

    // Состояние 2: a*b+ (допускающее)
    dka_intersect_delta[2][0] = 3; // a -> тупик
    dka_intersect_delta[2][1] = 2; // b
    dka_intersect_final[2] = true;

    // Состояние 3: тупик
    dka_intersect_delta[3][0] = 3;
    dka_intersect_delta[3][1] = 3;
    dka_intersect_final[3] = false;
}

bool recognize_dka_intersect(const string& s) {
    int state = 0;
    for (char c : s) {
        int symbol = (c == 'a') ? 0 : 1;
        state = dka_intersect_delta[state][symbol];
    }
    return dka_intersect_final[state];
}

// ============================================================
// ε-НКА для L1^R = (bb)*(a+b)b*a*
// Состояния: 0..7, допускающее: 7
// ============================================================
// Переходы (delta[state][symbol], symbol: 0=ε, 1=a, 2=b):
// 0 -ε-> {1}
// 1 -ε-> {4}, 1 -b-> {2}
// 2 -b-> {3}
// 3 -ε-> {1}
// 4 -a-> {5}, 4 -b-> {5}
// 5 -ε-> {6}
// 6 -ε-> {7}, 6 -b-> {6}
// 7 -ε-> {7} (допускающее), 7 -a-> {7}
// ============================================================

vector<set<int>> nka_delta[8];

void init_nka_L1R() {
    for (int i = 0; i < 8; i++)
        for (int s = 0; s < 3; s++)
            nka_delta[i].push_back(set<int>());

    nka_delta[0][0] = {1};           // 0 -ε-> 1
    nka_delta[1][0] = {4};           // 1 -ε-> 4
    nka_delta[1][2] = {2};           // 1 -b-> 2
    nka_delta[2][2] = {3};           // 2 -b-> 3
    nka_delta[3][0] = {1};           // 3 -ε-> 1
    nka_delta[4][1] = {5};           // 4 -a-> 5
    nka_delta[4][2] = {5};           // 4 -b-> 5
    nka_delta[5][0] = {6};           // 5 -ε-> 6
    nka_delta[6][0] = {7};           // 6 -ε-> 7
    nka_delta[6][2] = {6};           // 6 -b-> 6
    nka_delta[7][0] = {7};           // 7 -ε-> 7
    nka_delta[7][1] = {7};           // 7 -a-> 7
}

// Вычисление ε-замыкания
set<int> epsilon_closure(const set<int>& states) {
    set<int> closure = states;
    queue<int> q;
    for (int s : states) q.push(s);

    while (!q.empty()) {
        int curr = q.front(); q.pop();
        for (int next : nka_delta[curr][0]) { // ε-переходы
            if (closure.find(next) == closure.end()) {
                closure.insert(next);
                q.push(next);
            }
        }
    }
    return closure;
}

bool recognize_nka_L1R(const string& s) {
    set<int> current_states = epsilon_closure({0});

    for (char c : s) {
        int symbol = (c == 'a') ? 1 : 2;
        set<int> next_states;

        for (int state : current_states) {
            for (int next : nka_delta[state][symbol]) {
                next_states.insert(next);
            }
        }
        current_states = epsilon_closure(next_states);

        if (current_states.empty()) return false;
    }

    // Проверяем, есть ли допускающее состояние (7)
    return current_states.find(7) != current_states.end();
}

// ============================================================
// Главная функция
// ============================================================

int main() {
    setlocale(LC_ALL, "RUSSIAN");
    init_dka_intersect();
    init_nka_L1R();

    string word;
    cout << "========================================" << endl;
    cout << "  Задание 3, Вариант 10" << endl;
    cout << "  L1 = a*b*(a+b)(bb)*, L2 = a*(aa+b)*" << endl;
    cout << "========================================" << endl;
    cout << "Введите слово над алфавитом {a, b} (или 'q' для выхода): ";

    while (cin >> word && word != "q") {
        // Проверка алфавита
        bool valid = true;
        for (char c : word) {
            if (c != 'a' && c != 'b') {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Ошибка: символ вне алфавита {a, b}." << endl;
        } else {
            bool in_intersect = recognize_dka_intersect(word);
            bool in_L1R = recognize_nka_L1R(word);

            cout << "Слово: \"" << word << "\"" << endl;
            cout << "  L1 ∩ L2 (ДКА): " 
                 << (in_intersect ? "ПРИНАДЛЕЖИТ" : "НЕ принадлежит") << endl;
            cout << "  L1^R (ε-НКА):  " 
                 << (in_L1R ? "ПРИНАДЛЕЖИТ" : "НЕ принадлежит") << endl;
        }
        cout << "\nВведите следующее слово (или 'q'): ";
    }

    return 0;
}