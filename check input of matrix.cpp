#include <iostream>
#include <string>
#include <sstream>
using namespace std;

bool isNumber(string s) {
    stringstream ss(s);
    float x;
    char extra;
    if (!(ss >> x)) return false;
    if (ss >> extra) return false;
    return true;
}

bool isElement(string s) {
    if (s.empty()) return false;
    if (s[s.length() - 1] != 'i') return isNumber(s);

    string body = s.substr(0, s.length() - 1);
    for (int k = (int)body.length() - 1; k > 0; k--) {
        if ((body[k] == '+' || body[k] == '-') &&
            body[k - 1] != 'e' && body[k - 1] != 'E') {
            string re = body.substr(0, k);
            string im = body.substr(k);
            return isNumber(re) && (im == "+" || im == "-" || isNumber(im));
        }
    }
    return body == "" || body == "+" || body == "-" || isNumber(body);
}

bool checkInput(string s) {
    int rows = 0;
    int cols = 0;
    if (s.length() < 2) return false;
    if (s[0] != '[' || s[s.length() - 1] != ']') return false;

    string inside = s.substr(1, s.length() - 2);
    if (inside.empty()) return false;
    if (inside[inside.length() - 1] == ';') return false;

    stringstream all(inside);
    string row;
    while (getline(all, row, ';')) {
        stringstream words(row);
        string word;
        int count = 0;
        while (words >> word) {
            if (!isElement(word)) return false;
            count++;
        }
        if (count == 0 || count > 100) return false;
        if (rows == 0) cols = count;
        else if (count != cols) return false;
        rows++;
        if (rows > 100) return false;
    }
    return true;
}

int main() {
    cout << checkInput("") << endl;   // put the matrix here
    return 0;
}
