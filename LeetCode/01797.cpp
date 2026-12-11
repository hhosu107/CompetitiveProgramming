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
        if (tokens.find(tokenId) != tokens.end()) {
            if (currentTime - tokens[tokenId] < TIME_TO_LIVE) {
                tokens[tokenId] = currentTime;
            } else {
                tokens.erase(tokenId);
            }
        }
    }

    int countUnexpiredTokens(int currentTime) {
        int count = 0;
        for (auto& [tokenId, val] : tokens) {
            if (currentTime - tokens[tokenId] < TIME_TO_LIVE) {
                count += 1;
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
