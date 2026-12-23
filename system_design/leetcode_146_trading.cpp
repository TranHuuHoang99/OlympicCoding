
#include <bits/stdc++.h>
using namespace std;


// ---- LeetCode helper types ----

namespace lc {

struct Json {
    enum Type { NUL, BOOL, NUM, STR, ARR } type = NUL;
    bool b = false;
    double d = 0;
    long long i = 0;
    bool isInt = false;
    string s;
    vector<Json> a;
};

struct Parser {
    istream &in;
    Parser(istream &in) : in(in) {}
    void skipWs() { while (in && isspace((unsigned char)in.peek())) in.get(); }
    Json parse() {
        skipWs();
        int c = in.peek();
        if (c == EOF) return Json();
        if (c == '[') return parseArr();
        if (c == '"') return parseStr();
        if (c == 't' || c == 'f') return parseBool();
        if (c == 'n') { for (int k = 0; k < 4; k++) in.get(); return Json(); }
        return parseNum();
    }
    Json parseArr() {
        Json j; j.type = Json::ARR;
        in.get();
        skipWs();
        if (in.peek() == ']') { in.get(); return j; }
        while (true) {
            j.a.push_back(parse());
            skipWs();
            int c = in.get();
            if (c == ']' || c == EOF) break;
        }
        return j;
    }
    Json parseStr() {
        Json j; j.type = Json::STR;
        in.get();
        while (true) {
            int c = in.get();
            if (c == EOF) break;
            if (c == '"') break;
            if (c == '\\') {
                int e = in.get();
                switch (e) {
                    case 'n': j.s.push_back('\n'); break;
                    case 't': j.s.push_back('\t'); break;
                    case 'r': j.s.push_back('\r'); break;
                    case 'b': j.s.push_back('\b'); break;
                    case 'f': j.s.push_back('\f'); break;
                    case 'u': {
                        int v = 0;
                        for (int k = 0; k < 4; k++) {
                            int h = in.get();
                            v <<= 4;
                            if (h >= '0' && h <= '9') v |= h - '0';
                            else if (h >= 'a' && h <= 'f') v |= h - 'a' + 10;
                            else if (h >= 'A' && h <= 'F') v |= h - 'A' + 10;
                        }
                        if (v < 128) j.s.push_back((char)v);
                        else if (v < 2048) { j.s.push_back((char)(0xC0 | (v >> 6))); j.s.push_back((char)(0x80 | (v & 0x3F))); }
                        else { j.s.push_back((char)(0xE0 | (v >> 12))); j.s.push_back((char)(0x80 | ((v >> 6) & 0x3F))); j.s.push_back((char)(0x80 | (v & 0x3F))); }
                        break;
                    }
                    default: j.s.push_back((char)e);
                }
            } else {
                j.s.push_back((char)c);
            }
        }
        return j;
    }
    Json parseBool() {
        Json j; j.type = Json::BOOL;
        j.b = (in.get() == 't');
        for (int k = 0; k < 3; k++) in.get();
        return j;
    }
    Json parseNum() {
        Json j; j.type = Json::NUM;
        string t;
        while (true) {
            int c = in.peek();
            if (c == EOF || c == ',' || c == ']' || c == '}' || isspace(c)) break;
            t.push_back((char)in.get());
        }
        if (t.find('.') != string::npos || t.find('e') != string::npos || t.find('E') != string::npos) {
            j.d = stod(t); j.isInt = false; j.i = (long long)j.d;
        } else {
            j.i = stoll(t); j.isInt = true; j.d = (double)j.i;
        }
        return j;
    }
};

inline bool hasNext(istream &in) {
    while (in && isspace((unsigned char)in.peek())) in.get();
    return in.peek() != EOF;
}

inline Json read(istream &in) {
    Parser p(in);
    return p.parse();
}

inline int asInt(const Json &j) {
    if (j.type == Json::BOOL) return j.b ? 1 : 0;
    if (j.type == Json::NUM) return j.isInt ? (int)j.i : (int)j.d;
    if (j.type == Json::STR) return atoi(j.s.c_str());
    return 0;
}
inline long long asLong(const Json &j) { return j.isInt ? j.i : (long long)j.d; }
inline double asDouble(const Json &j) { return j.type == Json::NUM ? j.d : 0.0; }
inline bool asBool(const Json &j) {
    if (j.type == Json::BOOL) return j.b;
    if (j.type == Json::NUM) return j.isInt ? j.i != 0 : j.d != 0;
    return false;
}
inline string asString(const Json &j) { return j.type == Json::STR ? j.s : ""; }
inline char asChar(const Json &j) { string s = asString(j); return s.empty() ? ' ' : s[0]; }

inline vector<int> asIntVec(const Json &j) {
    vector<int> r;
    for (const auto &x : j.a) r.push_back(asInt(x));
    return r;
}
inline vector<long long> asLongVec(const Json &j) {
    vector<long long> r;
    for (const auto &x : j.a) r.push_back(asLong(x));
    return r;
}
inline vector<double> asDoubleVec(const Json &j) {
    vector<double> r;
    for (const auto &x : j.a) r.push_back(asDouble(x));
    return r;
}
inline vector<string> asStringVec(const Json &j) {
    vector<string> r;
    for (const auto &x : j.a) r.push_back(asString(x));
    return r;
}
inline vector<char> asCharVec(const Json &j) {
    vector<char> r;
    for (const auto &x : j.a) r.push_back(x.type == Json::STR ? asChar(x) : (char)asInt(x));
    return r;
}
inline vector<bool> asBoolVec(const Json &j) {
    vector<bool> r;
    for (const auto &x : j.a) r.push_back(asBool(x));
    return r;
}
inline vector<vector<int>> asIntMat(const Json &j) {
    vector<vector<int>> r;
    for (const auto &x : j.a) r.push_back(asIntVec(x));
    return r;
}
inline vector<vector<long long>> asLongMat(const Json &j) {
    vector<vector<long long>> r;
    for (const auto &x : j.a) r.push_back(asLongVec(x));
    return r;
}
inline vector<vector<double>> asDoubleMat(const Json &j) {
    vector<vector<double>> r;
    for (const auto &x : j.a) r.push_back(asDoubleVec(x));
    return r;
}
inline vector<vector<string>> asStringMat(const Json &j) {
    vector<vector<string>> r;
    for (const auto &x : j.a) r.push_back(asStringVec(x));
    return r;
}
inline vector<vector<char>> asCharMat(const Json &j) {
    vector<vector<char>> r;
    for (const auto &x : j.a) r.push_back(asCharVec(x));
    return r;
}
inline vector<vector<bool>> asBoolMat(const Json &j) {
    vector<vector<bool>> r;
    for (const auto &x : j.a) r.push_back(asBoolVec(x));
    return r;
}

inline void print(int x) { cout << x; }
inline void print(long long x) { cout << x; }
inline void print(double x) { cout << fixed << setprecision(5) << x; }
inline void print(bool x) { cout << (x ? "true" : "false"); }
inline void print(const string &s) {
    cout << '"';
    for (char c : s) {
        if (c == '"' || c == '\\') cout << '\\';
        cout << c;
    }
    cout << '"';
}
inline void print(char c) { cout << '"' << c << '"'; }
template <typename T>
void print(const vector<T> &v) {
    cout << '[';
    for (size_t i = 0; i < v.size(); i++) {
        if (i) cout << ',';
        print(v[i]);
    }
    cout << ']';
}

} // namespace lc

// ---- LeetCode solution ----
class LRUCache {
private:
    struct node {
        int key;
        int value;
        int prev;
        int next;
        node(int _key, int _value, int _prev, int _next) {
            key = _key;
            value = _value;
            prev = _prev;
            next = _next;
        }
        node(void) {
            key = value = prev = next = -1;
        }
    };
    int m_capacity;
    int m_head;
    int m_tail;
    vector<node> m_node_vec;
    vector<int> m_idx_vec;
    unordered_map<int,int> m_umap; // second value store the index of ring buffer

    void _move2front(const int idx) {
        if (idx < 0 || idx >= m_capacity) return;
        if (idx == m_head) return;
        const int p = m_node_vec[idx].prev;
        const int n = m_node_vec[idx].next;
        if (p != -1) m_node_vec[p].next = n;
        if (n != -1) m_node_vec[n].prev = p;
        if (idx == m_tail) m_tail = p;
        m_node_vec[idx].prev = -1;
        m_node_vec[idx].next = m_head;
        if (m_head != -1) m_node_vec[m_head].prev = idx;
        m_head = idx;
    }

    void _push_front(const int idx) {
        if (idx < 0 || idx >= m_capacity) return;
        m_node_vec[idx].prev = -1;
        m_node_vec[idx].next = m_head;
        if (m_head != -1) m_node_vec[m_head].prev = idx;
        m_head = idx;
        if (m_tail == -1) m_tail = idx;
    }

    void _shell_jacking(const int idx, const int key, const int value) {
        if (idx < 0 || idx >= m_capacity) return;
        m_node_vec[idx].key = key;
        m_node_vec[idx].value = value;
    }
public:
    LRUCache(int capacity) : m_capacity(max(0, capacity)),
                             m_head(-1),
                             m_tail(-1)
    {
        if (capacity == 0) return;
        m_umap.reserve(capacity);
        m_idx_vec.reserve(capacity);
        m_node_vec.reserve(capacity);
        for (int i = capacity-1; i >= 0; i--) {
            m_idx_vec.emplace_back(i);
            m_node_vec.emplace_back(node());
        }
    }
    
    int get(int key) {
        const auto it = m_umap.find(key);
        if (it == m_umap.end()) return -1;
        const int idx = it->second;
        _move2front(idx);
        return m_node_vec[idx].value;   
    }
    
    void put(int key, int value) {
        const auto it = m_umap.find(key);
        if (it != m_umap.end()) {
            const int idx = it->second;
            _shell_jacking(idx, key, value);
            _move2front(idx);
            return;
        }
        int idx = -1;
        if (!m_idx_vec.empty()) {
            idx = m_idx_vec.back();
            m_idx_vec.pop_back();
            _shell_jacking(idx, key, value);
            _push_front(idx);
        } else {
            idx = m_tail;
            if (idx < 0) return;
            const int t_key = m_node_vec[idx].key;
            m_umap.erase(t_key);
            _shell_jacking(idx, key, value);
            _move2front(idx);
        }
        m_umap[key] = idx;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */

// ---- harness ----
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    lc::Json jNames = lc::read(cin);
    lc::Json jArgs = lc::read(cin);
    vector<string> names = lc::asStringVec(jNames);
    cout << "[null";
    int ctorArg0 = lc::asInt(jArgs.a[0].a[0]);
    LRUCache* obj = new LRUCache(ctorArg0);
    for (size_t i = 1; i < names.size(); i++) {
        cout << ',';
        const string &m = names[i];
        const lc::Json &a = jArgs.a[i];
        if (m == "get") {
            int arg0 = lc::asInt(a.a[0]);
            auto r = obj->get(arg0);
            lc::print(r);
        }
        else if (m == "put") {
            int arg0 = lc::asInt(a.a[0]);
            int arg1 = lc::asInt(a.a[1]);
            obj->put(arg0, arg1);
            cout << "null";
        }
    }
    cout << "]\n";
    delete obj;
    return 0;
}
