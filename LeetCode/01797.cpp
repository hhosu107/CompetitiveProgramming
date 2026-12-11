#include<unordered_map>
#include<string>
using namespace std;
class AuthenticationManager {
public:
    int TIME_TO_LIVE;
    unordered_map<string, int> tokens;
    AuthenticationManager(int timeToLive) {
        TIME_TO_LIVE = timeToLive;
        tokens = unordered_map<string, int>();
    }

    void generate(string tokenId, int currentTime) {
        tokens[tokenId] = currentTime;
    }

    void renew(string tokenId, int currentTime) {
        auto it = tokens.find(tokenId);
        if (it != tokens.end()) {
            if (currentTime - it->second < TIME_TO_LIVE) {
                it->second = currentTime;
            } else {
                tokens.erase(it);
            }
        }
    }

    int countUnexpiredTokens(int currentTime) {
        int count = 0;
        auto it = tokens.begin();
        while (it != tokens.end()) {
            if (currentTime - it->second < TIME_TO_LIVE) {
                count += 1;
                ++it;
            } else {
                it = tokens.erase(it);
            }
        }
        return count;
    }
};

/**
 * Your AuthenticationManager object will be instantiated and called as such:
 * AuthenticationManager* obj = new AuthenticationManager(timeToLive);
 * obj->generate(tokenId,currentTime);
 * obj->renew(tokenId,currentTime);
 * int param_3 = obj->countUnexpiredTokens(currentTime);
 */
