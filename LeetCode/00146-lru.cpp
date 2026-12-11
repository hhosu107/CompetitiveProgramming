#include<list>
#include<unordered_map>
using namespace std;


class LRUCache {
public:
    list<pair<int, int>> li;
    unordered_map<int, list<pair<int, int>>::iterator> mp;
    int CAPACITY;
    LRUCache(int capacity) {
        CAPACITY = capacity;
    }

    int get(int key) {
        auto it = mp.find(key);
        if (it == mp.end()) return -1;
        li.splice(li.end(), li, it->second);
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = mp.find(key);
        if (it != mp.end()) {
          it->second->second = value;
          li.splice(li.end(), li, it->second);
        } else {
          if (mp.size() == CAPACITY) {
            mp.erase(li.front().first);
            li.pop_front();
          }
          mp[key] = li.insert(li.end(), pair(key, value));
        }

    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */

