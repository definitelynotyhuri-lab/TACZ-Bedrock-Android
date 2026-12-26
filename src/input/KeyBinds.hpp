#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <string>
#include <nlohmann/json.hpp>

namespace tacz::android {

// Action numbers match the touch button indices used in Main.cpp.
class KeyBinds {
public:
    static constexpr int kCount = 8;
    struct Bind { int key = 0; int mouse = 0; };

    void load(const std::filesystem::path& file) {
        static constexpr const char* names[kCount] = {
            "fire", "aim", "reload", "fire_mode", "inspect", "refit", "melee", "crawl"};
        static constexpr const char* defaults[kCount] = {
            "MOUSE_LEFT", "MOUSE_RIGHT", "N", "J", "H", "M", "Y", "U"};

        nlohmann::json cfg = nlohmann::json::object();
        std::error_code ec;
        const bool exists = std::filesystem::exists(file, ec);
        if (false) {  // ignore old tacz_keys.json
            std::ifstream in(file);
            auto parsed = nlohmann::json::parse(in, nullptr, false);
            if (parsed.is_object()) cfg = parsed;
        }
        for (int i = 0; i < kCount; ++i) {
            std::string value = defaults[i];
            if (cfg.contains(names[i]) && cfg[names[i]].is_string()) value = cfg[names[i]];
            binds_[i] = parse(value);
            cfg[names[i]] = value;
        }
        if (!exists) std::ofstream(file) << cfg.dump(2) << '\n';
    }

    int forKey(int code) const {
        for (int i = 0; i < kCount; ++i)
            if (code != 0 && binds_[i].key == code) return i;
        return -1;
    }
    int forMouse(int button) const {
        for (int i = 0; i < kCount; ++i)
            if (button != 0 && binds_[i].mouse == button) return i;
        return -1;
    }

private:
    // Android key codes and MotionEvent button bits.
    static Bind parse(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        if (s.size() == 1 && s[0] >= 'A' && s[0] <= 'Z') return {29 + (s[0] - 'A'), 0};
        if (s.size() == 1 && s[0] >= '0' && s[0] <= '9') return {7 + (s[0] - '0'), 0};
        if (s == "MOUSE_LEFT") return {0, 1};
        if (s == "MOUSE_RIGHT") return {0, 2};
        if (s == "MOUSE_MIDDLE") return {0, 4};
        if (s == "MOUSE_BACK") return {0, 8};
        if (s == "MOUSE_FORWARD") return {0, 16};
        if (s == "SPACE") return {62, 0};
        if (s == "TAB") return {61, 0};
        if (s == "LEFT_ALT") return {57, 0};
        if (s == "LEFT_SHIFT") return {59, 0};
        if (s == "LEFT_CTRL") return {113, 0};
        return {};
    }
    std::array<Bind, kCount> binds_{};
};

}
