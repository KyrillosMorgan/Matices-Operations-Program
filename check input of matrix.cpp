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
