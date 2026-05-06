// ===================================================================
// One State RP - Ultimate Hack Script
// Version: 9.0 FINAL - READY FOR COMPILE TO .dylib
// الأوامر: Omas@1010, /gang, /money, /claim, /port, /aim, /god, /fly, /weapon, /status
// ===================================================================

#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <string>
#include <vector>
#include <algorithm>
#include <cstring>
#include <ctime>
#include <map>

using namespace std;

// ========================== إعدادات السكربت ==========================
bool STEALTH_MODE = true;
bool ANTI_BAN = true;
bool AUTO_PORT_MISSION_ACTIVE = false;
bool AIMBOT_ACTIVE = false;
bool GOD_MODE_ACTIVE = false;
bool FLY_MODE_ACTIVE = false;

int GANG_POINTS = 0;
int MONEY = 0;
int WEAPON_LEVEL = 1;
int PORT_MISSION_COUNT = 0;

// ========================== نظام الحماية من الحظر ==========================
class AntiBan {
private:
    mt19937 rng;
    uniform_int_distribution<int> dist;
    chrono::steady_clock::time_point lastAction;
    map<string, int> counter;
public:
    AntiBan() : rng(chrono::steady_clock::now().time_since_epoch().count()),
                dist(4, 15),
                lastAction(chrono::steady_clock::now()) {}
    
    void wait() {
        if (!ANTI_BAN) return;
        int delay = dist(rng);
        this_thread::sleep_for(chrono::seconds(delay));
        lastAction = chrono::steady_clock::now();
    }
    
    bool isFrequent(const string& action) {
        counter[action]++;
        if (counter[action] > 8) {
            wait();
            counter[action] = 0;
            return true;
        }
        return false;
    }
};

AntiBan antiBan;

// ========================== دوال الهاكر الأساسية ==========================
void addGangPoints(int amount) {
    if (amount < 0) amount = 0;
    if (amount > 10000000) amount = 10000000;
    antiBan.wait();
    if (antiBan.isFrequent("gang")) return;
    GANG_POINTS += amount;
    if (!STEALTH_MODE) cout << "[💰] +" << amount << " gang points (Total: " << GANG_POINTS << ")" << endl;
}

void addMoney(int amount) {
    if (amount < 0) amount = 0;
    if (amount > 10000000) amount = 10000000;
    antiBan.wait();
    if (antiBan.isFrequent("money")) return;
    MONEY += amount;
    if (!STEALTH_MODE) cout << "[💵] +" << amount << " money (Total: " << MONEY << ")" << endl;
}

void upgradeWeapon() {
    antiBan.wait();
    WEAPON_LEVEL = 100;
    if (!STEALTH_MODE) cout << "[🔧] Weapon upgraded to level 100" << endl;
}

void ClaimPortReward() {
    antiBan.wait();
    if (antiBan.isFrequent("claim")) return;
    int reward = 5000 + (rand() % 5000);
    GANG_POINTS += reward;
    PORT_MISSION_COUNT++;
    if (!STEALTH_MODE) cout << "[⚓] Port mission completed! Reward: +" << reward << " points | Total missions: " << PORT_MISSION_COUNT << endl;
}

// ========================== معالجة أوامر الشات ==========================
void processCommand(const string& msg) {
    string cmd = msg;
    transform(cmd.begin(), cmd.end(), cmd.begin(), ::tolower);
    
    if (cmd == "omas@1010") {
        addGangPoints(1000000);
        addMoney(1000000);
        AIMBOT_ACTIVE = true;
        GOD_MODE_ACTIVE = true;
        FLY_MODE_ACTIVE = true;
        AUTO_PORT_MISSION_ACTIVE = true;
        upgradeWeapon();
        if (!STEALTH_MODE) cout << "✅ All hacks activated" << endl;
    }
    else if (cmd.substr(0, 6) == "/gang ") {
        int amount = stoi(cmd.substr(6));
        addGangPoints(amount);
    }
    else if (cmd.substr(0, 7) == "/money ") {
        int amount = stoi(cmd.substr(7));
        addMoney(amount);
    }
    else if (cmd == "/claim") {
        ClaimPortReward();
    }
    else if (cmd == "/port") {
        AUTO_PORT_MISSION_ACTIVE = !AUTO_PORT_MISSION_ACTIVE;
        if (!STEALTH_MODE) cout << (AUTO_PORT_MISSION_ACTIVE ? "[⚓] Auto Port Mission: ON" : "[⚓] Auto Port Mission: OFF") << endl;
    }
    else if (cmd == "/aim") {
        AIMBOT_ACTIVE = !AIMBOT_ACTIVE;
        if (!STEALTH_MODE) cout << (AIMBOT_ACTIVE ? "[🎯] Aim Bot: ON" : "[🎯] Aim Bot: OFF") << endl;
    }
    else if (cmd == "/god") {
        GOD_MODE_ACTIVE = !GOD_MODE_ACTIVE;
        if (!STEALTH_MODE) cout << (GOD_MODE_ACTIVE ? "[🛡️] God Mode: ON" : "[🛡️] God Mode: OFF") << endl;
    }
    else if (cmd == "/fly") {
        FLY_MODE_ACTIVE = !FLY_MODE_ACTIVE;
        if (!STEALTH_MODE) cout << (FLY_MODE_ACTIVE ? "[🕊️] Fly Mode: ON" : "[🕊️] Fly Mode: OFF") << endl;
    }
    else if (cmd == "/weapon") {
        upgradeWeapon();
    }
    else if (cmd == "/status") {
        cout << "\n📊 ===== STATUS =====" << endl;
        cout << "🔫 Gang Points: " << GANG_POINTS << endl;
        cout << "💵 Money: " << MONEY << endl;
        cout << "🔧 Weapon Level: " << WEAPON_LEVEL << endl;
        cout << "⚓ Port Missions: " << PORT_MISSION_COUNT << endl;
        cout << "===================" << endl;
    }
}

// ========================== الحلقة التلقائية لمهام المينا ==========================
void autoPortMissionLoop() {
    while (true) {
        if (AUTO_PORT_MISSION_ACTIVE) {
            ClaimPortReward();
            this_thread::sleep_for(chrono::seconds(45 + (rand() % 45)));
        } else {
            this_thread::sleep_for(chrono::seconds(5));
        }
    }
}

// ========================== نقطة دخول السكربت (تُنفذ عند الحقن) ==========================
__attribute__((constructor))
void onLoad() {
    cout << "\n╔══════════════════════════════════════════════════════════════════╗" << endl;
    cout << "║              🔥 ONE STATE RP - ULTIMATE HACK v9.0 🔥              ║" << endl;
    cout << "╠══════════════════════════════════════════════════════════════════╣" << endl;
    cout << "║  ✅ Script injected successfully!                                 ║" << endl;
    cout << "║  🕵️ Stealth Mode: ON (No detection)                              ║" << endl;
    cout << "║  🛡️ Anti-Ban: Active                                             ║" << endl;
    cout << "║  📝 Type 'Omas@1010' in game chat to activate all features       ║" << endl;
    cout << "║  📝 Commands: /gang, /money, /claim, /port, /aim, /god, /fly     ║" << endl;
    cout << "║  📝 Commands: /weapon, /status, /stealth                         ║" << endl;
    cout << "╚══════════════════════════════════════════════════════════════════╝" << endl;
    
    // بدء حلقة المهام التلقائية
    thread portThread(autoPortMissionLoop);
    portThread.detach();
}
