#include <bits/stdc++.h>
using namespace std;

class VectorHashMap {
private:
    enum class State : uint8_t { EMPTY, OCCUPIED, TOMBSTONE };

    struct Entry {
        int key = 0;
        int idx = -1; // trỏ tới m_node_vec trong LRUCache
        State state = State::EMPTY;
    };

    size_t cap;
    size_t sz = 0;
    std::vector<Entry> table;

    size_t hash_index(int key) const {
        // Giống unordered_map: lấy std::hash rồi đưa về [0, cap)
        size_t h = std::hash<int>{}(key);
        // Trộn thêm bit để giảm cluster khi key là số nguyên liên tiếp
        h ^= h >> 33;
        h *= 0xff51afd7ed558ccdULL;
        h ^= h >> 33;
        return h % cap;
    }

    void rehash(size_t new_cap) {
        std::vector<Entry> old = std::move(table);
        cap = new_cap;
        sz = 0;
        table.assign(cap, Entry{});
        for (const auto& e : old) {
            if (e.state == State::OCCUPIED) {
                insert(e.key, e.idx);
            }
        }
    }

public:
    explicit VectorHashMap(size_t initial_cap = 16)
        : cap(std::max<size_t>(1, initial_cap)), table(cap) {}

    int find(int key) const {
        size_t pos = hash_index(key);
        for (size_t i = 0; i < cap; ++i) {
            size_t cur = (pos + i) % cap;
            const Entry& e = table[cur];
            if (e.state == State::EMPTY) return -1;
            if (e.state == State::OCCUPIED && e.key == key) return e.idx;
        }
        return -1;
    }

    bool insert(int key, int idx) {
        // Giữ load factor <= 0.7 để tra cứu O(1)
        if ((sz + 1) * 10 >= cap * 7) {
            rehash(cap * 2);
        }
        size_t pos = hash_index(key);
        size_t first_tomb = cap;

        for (size_t i = 0; i < cap; ++i) {
            size_t cur = (pos + i) % cap;
            Entry& e = table[cur];
            if (e.state == State::OCCUPIED && e.key == key) {
                e.idx = idx;
                return false;
            }
            if (e.state == State::TOMBSTONE && first_tomb == cap) {
                first_tomb = cur;
            }
            if (e.state == State::EMPTY) {
                size_t target = (first_tomb != cap) ? first_tomb : cur;
                table[target] = {key, idx, State::OCCUPIED};
                ++sz;
                return true;
            }
        }

        if (first_tomb != cap) {
            table[first_tomb] = {key, idx, State::OCCUPIED};
            ++sz;
            return true;
        }
        return false;
    }

    bool erase(int key) {
        size_t pos = hash_index(key);
        for (size_t i = 0; i < cap; ++i) {
            size_t cur = (pos + i) % cap;
            Entry& e = table[cur];
            if (e.state == State::EMPTY) return false;
            if (e.state == State::OCCUPIED && e.key == key) {
                e.state = State::TOMBSTONE;
                --sz;
                return true;
            }
        }
        return false;
    }
};
