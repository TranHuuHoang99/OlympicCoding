#!/usr/bin/env python3
"""
sample.py - generate local C++ harness + input for a LeetCode problem.

Usage:
    python sample.py <leetcode problem ID or slug> [--force]

Outputs (in the current working directory):
    input.txt               first example test case of the problem (JSON-ish)
    leetcode_<id>.cpp       C++ code: LeetCode snippet + helper types +
                            int main() that reads input.txt via std::cin and
                            prints the result as JSON-ish text.

Existing leetcode_<id>.cpp is kept so your solution edits are safe; pass
--force to overwrite it. input.txt is rewritten on every run.

The generated program reads from std::cin, so it works with the VS Code task
that runs:  <exe> < input.txt
"""
import json
import os
import re
import sys
import urllib.request

GRAPHQL_URL = "https://leetcode.com/graphql"
HEADERS = {
    "Content-Type": "application/json",
    "Referer": "https://leetcode.com",
    "User-Agent": (
        "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 "
        "(KHTML, like Gecko) Chrome/124.0 Safari/537.36"
    ),
}

# ---------------------------------------------------------------------------
# LeetCode API
# ---------------------------------------------------------------------------

def gql(query, variables=None):
    payload = {"query": query}
    if variables:
        payload["variables"] = variables
    req = urllib.request.Request(
        GRAPHQL_URL, data=json.dumps(payload).encode("utf-8"), headers=HEADERS
    )
    with urllib.request.urlopen(req, timeout=60) as resp:
        return json.loads(resp.read().decode("utf-8"))


def resolve_slug(identifier):
    identifier = identifier.strip()
    if not identifier.isdigit():
        return identifier
    query = """
    query problemsetQuestionList($categorySlug: String, $limit: Int, $skip: Int, $filters: QuestionListFilterInput) {
      problemsetQuestionList: questionList(categorySlug: $categorySlug, limit: $limit, skip: $skip, filters: $filters) {
        total: totalNum
        questions: data { questionFrontendId title titleSlug }
      }
    }
    """
    data = gql(query, {
        "categorySlug": "",
        "skip": 0,
        "limit": 50,
        "filters": {"searchKeywords": identifier},
    })
    pl = (data.get("data") or {}).get("problemsetQuestionList") or {}
    for q in pl.get("questions") or []:
        if q.get("questionFrontendId") == identifier:
            return q["titleSlug"]
    raise RuntimeError("Cannot find LeetCode problem with ID %s" % identifier)


def fetch_problem(identifier):
    slug = resolve_slug(identifier)
    query = """
    query questionDetail($slug: String!) {
      question(titleSlug: $slug) {
        questionFrontendId
        title
        titleSlug
        difficulty
        isPaidOnly
        metaData
        exampleTestcaseList
        codeSnippets { langSlug code }
      }
    }
    """
    data = gql(query, {"slug": slug})
    q = (data.get("data") or {}).get("question")
    if not q:
        raise RuntimeError("Problem not found: %s" % identifier)
    return q


# ---------------------------------------------------------------------------
# Snippet parsing helpers
# ---------------------------------------------------------------------------

def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", "", s, flags=re.S)
    s = re.sub(r"//[^\n]*", "", s)
    return s


def norm_type(t):
    t = re.sub(r"\b(public|private|protected)\s*:", " ", t)
    t = t.replace("&", " ")
    t = re.sub(r"\bconst\b", " ", t)
    t = re.sub(r"\s+", " ", t).strip()
    t = t.replace(" *", "*").replace("* ", "*")
    t = t.replace("< ", "<").replace(" >", ">")
    t = t.replace(">>", "> >").replace("> >", ">>")
    return t


def split_top_level(s):
    parts, cur, depth = [], "", 0
    for ch in s:
        if ch in "<([":
            depth += 1
        elif ch in ">)]":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    if cur.strip():
        parts.append(cur)
    return parts


def parse_solution_signature(snippet):
    """Return (class_name, method_name, return_type, [(param_type, param_name)])."""
    s = strip_comments(snippet)
    m = re.search(r"\bclass\s+(\w+)\s*\{", s)
    if not m:
        return None, None, None, []
    cls = m.group(1)
    body = s[m.end():]
    body = re.sub(r"\b(public|private|protected)\s*:", "", body)
    mm = re.search(
        r"([A-Za-z_][\w:<>,\s\*&]*?[\s\*&])([A-Za-z_]\w*)\s*\(([^()]*)\)\s*(?:const\s*)?\{",
        body,
        re.S,
    )
    if not mm:
        return cls, None, None, []
    ret = norm_type(mm.group(1))
    name = mm.group(2)
    params = []
    raw = mm.group(3).strip()
    if raw and raw != "void":
        for p in split_top_level(raw):
            p = p.strip()
            pm = re.match(r"(.*?)([A-Za-z_]\w*)\s*$", p, re.S)
            if not pm:
                continue
            ptype = norm_type(pm.group(1))
            pname = pm.group(2)
            params.append((ptype, pname))
    return cls, name, ret, params


def detect_node_kind(snippet):
    m = re.search(r"(?:class|struct)\s+Node\s*\{(.*?)\}\s*;", snippet, re.S)
    body = m.group(1) if m else ""
    if "isLeaf" in body:
        return "quad"
    if "children" in body:
        return "nary"
    if "neighbors" in body:
        return "graph"
    if "random" in body:
        return "random"
    if "child" in body:
        return "multi"
    if "left" in body and "right" in body and "next" in body:
        return "nexttree"
    return "unknown"


def clean_snippet(snippet):
    """Remove commented-out helper definitions at the top, keep class code."""
    # LeetCode puts node definitions inside /* ... */ or /** ... */ blocks.
    # Keep comments (harmless), just normalize line endings.
    return snippet.replace("\r\n", "\n").replace("\r", "\n").strip("\n")


# ---------------------------------------------------------------------------
# C++ prelude (JSON parser, builders, printers)
# ---------------------------------------------------------------------------

CPP_PRELUDE = r'''
#include <bits/stdc++.h>
using namespace std;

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
'''

CPP_TREE_DEFS = r'''
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
'''

NODE_DEFS = {
    "nary": r'''
class Node {
public:
    int val;
    vector<Node*> children;
    Node() {}
    Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _children) : val(_val), children(_children) {}
};
''',
    "nexttree": r'''
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;
    Node() : val(0), left(NULL), right(NULL), next(NULL) {}
    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}
    Node(int _val, Node* _left, Node* _right, Node* _next) : val(_val), left(_left), right(_right), next(_next) {}
};
''',
    "graph": r'''
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() : val(0) {}
    Node(int _val) : val(_val) {}
    Node(int _val, vector<Node*> _neighbors) : val(_val), neighbors(_neighbors) {}
};
''',
    "random": r'''
class Node {
public:
    int val;
    Node* next;
    Node* random;
    Node(int _val) : val(_val), next(NULL), random(NULL) {}
};
''',
    "multi": r'''
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};
''',
    "quad": r'''
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;
    Node() : val(false), isLeaf(false), topLeft(NULL), topRight(NULL), bottomLeft(NULL), bottomRight(NULL) {}
    Node(bool _val, bool _isLeaf) : val(_val), isLeaf(_isLeaf), topLeft(NULL), topRight(NULL), bottomLeft(NULL), bottomRight(NULL) {}
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight)
        : val(_val), isLeaf(_isLeaf), topLeft(_topLeft), topRight(_topRight), bottomLeft(_bottomLeft), bottomRight(_bottomRight) {}
};
''',
}

CPP_BUILDERS = r'''
inline TreeNode* buildTree(const Json &j) {
    if (j.type != Json::ARR || j.a.empty() || j.a[0].type == Json::NUL) return nullptr;
    vector<TreeNode*> nodes(j.a.size(), nullptr);
    for (size_t i = 0; i < j.a.size(); i++)
        if (j.a[i].type != Json::NUL) nodes[i] = new TreeNode(asInt(j.a[i]));
    queue<TreeNode*> q;
    q.push(nodes[0]);
    size_t idx = 1;
    while (!q.empty() && idx < nodes.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (idx < nodes.size()) { cur->left = nodes[idx]; if (nodes[idx]) q.push(nodes[idx]); idx++; }
        if (idx < nodes.size()) { cur->right = nodes[idx]; if (nodes[idx]) q.push(nodes[idx]); idx++; }
    }
    return nodes[0];
}

inline ListNode* buildList(const Json &j) {
    if (j.type != Json::ARR || j.a.empty() || j.a[0].type == Json::NUL) return nullptr;
    ListNode* head = new ListNode(asInt(j.a[0]));
    ListNode* cur = head;
    for (size_t i = 1; i < j.a.size(); i++) {
        cur->next = new ListNode(asInt(j.a[i]));
        cur = cur->next;
    }
    return head;
}

inline ListNode* buildCycleList(const Json &j, int pos) {
    ListNode* head = buildList(j);
    if (pos < 0 || !head) return head;
    ListNode* tail = head;
    int n = 1;
    while (tail->next) { tail = tail->next; n++; }
    if (pos < n) {
        ListNode* t = head;
        for (int i = 0; i < pos; i++) t = t->next;
        tail->next = t;
    }
    return head;
}

inline ListNode* findListNode(ListNode* head, int val) {
    while (head && head->val != val) head = head->next;
    return head;
}

inline TreeNode* findTreeNode(TreeNode* root, int val) {
    if (!root) return nullptr;
    if (root->val == val) return root;
    TreeNode* l = findTreeNode(root->left, val);
    return l ? l : findTreeNode(root->right, val);
}

inline pair<ListNode*, ListNode*> buildIntersection(const Json &ja, const Json &jb, int skipA, int skipB) {
    vector<ListNode*> A, B;
    for (const auto &x : ja.a) A.push_back(new ListNode(asInt(x)));
    for (const auto &x : jb.a) B.push_back(new ListNode(asInt(x)));
    for (size_t i = 0; i + 1 < A.size(); i++) A[i]->next = A[i+1];
    for (size_t i = 0; i + 1 < B.size(); i++) B[i]->next = B[i+1];
    ListNode* headA = A.empty() ? nullptr : A[0];
    if (skipA == 0) headA = (skipB < (int)B.size()) ? B[skipB] : nullptr;
    else if (skipA <= (int)A.size() && skipB < (int)B.size()) A[skipA - 1]->next = B[skipB];
    return {headA, B.empty() ? nullptr : B[0]};
}

inline vector<ListNode*> buildListVec(const Json &j) {
    vector<ListNode*> r;
    for (const auto &x : j.a) r.push_back(buildList(x));
    return r;
}

inline vector<TreeNode*> buildTreeVec(const Json &j) {
    vector<TreeNode*> r;
    for (const auto &x : j.a) r.push_back(buildTree(x));
    return r;
}

inline void print(TreeNode* root) {
    cout << '[';
    if (root) {
        queue<TreeNode*> q;
        q.push(root);
        vector<string> out;
        while (!q.empty()) {
            TreeNode* cur = q.front(); q.pop();
            if (!cur) { out.push_back("null"); continue; }
            out.push_back(to_string(cur->val));
            q.push(cur->left);
            q.push(cur->right);
        }
        while (!out.empty() && out.back() == "null") out.pop_back();
        for (size_t i = 0; i < out.size(); i++) { if (i) cout << ','; cout << out[i]; }
    }
    cout << ']';
}

inline void print(ListNode* head) {
    cout << '[';
    bool first = true;
    unordered_set<ListNode*> seen;
    while (head && !seen.count(head)) {
        seen.insert(head);
        if (!first) cout << ',';
        first = false;
        cout << head->val;
        head = head->next;
    }
    cout << ']';
}

inline void print(const vector<TreeNode*> &v) {
    cout << '[';
    for (size_t i = 0; i < v.size(); i++) { if (i) cout << ','; print(v[i]); }
    cout << ']';
}

inline void print(const vector<ListNode*> &v) {
    cout << '[';
    for (size_t i = 0; i < v.size(); i++) { if (i) cout << ','; print(v[i]); }
    cout << ']';
}
'''

CPP_NODE_HELPERS = {
    "nary": r'''
inline Node* buildNary(const Json &j) {
    if (j.type != Json::ARR || j.a.empty() || j.a[0].type == Json::NUL) return nullptr;
    Node* root = new Node(asInt(j.a[0]));
    queue<Node*> q;
    q.push(root);
    size_t i = 1;
    if (i < j.a.size() && j.a[i].type == Json::NUL) i++;
    while (!q.empty() && i < j.a.size()) {
        Node* cur = q.front(); q.pop();
        while (i < j.a.size() && j.a[i].type != Json::NUL) {
            Node* child = new Node(asInt(j.a[i++]));
            cur->children.push_back(child);
            q.push(child);
        }
        if (i < j.a.size() && j.a[i].type == Json::NUL) i++;
    }
    return root;
}
inline void printNary(Node* root) {
    cout << '[';
    if (root) {
        queue<Node*> q;
        q.push(root);
        cout << root->val << ",null";
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            if (cur->children.empty()) continue;
            for (Node* c : cur->children) { cout << ',' << c->val; q.push(c); }
            cout << ",null";
        }
    }
    cout << ']';
}
''',
    "nexttree": r'''
inline Node* buildNextTree(const Json &j) {
    if (j.type != Json::ARR || j.a.empty() || j.a[0].type == Json::NUL) return nullptr;
    vector<Node*> nodes(j.a.size(), nullptr);
    for (size_t i = 0; i < j.a.size(); i++)
        if (j.a[i].type != Json::NUL) nodes[i] = new Node(asInt(j.a[i]));
    queue<Node*> q;
    q.push(nodes[0]);
    size_t idx = 1;
    while (!q.empty() && idx < nodes.size()) {
        Node* cur = q.front(); q.pop();
        if (idx < nodes.size()) { cur->left = nodes[idx]; if (nodes[idx]) q.push(nodes[idx]); idx++; }
        if (idx < nodes.size()) { cur->right = nodes[idx]; if (nodes[idx]) q.push(nodes[idx]); idx++; }
    }
    return nodes[0];
}
inline void printNextTree(Node* root) {
    cout << '[';
    if (root) {
        queue<Node*> q;
        q.push(root);
        bool first = true;
        while (!q.empty()) {
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                Node* cur = q.front(); q.pop();
                if (!first) cout << ',';
                first = false;
                cout << cur->val;
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
            cout << ",#";
        }
    }
    cout << ']';
}
''',
    "graph": r'''
inline Node* buildGraph(const Json &j) {
    if (j.type != Json::ARR || j.a.empty()) return nullptr;
    int n = (int)j.a.size();
    vector<Node*> nodes(n + 1, nullptr);
    for (int i = 1; i <= n; i++) nodes[i] = new Node(i);
    for (int i = 1; i <= n; i++)
        for (const auto &v : j.a[i-1].a)
            nodes[i]->neighbors.push_back(nodes[asInt(v)]);
    return nodes[1];
}
inline void printGraph(Node* node) {
    if (!node) { cout << "[]"; return; }
    map<int, Node*> nodes;
    queue<Node*> q;
    q.push(node);
    nodes[node->val] = node;
    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        for (Node* nb : cur->neighbors)
            if (!nodes.count(nb->val)) { nodes[nb->val] = nb; q.push(nb); }
    }
    cout << '[';
    bool first = true;
    for (auto &kv : nodes) {
        if (!first) cout << ',';
        first = false;
        cout << '[';
        for (size_t i = 0; i < kv.second->neighbors.size(); i++) {
            if (i) cout << ',';
            cout << kv.second->neighbors[i]->val;
        }
        cout << ']';
    }
    cout << ']';
}
''',
    "random": r'''
inline Node* buildRandomList(const Json &j) {
    if (j.type != Json::ARR || j.a.empty() || j.a[0].type == Json::NUL) return nullptr;
    int n = (int)j.a.size();
    vector<Node*> nodes(n);
    for (int i = 0; i < n; i++) nodes[i] = new Node(asInt(j.a[i].a[0]));
    for (int i = 0; i < n; i++) {
        nodes[i]->next = (i + 1 < n) ? nodes[i+1] : nullptr;
        const Json &r = j.a[i].a[1];
        nodes[i]->random = (r.type == Json::NUL) ? nullptr : nodes[asInt(r)];
    }
    return nodes[0];
}
inline void printRandomList(Node* head) {
    vector<Node*> nodes;
    for (Node* p = head; p; p = p->next) nodes.push_back(p);
    map<Node*, int> idx;
    for (int i = 0; i < (int)nodes.size(); i++) idx[nodes[i]] = i;
    cout << '[';
    for (int i = 0; i < (int)nodes.size(); i++) {
        if (i) cout << ',';
        cout << '[' << nodes[i]->val << ',';
        if (!nodes[i]->random) cout << "null";
        else cout << idx[nodes[i]->random];
        cout << ']';
    }
    cout << ']';
}
''',
    "multi": r'''
inline Node* buildMulti(const Json &j) {
    if (j.type != Json::ARR || j.a.empty()) return nullptr;
    vector<int> vals;
    for (const auto &x : j.a) {
        if (x.type == Json::NUL) vals.push_back(INT_MAX);
        else vals.push_back(asInt(x));
    }
    while (!vals.empty() && vals.back() == INT_MAX) vals.pop_back();
    if (vals.empty() || vals[0] == INT_MAX) return nullptr;
    int n = (int)vals.size();
    vector<Node*> nodes(n, nullptr);
    for (int i = 0; i < n; i++) {
        if (vals[i] == INT_MAX) continue;
        nodes[i] = new Node();
        nodes[i]->val = vals[i];
        nodes[i]->prev = nullptr;
        nodes[i]->next = nullptr;
        nodes[i]->child = nullptr;
    }
    Node* head = nodes[0];
    // level 0: consecutive non-null nodes until first null
    int i = 1;
    Node* prev = head;
    queue<Node*> parents;
    parents.push(head);
    while (i < n && vals[i] != INT_MAX) {
        nodes[i]->prev = prev;
        prev->next = nodes[i];
        prev = nodes[i];
        parents.push(nodes[i]);
        i++;
    }
    if (i < n && vals[i] == INT_MAX) i++;
    // remaining levels: for each parent, either null (no child) or a child chain until null
    while (i < n && !parents.empty()) {
        Node* parent = parents.front(); parents.pop();
        if (i >= n) break;
        if (vals[i] == INT_MAX) { i++; continue; }
        Node* childHead = nodes[i];
        parent->child = childHead;
        Node* cprev = nullptr;
        while (i < n && vals[i] != INT_MAX) {
            Node* c = nodes[i];
            c->prev = cprev;
            if (cprev) cprev->next = c;
            cprev = c;
            parents.push(c);
            i++;
        }
        if (i < n && vals[i] == INT_MAX) i++;
    }
    return head;
}
inline void printMulti(Node* head) {
    cout << '[';
    bool first = true;
    for (Node* p = head; p; p = p->next) {
        if (!first) cout << ',';
        first = false;
        cout << p->val;
    }
    cout << ']';
}
''',
    "quad": r'''
inline Node* buildQuad(const Json &j) {
    if (j.type != Json::ARR || j.a.empty() || j.a[0].type == Json::NUL) return nullptr;
    auto make = [&](const Json &x) -> Node* {
        if (x.type == Json::NUL) return nullptr;
        return new Node(asBool(x.a[1]), asBool(x.a[0]));
    };
    Node* root = make(j.a[0]);
    queue<Node*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < j.a.size()) {
        Node* cur = q.front(); q.pop();
        Node* kids[4] = {nullptr, nullptr, nullptr, nullptr};
        for (int k = 0; k < 4 && i < j.a.size(); k++, i++) {
            kids[k] = make(j.a[i]);
            if (kids[k]) q.push(kids[k]);
        }
        cur->topLeft = kids[0];
        cur->topRight = kids[1];
        cur->bottomLeft = kids[2];
        cur->bottomRight = kids[3];
    }
    return root;
}
inline void printQuad(Node* root) {
    cout << '[';
    if (root) {
        queue<Node*> q;
        q.push(root);
        vector<string> out;
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            if (!cur) { out.push_back("null"); continue; }
            out.push_back(string("[") + (cur->isLeaf ? "1" : "0") + "," + (cur->val ? "1" : "0") + "]");
            q.push(cur->topLeft);
            q.push(cur->topRight);
            q.push(cur->bottomLeft);
            q.push(cur->bottomRight);
        }
        while (!out.empty() && out.back() == "null") out.pop_back();
        for (size_t i = 0; i < out.size(); i++) { if (i) cout << ','; cout << out[i]; }
    }
    cout << ']';
}
''',
}


# ---------------------------------------------------------------------------
# Type mapping: C++ type -> (reader expr, printer expr)
# ---------------------------------------------------------------------------

VALUE_TYPES = {
    "int", "long long", "double", "bool", "string", "char",
    "vector<int>", "vector<long long>", "vector<double>", "vector<bool>",
    "vector<string>", "vector<char>",
    "vector<vector<int>>", "vector<vector<long long>>", "vector<vector<double>>",
    "vector<vector<bool>>", "vector<vector<string>>", "vector<vector<char>>",
}

POINTER_TYPES = {
    "TreeNode*": "tree",
    "ListNode*": "list",
    "Node*": "node",
}


def is_pointer_type(t):
    return t in POINTER_TYPES or t in ("vector<TreeNode*>", "vector<ListNode*>")


def json_reader(t):
    """C++ expression that converts a Json value into type t."""
    m = {
        "int": "lc::asInt",
        "long long": "lc::asLong",
        "double": "lc::asDouble",
        "bool": "lc::asBool",
        "string": "lc::asString",
        "char": "lc::asChar",
        "vector<int>": "lc::asIntVec",
        "vector<long long>": "lc::asLongVec",
        "vector<double>": "lc::asDoubleVec",
        "vector<bool>": "lc::asBoolVec",
        "vector<string>": "lc::asStringVec",
        "vector<char>": "lc::asCharVec",
        "vector<vector<int>>": "lc::asIntMat",
        "vector<vector<long long>>": "lc::asLongMat",
        "vector<vector<double>>": "lc::asDoubleMat",
        "vector<vector<bool>>": "lc::asBoolMat",
        "vector<vector<string>>": "lc::asStringMat",
        "vector<vector<char>>": "lc::asCharMat",
    }
    return m.get(t)


def normalize_snippet_type(t, node_kind):
    """Map a LeetCode metadata type string to the C++ type used in snippets."""
    t = t.strip()
    simple = {
        "integer": "int",
        "long": "long long",
        "double": "double",
        "boolean": "bool",
        "string": "string",
        "character": "char",
        "void": "void",
    }
    if t in simple:
        return simple[t]
    if t.endswith("[]"):
        inner = t[:-2]
        if inner == "integer":
            return "vector<int>"
        if inner == "long":
            return "vector<long long>"
        if inner == "double":
            return "vector<double>"
        if inner == "boolean":
            return "vector<bool>"
        if inner == "string":
            return "vector<string>"
        if inner == "character":
            return "vector<char>"
        if inner.endswith("[]"):
            base = inner[:-2]
            if base == "integer":
                return "vector<vector<int>>"
            if base == "long":
                return "vector<vector<long long>>"
            if base == "double":
                return "vector<vector<double>>"
            if base == "boolean":
                return "vector<vector<bool>>"
            if base == "string":
                return "vector<vector<string>>"
            if base == "character":
                return "vector<vector<char>>"
        if inner == "ListNode":
            return "vector<ListNode*>"
        if inner == "TreeNode":
            return "vector<TreeNode*>"
    if t.startswith("list<") and t.endswith(">"):
        inner = t[5:-1]
        return normalize_snippet_type(inner + "[]", node_kind)
    if t == "ListNode":
        return "ListNode*"
    if t == "TreeNode":
        if node_kind == "nexttree":
            return "Node*"
        return "TreeNode*"
    if t == "Node":
        return "Node*"
    return t


# ---------------------------------------------------------------------------
# Harness generation: single-function problems
# ---------------------------------------------------------------------------

def builder_expr(ptype, jexpr, node_kind):
    """C++ expression converting Json `jexpr` to ptype. Returns None if unsupported."""
    if ptype == "TreeNode*":
        return "lc::buildTree(%s)" % jexpr
    if ptype == "ListNode*":
        return "lc::buildList(%s)" % jexpr
    if ptype == "Node*":
        b = {
            "nary": "lc::buildNary",
            "nexttree": "lc::buildNextTree",
            "graph": "lc::buildGraph",
            "random": "lc::buildRandomList",
            "quad": "lc::buildQuad",
            "multi": "lc::buildMulti",
        }.get(node_kind)
        if b:
            return "%s(%s)" % (b, jexpr)
        return None
    if ptype == "vector<ListNode*>":
        return "lc::buildListVec(%s)" % jexpr
    if ptype == "vector<TreeNode*>":
        return "lc::buildTreeVec(%s)" % jexpr
    r = json_reader(ptype)
    if r:
        return "%s(%s)" % (r, jexpr)
    return None


def needs_node_helper(ptype, node_kind):
    if ptype == "Node*":
        return node_kind in CPP_NODE_HELPERS
    return False


def collect_node_helpers(params, ret, node_kind, has_cycle_pos, has_intersection, has_findnode):
    used = set()
    for ptype in params:
        if ptype == "Node*":
            used.add(node_kind)
    if ret == "Node*":
        used.add(node_kind)
    if has_cycle_pos:
        used.add("list")
    if has_intersection:
        used.add("list")
    if has_findnode:
        used.add("tree")
        used.add("list")
    return used


def build_function_harness(sig, node_kind, metadata, snippet):
    """Generate C++ harness for a Solution-style problem.

    Returns (harness_code, error_message_or_None).
    """
    cls, method, ret, params = sig
    if not method:
        return None, "Could not parse the method signature from the LeetCode snippet."

    param_types = [t for t, _ in params]
    param_names = [n for _, n in params]

    # LeetCode has a few "driver" problems where the snippet signature differs
    # from the example input format.  Handle them by method name.
    is_cycle = method in ("hasCycle", "detectCycle")
    is_intersection = method == "getIntersectionNode"
    is_delete_node = method == "deleteNode"
    is_lca = method in ("lowestCommonAncestor",) and len(params) == 3 \
        and param_types[0] == "TreeNode*" and param_types[1] == "TreeNode*" \
        and param_types[2] == "TreeNode*"

    # Unsupported shapes
    for ptype in param_types:
        if "Employee" in ptype:
            return None, "Unsupported custom type: %s" % ptype
        if ptype not in VALUE_TYPES and not is_pointer_type(ptype):
            return None, "Unsupported parameter type: %s" % ptype
    if ret != "void" and ret not in VALUE_TYPES and not is_pointer_type(ret):
        return None, "Unsupported return type: %s" % ret

    lines = []
    lines.append("// ---- harness ----")
    lines.append("int main() {")
    lines.append("    ios::sync_with_stdio(false);")
    lines.append("    cin.tie(nullptr);")

    calls = []

    def read_value(ptype, pname, lines):
        """Emit statements to read one stdin value into a local named pname."""
        if ptype == "Node*":
            lines.append("    lc::Json j_%s = lc::read(cin);" % pname)
            b = builder_expr(ptype, "j_" + pname, node_kind)
            lines.append("    Node* %s = %s;" % (pname, b))
        elif ptype == "TreeNode*":
            lines.append("    lc::Json j_%s = lc::read(cin);" % pname)
            lines.append("    TreeNode* %s = lc::buildTree(j_%s);" % (pname, pname))
        elif ptype == "ListNode*":
            lines.append("    lc::Json j_%s = lc::read(cin);" % pname)
            lines.append("    ListNode* %s = lc::buildList(j_%s);" % (pname, pname))
        elif ptype == "vector<ListNode*>":
            lines.append("    lc::Json j_%s = lc::read(cin);" % pname)
            lines.append("    vector<ListNode*> %s = lc::buildListVec(j_%s);" % (pname, pname))
        elif ptype == "vector<TreeNode*>":
            lines.append("    lc::Json j_%s = lc::read(cin);" % pname)
            lines.append("    vector<TreeNode*> %s = lc::buildTreeVec(j_%s);" % (pname, pname))
        else:
            r = json_reader(ptype)
            lines.append("    %s %s = %s(lc::read(cin));" % (ptype, pname, r))

    if is_cycle:
        # snippet: (head) ; input: list line + pos line
        lines.append("    lc::Json j_head = lc::read(cin);")
        lines.append("    int _pos = 0; cin >> _pos;")
        lines.append("    ListNode* head = lc::buildCycleList(j_head, _pos);")
        calls.append("head")
    elif is_intersection:
        # snippet: (headA, headB) ; input: intersectVal, listA, listB, skipA, skipB
        lines.append("    int _intersectVal = 0; cin >> _intersectVal;")
        lines.append("    lc::Json jA = lc::read(cin);")
        lines.append("    lc::Json jB = lc::read(cin);")
        lines.append("    int _skipA = 0, _skipB = 0; cin >> _skipA >> _skipB;")
        lines.append("    auto _pairAB = lc::buildIntersection(jA, jB, _skipA, _skipB);")
        lines.append("    ListNode* headA = _pairAB.first;")
        lines.append("    ListNode* headB = _pairAB.second;")
        calls.extend(["headA", "headB"])
    elif is_delete_node:
        # snippet: (node) ; input: list line + node value line
        lines.append("    lc::Json jHead = lc::read(cin);")
        lines.append("    ListNode* head = lc::buildList(jHead);")
        lines.append("    int _nodeVal = 0; cin >> _nodeVal;")
        lines.append("    ListNode* node = lc::findListNode(head, _nodeVal);")
        calls.append("node")
    elif is_lca:
        # snippet: (root, p, q) TreeNode* ; input: tree line, p value, q value
        read_value("TreeNode*", param_names[0], lines)
        pval, qval = param_names[1], param_names[2]
        lines.append("    int %sVal = 0; cin >> %sVal;" % (pval, pval))
        lines.append("    int %sVal = 0; cin >> %sVal;" % (qval, qval))
        lines.append("    TreeNode* %s = lc::findTreeNode(%s, %sVal);" % (pval, param_names[0], pval))
        lines.append("    TreeNode* %s = lc::findTreeNode(%s, %sVal);" % (qval, param_names[0], qval))
        calls.extend([param_names[0], pval, qval])
    else:
        for ptype, pname in params:
            read_value(ptype, pname, lines)
            calls.append(pname)

    lines.append("    %s sol;" % cls)
    arglist = ", ".join(calls)

    if is_delete_node:
        lines.append("    sol.%s(node);" % method)
        lines.append("    lc::print(head); cout << '\\n';")
    elif ret == "void":
        lines.append("    sol.%s(%s);" % (method, arglist))
        mutated = []
        for ptype, pname in params:
            if ptype.endswith(">") or ptype in ("ListNode*", "TreeNode*"):
                mutated.append((ptype, pname))
        if mutated:
            for ptype, pname in mutated:
                lines.append("    lc::print(%s); cout << '\\n';" % pname)
        else:
            lines.append("    cout << \"void\" << '\\n';")
    elif ret == "TreeNode*" and node_kind == "nexttree":
        lines.append("    Node* ans = sol.%s(%s);" % (method, arglist))
        lines.append("    lc::printNextTree(ans); cout << '\\n';")
    elif ret == "Node*" and node_kind in CPP_NODE_HELPERS:
        printer = {
            "nary": "lc::printNary",
            "nexttree": "lc::printNextTree",
            "graph": "lc::printGraph",
            "random": "lc::printRandomList",
            "quad": "lc::printQuad",
            "multi": "lc::printMulti",
        }[node_kind]
        lines.append("    Node* ans = sol.%s(%s);" % (method, arglist))
        lines.append("    %s(ans); cout << '\\n';" % printer)
    elif ret == "TreeNode*" and node_kind != "nexttree":
        lines.append("    TreeNode* ans = sol.%s(%s);" % (method, arglist))
        lines.append("    lc::print(ans); cout << '\\n';")
    elif ret == "ListNode*":
        lines.append("    ListNode* ans = sol.%s(%s);" % (method, arglist))
        lines.append("    lc::print(ans); cout << '\\n';")
    else:
        lines.append("    auto ans = sol.%s(%s);" % (method, arglist))
        lines.append("    lc::print(ans); cout << '\\n';")

    lines.append("    return 0;")
    lines.append("}")
    return "\n".join(lines), None


# ---------------------------------------------------------------------------
# Harness generation: design (class with methods) problems
# ---------------------------------------------------------------------------

def build_design_harness(metadata, node_kind, snippet):
    cls = metadata.get("classname")
    if not cls:
        return None, "Design problem is missing classname metadata."
    ctor = metadata.get("constructor") or {}
    ctor_params = [p for p in ctor.get("params", []) if p.get("lang") != "c"]
    methods = metadata.get("methods") or []
    if not methods:
        return None, "Design problem has no method metadata."

    # Normalize types and validate support.
    def norm_params(plist):
        out = []
        for p in plist:
            if p.get("lang") == "c":
                continue
            t = normalize_snippet_type(p["type"], node_kind)
            out.append((t, p["name"]))
        return out

    ctor_ptypes = [t for t, _ in norm_params(ctor_params)]
    method_info = {}
    for m in methods:
        mp = norm_params(m.get("params", []))
        mret = normalize_snippet_type((m.get("return") or {}).get("type", "void"), node_kind)
        method_info[m["name"]] = (mp, mret)

    for t in ctor_ptypes:
        if t not in VALUE_TYPES and not is_pointer_type(t) and t != "vector<NestedInteger>":
            return None, "Unsupported constructor parameter type: %s" % t
    for name, (mp, mret) in method_info.items():
        for t, _ in mp:
            if t not in VALUE_TYPES and not is_pointer_type(t) and t != "vector<NestedInteger>":
                return None, "Unsupported parameter type %s in method %s" % (t, name)
        if mret != "void" and mret not in VALUE_TYPES and not is_pointer_type(mret):
            return None, "Unsupported return type %s in method %s" % (mret, name)

    def arg_convert(var, t, indent):
        """Return list of C++ statements converting Json var to type t, and expr name."""
        if t in VALUE_TYPES:
            return [], "%s(%s)" % (json_reader(t), var)
        if t == "TreeNode*":
            return [], "lc::buildTree(%s)" % var
        if t == "ListNode*":
            return [], "lc::buildList(%s)" % var
        if t == "Node*":
            b = builder_expr(t, var, node_kind)
            return [], b
        if t == "vector<ListNode*>":
            return [], "lc::buildListVec(%s)" % var
        if t == "vector<TreeNode*>":
            return [], "lc::buildTreeVec(%s)" % var
        if t == "vector<NestedInteger>":
            return [], "lc::buildNested(%s)" % var
        return None, None

    L = []
    L.append("// ---- harness ----")
    L.append("int main() {")
    L.append("    ios::sync_with_stdio(false);")
    L.append("    cin.tie(nullptr);")
    if cls == "NestedIterator":
        L.append("    lc::Json jList = lc::read(cin);")
        L.append("    vector<NestedInteger> ctorArg0 = lc::buildNested(jList);")
        L.append("    NestedIterator* obj = new NestedIterator(ctorArg0);")
        L.append("    cout << '[';")
        L.append("    bool first_out = true;")
        L.append("    while (obj->hasNext()) {")
        L.append("        if (!first_out) cout << ',';")
        L.append("        first_out = false;")
        L.append("        lc::print(obj->next());")
        L.append("    }")
        L.append("    cout << \"]\\n\";")
        L.append("    delete obj;")
        L.append("    return 0;")
        L.append("}")
        return "\n".join(L), None
    L.append("    lc::Json jNames = lc::read(cin);")
    L.append("    lc::Json jArgs = lc::read(cin);")
    L.append("    vector<string> names = lc::asStringVec(jNames);")
    L.append("    cout << \"[null\";")

    # Constructor args from jArgs.a[0]
    ctor_exprs = []
    for k, t in enumerate(ctor_ptypes):
        var = "jArgs.a[0].a[%d]" % k
        _, expr = arg_convert(var, t, "    ")
        if expr is None:
            return None, "Unsupported constructor argument type: %s" % t
        L.append("    %s ctorArg%d = %s;" % (t, k, expr))
        ctor_exprs.append("ctorArg%d" % k)
    if ctor_exprs:
        L.append("    %s* obj = new %s(%s);" % (cls, cls, ", ".join(ctor_exprs)))
    else:
        L.append("    %s* obj = new %s();" % (cls, cls))

    L.append("    for (size_t i = 1; i < names.size(); i++) {")
    L.append("        cout << ',';")
    L.append("        const string &m = names[i];")
    L.append("        const lc::Json &a = jArgs.a[i];")
    first = True
    for name, (mp, mret) in method_info.items():
        kw = "if" if first else "else if"
        first = False
        L.append('        %s (m == "%s") {' % (kw, name))
        exprs = []
        ok = True
        for k, (t, pname) in enumerate(mp):
            _, expr = arg_convert("a.a[%d]" % k, t, "            ")
            if expr is None:
                ok = False
                break
            L.append("            %s arg%d = %s;" % (t, k, expr))
            exprs.append("arg%d" % k)
        if not ok:
            return None, "Unsupported argument type in method %s" % name
        call = "obj->%s(%s)" % (name, ", ".join(exprs))
        if mret == "void":
            L.append("            %s;" % call)
            L.append('            cout << "null";')
        else:
            L.append("            auto r = %s;" % call)
            if mret == "TreeNode*" and node_kind == "nexttree":
                L.append("            lc::printNextTree(r);")
            elif mret == "Node*" and node_kind in CPP_NODE_HELPERS:
                printer = {
                    "nary": "lc::printNary",
                    "nexttree": "lc::printNextTree",
                    "graph": "lc::printGraph",
                    "random": "lc::printRandomList",
                    "quad": "lc::printQuad",
                    "multi": "lc::printMulti",
                }[node_kind]
                L.append("            %s(r);" % printer)
            else:
                L.append("            lc::print(r);")
        L.append("        }")
    if first:
        L.append('        cout << "null";')
    L.append("    }")
    L.append("    cout << \"]\\n\";")
    L.append("    delete obj;")
    L.append("    return 0;")
    L.append("}")
    return "\n".join(L), None


# ---------------------------------------------------------------------------
# Input file generation
# ---------------------------------------------------------------------------

def build_input_text(problem, is_design):
    tests = problem.get("exampleTestcaseList") or []
    if not tests:
        return ""
    if is_design:
        return tests[0].replace("\r\n", "\n").replace("\r", "\n").strip() + "\n"
    return tests[0].replace("\r\n", "\n").replace("\r", "\n").strip() + "\n"


# ---------------------------------------------------------------------------
# Main generation pipeline
# ---------------------------------------------------------------------------

def generate(identifier, out_dir, force=False):
    problem = fetch_problem(identifier)
    qid = problem["questionFrontendId"]
    title = problem["title"]
    meta_raw = problem.get("metaData") or ""
    metadata = json.loads(meta_raw) if meta_raw.strip() else {}
    snippets = problem.get("codeSnippets") or []
    cpp_snippet = next((s["code"] for s in snippets if s.get("langSlug") == "cpp"), "")
    if not cpp_snippet.strip():
        raise RuntimeError(
            "Problem %s (%s) has no C++ code snippet (it may be a paid/SQL problem)."
            % (qid, title)
        )

    snippet = clean_snippet(cpp_snippet)
    node_kind = detect_node_kind(snippet)

    snippet_cls = None
    m = re.search(r"\bclass\s+(\w+)\s*\{", strip_comments(snippet))
    if m:
        snippet_cls = m.group(1)
    is_design = bool(metadata.get("classname") or metadata.get("systemdesign"))
    # LeetCode marks some design classes (e.g. 341 NestedIterator) as plain
    # Solution problems without a classname; detect from the snippet itself.
    if not is_design and snippet_cls and snippet_cls not in ("Solution", "Codec"):
        is_design = True
        if not metadata.get("classname"):
            metadata = dict(metadata)
            metadata["classname"] = snippet_cls
            # synthesize methods from snippet signature
            ctor_m = re.search(r"\b%s\s*\(([^)]*)\)" % re.escape(snippet_cls), snippet)
            methods = []
            for mm in re.finditer(r"([A-Za-z_][\w:<>,\s\*&]*?[\s\*&])([A-Za-z_]\w*)\s*\(([^()]*)\)\s*\{", strip_comments(snippet)):
                ret_t = norm_type(mm.group(1))
                if ret_t == snippet_cls or mm.group(2) == snippet_cls:
                    continue
                params_raw = split_top_level(mm.group(3)) if mm.group(3).strip() else []
                plist = []
                for p in params_raw:
                    pm = re.match(r"(.*?)([A-Za-z_]\w*)\s*$", p.strip(), re.S)
                    if pm:
                        plist.append({"type": norm_type(pm.group(1)), "name": pm.group(2)})
                methods.append({"name": mm.group(2), "params": plist,
                                "return": {"type": ret_t}})
            if ctor_m:
                ctor_raw = split_top_level(ctor_m.group(1)) if ctor_m.group(1).strip() else []
                cplist = []
                for p in ctor_raw:
                    pm = re.match(r"(.*?)([A-Za-z_]\w*)\s*$", p.strip(), re.S)
                    if pm:
                        cplist.append({"type": norm_type(pm.group(1)), "name": pm.group(2)})
                metadata["constructor"] = {"params": cplist}
            else:
                metadata["constructor"] = {"params": []}
            metadata["methods"] = methods

    if is_design:
        harness, err = build_design_harness(metadata, node_kind, snippet)
        if err:
            raise RuntimeError("Cannot generate harness for %s (%s): %s" % (qid, title, err))
    else:
        cls, method, ret, params = parse_solution_signature(snippet)
        if not method:
            raise RuntimeError(
                "Cannot parse the C++ method signature for %s (%s)." % (qid, title)
            )
        # If LeetCode's metadata has a manual driver (e.g. quad tree / Node-based
        # problems with misleading metadata), use the snippet types directly.
        harness, err = build_function_harness((cls, method, ret, params), node_kind, metadata, snippet)
        if err:
            raise RuntimeError("Cannot generate harness for %s (%s): %s" % (qid, title, err))

    # Determine which node helper blocks the harness needs.
    need_tree = ("TreeNode" in snippet or "TreeNode" in harness
                 or "buildTree" in harness or "findTreeNode" in harness)
    need_list = ("ListNode" in snippet or "ListNode" in harness
                 or "buildList" in harness or "findListNode" in harness
                 or "buildIntersection" in harness or "buildCycleList" in harness)
    need_nexttree = node_kind == "nexttree" and ("Node" in snippet or "Node" in harness)
    need_nary = node_kind == "nary" and ("Node" in snippet or "Node" in harness)
    need_graph = node_kind == "graph" and ("Node" in snippet or "Node" in harness)
    need_random = node_kind == "random" and ("Node" in snippet or "Node" in harness)
    need_quad = node_kind == "quad" and ("Node" in snippet or "Node" in harness)
    need_multi = node_kind == "multi" and ("Node" in snippet or "Node" in harness)

    # Split the prelude into the include header and the lc namespace body.
    marker = "namespace lc {\n"
    mi = CPP_PRELUDE.find(marker)
    cpp_head = CPP_PRELUDE[:mi]
    cpp_lc_body = CPP_PRELUDE[mi + len(marker):]

    parts = []
    parts.append(cpp_head)
    parts.append("\n// ---- LeetCode helper types ----\n")
    if "NestedInteger" in snippet:
        parts.append("""
class NestedInteger {
public:
    bool isInt = false;
    int val = 0;
    vector<NestedInteger> list;
    NestedInteger() {}
    NestedInteger(int v) : isInt(true), val(v) {}
    bool isInteger() const { return isInt; }
    int getInteger() const { return val; }
    const vector<NestedInteger>& getList() const { return list; }
};
""")
    if need_tree or need_list or need_nexttree or need_nary or need_graph or need_random or need_quad or need_multi:
        parts.append(CPP_TREE_DEFS)
    if need_nexttree:
        parts.append(NODE_DEFS["nexttree"])
    elif need_nary:
        parts.append(NODE_DEFS["nary"])
    elif need_graph:
        parts.append(NODE_DEFS["graph"])
    elif need_random:
        parts.append(NODE_DEFS["random"])
    elif need_quad:
        parts.append(NODE_DEFS["quad"])
    elif need_multi:
        parts.append(NODE_DEFS["multi"])

    parts.append("\nnamespace lc {\n")
    parts.append(cpp_lc_body)
    if "NestedInteger" in snippet:
        parts.append("""
inline NestedInteger buildNestedOne(const Json &j) {
    if (j.type == Json::ARR) {
        NestedInteger ni;
        for (const auto &x : j.a) ni.list.push_back(buildNestedOne(x));
        return ni;
    }
    return NestedInteger(asInt(j));
}
inline vector<NestedInteger> buildNested(const Json &j) {
    vector<NestedInteger> r;
    for (const auto &x : j.a) r.push_back(buildNestedOne(x));
    return r;
}
""")
    need_builders = (need_tree or need_list or need_nexttree or need_nary
                     or need_graph or need_random or need_quad or need_multi)
    if need_builders:
        parts.append(CPP_BUILDERS)
    if need_nexttree:
        parts.append(CPP_NODE_HELPERS["nexttree"])
    if need_nary:
        parts.append(CPP_NODE_HELPERS["nary"])
    if need_graph:
        parts.append(CPP_NODE_HELPERS["graph"])
    if need_random:
        parts.append(CPP_NODE_HELPERS["random"])
    if need_quad:
        parts.append(CPP_NODE_HELPERS["quad"])
    if need_multi:
        parts.append(CPP_NODE_HELPERS["multi"])
    parts.append("\n} // namespace lc\n")
    parts.append("\n// ---- LeetCode solution ----\n")
    parts.append(snippet)
    parts.append("\n\n")
    parts.append(harness)
    parts.append("\n")

    code = "".join(parts)
    # Normalize: strip any using namespace from snippet? Snippet relies on `vector` etc.
    # LeetCode snippets assume `using namespace std;` which our prelude provides.

    input_text = build_input_text(problem, is_design)

    cpp_name = "leetcode_%s.cpp" % qid
    cpp_path = os.path.join(out_dir, cpp_name)
    input_path = os.path.join(out_dir, "input.txt")

    notes = []
    if force or not os.path.exists(cpp_path):
        with open(cpp_path, "w", encoding="utf-8", newline="\n") as f:
            f.write(code)
    else:
        notes.append("kept existing %s (use --force to overwrite)" % cpp_path)

    # input.txt always reflects the problem that was just generated.
    with open(input_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(input_text)

    return {
        "id": qid,
        "title": title,
        "difficulty": problem.get("difficulty"),
        "slug": problem.get("titleSlug"),
        "cpp_path": cpp_path,
        "input_path": input_path,
        "is_design": is_design,
        "notes": notes,
    }


def main(argv):
    if len(argv) < 2:
        print("Usage: python sample.py <leetcode problem ID or slug> [--force]", file=sys.stderr)
        return 1
    identifier = argv[1]
    force = "--force" in argv[2:]
    out_dir = os.getcwd()
    try:
        info = generate(identifier, out_dir, force=force)
    except Exception as e:
        print("Error: %s" % e, file=sys.stderr)
        return 1
    print("Generated %s (%s, %s)" % (info["title"], info["id"], info["difficulty"]))
    print("  C++  : %s" % info["cpp_path"])
    print("  Input: %s" % info["input_path"])
    for note in info.get("notes", []):
        print("  Note : %s" % note)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
