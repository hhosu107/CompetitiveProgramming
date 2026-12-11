#include<list>
#include<unordered_map>
#include<string>
using namespace std;
class AuthenticationManager {
public:
    int TIME_TO_LIVE;
    list<pair<string, int>> li;
    unordered_map<string, list<pair<string, int>>::iterator> mp;
    AuthenticationManager(int timeToLive) {
        TIME_TO_LIVE = timeToLive;
    }

    void evict(int currentTime) {
      while (!li.empty() && li.front().second <= currentTime) {
        mp.erase(li.front().first);
        li.pop_front();
      }
    }

    void generate(string tokenId, int currentTime) {
      auto it = mp.find(tokenId);
      if (it == mp.end())
        mp[tokenId] = li.insert(li.end(), pair(tokenId, currentTime + TIME_TO_LIVE));
    }

    void renew(string tokenId, int currentTime) {
      evict(currentTime);
      auto it = mp.find(tokenId);
      if (it != mp.end()) {
        it->second->second = currentTime + TIME_TO_LIVE;
        li.splice(li.end(), li, it->second);
      }
    }

    int countUnexpiredTokens(int currentTime) {
      evict(currentTime);
      return mp.size();
    }
};

/**
 * Your AuthenticationManager object will be instantiated and called as such:
 * AuthenticationManager* obj = new AuthenticationManager(timeToLive);
 * obj->generate(tokenId,currentTime);
 * obj->renew(tokenId,currentTime);
 * int param_3 = obj->countUnexpiredTokens(currentTime);
 */
