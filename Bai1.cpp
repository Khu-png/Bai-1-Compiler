#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <cctype>

using namespace std;

// Chuyen chuoi ve chu thuong
string toLower(const string &s) {
    string res = s;
    transform(res.begin(), res.end(), res.begin(), ::tolower);
    return res;
}

// Kiem tra mot tu co phai stopword khong
bool isStopword(const string &word, const set<string> &stopwords) {
    return stopwords.find(word) != stopwords.end();
}

// Tach tu theo khoang trang va dau cau
vector<string> splitWords(const string &line) {
    vector<string> words;
    string word;
    for (char c : line) {
        if (isalpha(c)) {       // Neu la chu cai
            word += c;
        } else if (!word.empty()) { // Neu gap ky tu khac va co tu dang luu
            words.push_back(word);  // Them tu vao vector
            word.clear();           // Xoa de bat dau tu moi
        }
    }
    if (!word.empty()) words.push_back(word); // Them tu cuoi neu con tu
    return words;
}

int main() {
    ifstream ftext("alice30.txt");   // Mo file van ban
    ifstream fstop("stopw.txt");    // Mo file stopwords

    if (!ftext || !fstop) {         // Kiem tra file mo thanh cong hay khong
        cerr << "Khong mo duoc file!" << endl;
        return 1;
    }

    // Doc stopwords vao set
    set<string> stopwords;
    string s;
    while (fstop >> s) {
        stopwords.insert(toLower(s)); // Chuyen ve chu thuong va them vao set
    }
    fstop.close();

    map<string, set<int>> index; // map luu tu -> tap cac so dong
    string line;
    int lineNumber = 0;

    // Doc tung dong trong file van ban
    while (getline(ftext, line)) {
        lineNumber++;
        vector<string> words = splitWords(line); // Tach cac tu trong dong
        for (string w : words) {
            w = toLower(w); // Chuyen tu ve chu thuong
            if (!isStopword(w, stopwords)) {
                index[w].insert(lineNumber); // Them so dong vao set cua tu
            }
        }
    }
    ftext.close();

    // In ket qua bang chi dan
    for (const auto &p : index) {
        cout.width(10);
        cout << left << p.first;  // In tu
        bool first = true;
        for (int num : p.second) { // In danh sach so dong
            if (!first) cout << ", ";
            cout << num;
            first = false;
        }
        cout << endl;
    }

    return 0;
}

