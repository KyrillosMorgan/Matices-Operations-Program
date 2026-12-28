#define stack 1
#define COLORS 1

#define switch(o) cout << GREEN; switch(o)
#define domain_error(x) domain_error(RED+x+NOCOL); cout << NOCOL
#define break cout << NOCOL;break
const std::string RED (COLORS ? "\x1b[31m" : "");
const std::string GREEN (COLORS ? "\x1b[32m" : "");
const std::string NOCOL (COLORS ? "\x1b[0m" : "");

inline std::string complexToString(Complex c) {
    std::string s = "";
    bool R=fabs(c.getReal()) > EPS;
    bool I=fabs(c.getImag()) > EPS;
    if (R) s += formatFloat(c.getReal());
    if ((I && R)||(c.getImag() < -EPS)) s += (c.getImag() > 0 ? "+" : "-");
    if (I) s += (fabs(fabs(c.getImag())-1)>EPS ? formatFloat(fabs(c.getImag())) : "") +"i";
    if (s == "") s = "0";
    return s;
}

inline void printM(Matrix m) {
    if (stack) {
        int rows=m.getRows();
        int cols=m.getColumns();
        vector<int> maxlen(cols, 0);
        std::vector<std::vector<std::string>> out(rows);
        cout<<'[';
        for (int i=0;i<rows;i++){
            for (int j=0;j<cols;j++) {
                out[i].push_back(complexToString(m.getElement(i,j)));
                if (out[i][j].size()>maxlen[j]) maxlen[j]=out[i][j].size();
            }
        }
        for (int i=0;i<rows;i++){
            for (int j=0;j<cols;j++) {
                cout << std::string(maxlen[j]-out[i][j].size(),' ') << out[i][j];
                if (j!=cols-1) cout << ' ';
            }
            if(i!=rows-1) cout << ';';
        }
        cout<<']';
    }
    else {
        int rows = m.getRows();
        int cols = m.getColumns();
        cout<<'[';
            for (int i=0;i<rows;i++){
                for (int j=0;j<cols;j++) {
                    cout << complexToString(m.getElement(i,j));
                    if (j!=cols-1) cout << ' ';
                }
                if(i!=rows-1) cout<<';';
            }
    cout<<']';
    }
}