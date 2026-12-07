/////////////////////////////////////////////////////////////////////////////
// Name:        jbparser.hpp
// Purpose:     Parse json string
// Author:      Jan Buchholz
// Created:     2026-11-27
// Last update: 2026-11-28
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "json.hpp"

using json = nlohmann::json;

struct MessageStruct {
    int code = 0;
    std::string message;
    std::string error;
};

struct SVGIcon {
    std::string file;
    int64_t height = 0;
    std::vector<std::string> tags;
    int64_t width = 0;
    std::vector<uint8_t> data;
};

struct SVGIconSet {
    std::string designer;
    std::string id;
    std::string name;
    std::string type;
    std::string version;
    std::vector<SVGIcon> icons;
    std::vector<std::shared_ptr<SVGIconSet>> sets;
};

struct SVGIconLibrary {
    std::string signature;
    int totalicons = 0;
    MessageStruct message;
    SVGIconSet svgiconset;
};

// ---message codes from Go library---
constexpr int NoError = 0;
constexpr int ZipOpenError = 1;
constexpr int ZipReadError = 2;
constexpr int JsonError = 3;
constexpr int SVGDataMissingError = 4;
constexpr int NoDataError = 5;
// ---nlohmann json error---
constexpr int NLohmannError = 99;

inline std::vector<uint8_t> decode_base64(const std::string& input) {
    static constexpr int T[256] = {
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,
        52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-1,-1,-1,
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,
        15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,
        -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,
        41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
    };
    std::vector<uint8_t> out;
    int val = 0, valb = -8;
    for (unsigned char c : input) {
        if (c == '=') break;
        if (T[c] == -1) continue;
        val = (val << 6) + T[c];
        valb += 6;
        if (valb >= 0) {
            out.push_back(static_cast<uint8_t>((val >> valb) & 0xFF));
            valb -= 8;
        }
    }
    return out;
}

inline void from_json(const json& j, SVGIcon& icon) {
    if (j.contains("file") && j.at("file").is_string()) {
        j.at("file").get_to(icon.file);
    }
    if (j.contains("height") && j.at("height").is_number_integer()) {
        j.at("height").get_to(icon.height);
    }
    if (j.contains("width") && j.at("width").is_number_integer()) {
        j.at("width").get_to(icon.width);
    }
    // ---"tags" can be null---
    icon.tags.clear();
    if (j.contains("tags") && j.at("tags").is_array()) {
        j.at("tags").get_to(icon.tags);
    }
    // ---base64 encoded string---
    icon.data.clear();
    if (j.contains("data") && j.at("data").is_string()) {
        icon.data = decode_base64(j.at("data"));
    }
}

inline void from_json(const json& j, SVGIconSet& set) {
    if (j.contains("designer") && j.at("designer").is_string()) j.at("designer").get_to(set.designer);
    if (j.contains("id") && j.at("id").is_string())             j.at("id").get_to(set.id);
    if (j.contains("name") && j.at("name").is_string())         j.at("name").get_to(set.name);
    if (j.contains("type") && j.at("type").is_string())         j.at("type").get_to(set.type);
    if (j.contains("version") && j.at("version").is_string())   j.at("version").get_to(set.version);
    // ---"icons" will most likely be null if type=group---
    set.icons.clear();
    if (j.contains("icons") && j.at("icons").is_array()) {
        j.at("icons").get_to(set.icons);
    }
    // ---"sets" will most likely be null if type=iconset---
    set.sets.clear();
    if (j.contains("sets") && j.at("sets").is_array()) {
        const auto& sets_json = j.at("sets");
        set.sets.reserve(sets_json.size());
        for (const auto& child_json : sets_json) {
            if (child_json.is_object()) {
                auto child = std::make_shared<SVGIconSet>();
                from_json(child_json, *child);
                set.sets.push_back(std::move(child));
            }
        }
    }
}

inline SVGIconLibrary parseSvgIconLib(const std::string& raw) {
    SVGIconLibrary svglib;
    try {
        json j = json::parse(raw);
        if (j.contains("message") && j.at("message").is_object()) {
            const auto& msg_j = j.at("message");
            if (msg_j.contains("code") && msg_j.at("code").is_number_integer()) {
                svglib.message.code = msg_j.at("code").get<int>();
            }
            if (msg_j.contains("message") && msg_j.at("message").is_string()) {
                svglib.message.message = msg_j.at("message").get<std::string>();
            }
            if (msg_j.contains("error") && msg_j.at("error").is_string()) {
                svglib.message.error = msg_j.at("error").get<std::string>();
            }
        }
        if (j.contains("signature") && j.at("signature").is_string()) {
            svglib.signature = j.at("signature").get<std::string>();
        }
        if (j.contains("total_icons") && j.at("total_icons").is_number_integer()) {
            svglib.totalicons = j.at("total_icons").get<int>();
        }
        if (j.contains("svg_icon_set") && j.at("svg_icon_set").is_object()) {
            from_json(j.at("svg_icon_set"), svglib.svgiconset);
        }
    } catch (const json::exception& e) {
        std::cerr << "JSON error: " << e.what() << " (ID: " << e.id << ")\n";
        svglib.message.code = NLohmannError;
        svglib.message.error = e.what();
    }
    return svglib;
}
