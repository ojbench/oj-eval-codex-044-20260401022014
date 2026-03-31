#include <string>
#include <cstring>
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;

class mystring {
private:
    char *ch = nullptr;
    int len = 0;

public:
    mystring() : ch(nullptr), len(0) {}

    mystring(int _len, int c) : ch(nullptr), len(0) {
        if (_len > 0) {
            len = _len;
            ch = new char[len];
            for (int i = 0; i < len; ++i) ch[i] = static_cast<char>(c);
        }
    }

    mystring(string &c) : ch(nullptr), len(0) {
        len = static_cast<int>(c.length());
        if (len > 0) {
            ch = new char[len];
            for (int i = 0; i < len; ++i) ch[i] = c[i];
        }
    }

    // copy constructor
    mystring(const mystring &other) : ch(nullptr), len(other.len) {
        if (len > 0) {
            ch = new char[len];
            memcpy(ch, other.ch, len);
        }
    }

    // move constructor
    mystring(mystring &&other) noexcept : ch(other.ch), len(other.len) {
        other.ch = nullptr;
        other.len = 0;
    }

    ~mystring() {
        delete[] ch;
        ch = nullptr;
        len = 0;
    }

    // copy assignment
    mystring &operator=(const mystring &other) {
        if (this == &other) return *this;
        delete[] ch;
        len = other.len;
        ch = nullptr;
        if (len > 0) {
            ch = new char[len];
            memcpy(ch, other.ch, len);
        }
        return *this;
    }

    // assignment from std::string
    mystring &operator=(const string &s) {
        delete[] ch;
        len = (int)s.length();
        ch = nullptr;
        if (len > 0) {
            ch = new char[len];
            for (int i = 0; i < len; ++i) ch[i] = s[i];
        }
        return *this;
    }

    // index access, return char, if out of bound return '\0'
    char operator[](int idx) const {
        if (idx < 0 || idx >= len) return '\0';
        return ch[idx];
    }

    // comparison operator < as specified: lexicographical; if equal prefix then compare length
    bool operator<(const mystring &rhs) const {
        int n = min(len, rhs.len);
        for (int i = 0; i < n; ++i) {
            if (ch[i] != rhs.ch[i]) return ch[i] < rhs.ch[i];
        }
        return len < rhs.len;
    }

    // ADD: append another mystring to this
    void ADD(const mystring &rhs) {
        int newlen = len + rhs.len;
        if (newlen == 0) return; // both empty
        char *nch = nullptr;
        if (newlen > 0) {
            nch = new char[newlen];
            if (len > 0) memcpy(nch, ch, len);
            if (rhs.len > 0) memcpy(nch + len, rhs.ch, rhs.len);
        }
        delete[] ch;
        ch = nch;
        len = newlen;
    }

    // out: print without newline
    void out() const {
        for (int i = 0; i < len; ++i) cout << ch[i];
    }

    int get_len() const { return len; }
};

// Allow implicit construction from std::string via mystring(string&)

string str_in1, str_in2;
int n, id;
int main() {

    if (!(cin >> id)) return 0;
    if (id == 1) {
        mystring str1(100, 'a');
        str1.out();
        puts("");
        // cout << str1 << endl;
    } else if (id == 2) {
        cin >> str_in1;
        mystring str2 = str_in1;
        cin >> n;
        for (int i = 0, x; i < n; ++i) {
            cin >> x;
            cout << str2[x] << "\n";
        }
    } else if (id == 3) {
        cin >> str_in1 >> str_in2;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        cout << (int)(str2 < str3) << "\n";
    } else if (id == 4) {
        cin >> str_in1 >> str_in2;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        str2.ADD(str3);
        str2.out();
        puts("");
        // cout << str2 << endl;
    } else {
        cin >> str_in1 >> str_in2;
        mystring str2 = str_in1;
        mystring str3 = str_in2;
        cin >> n;
        for (int i = 0, x; i < n; ++i) {
            cin >> x;
            cout << str3[x] << "\n";
        }
        cout << str2.get_len() << " " << str3.get_len() << "\n";
        cout << (int)(str2 < str3) << "\n";
        str2.ADD(str3);
        str2.out();
        puts("");
        // cout << str2 << endl;
        cout << str2.get_len() << "\n";
    }
    return 0;
}
