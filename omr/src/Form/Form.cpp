#include "Form.hpp"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

static Field toField(const json& j) {
    Field f;
    f.id = j.at("id").get<std::string>();
    f.type = j.at("type").get<std::string>();
    f.rect = cv::Rect(j.at("x").get<int>(), j.at("y").get<int>(),
                        j.at("w").get<int>(), j.at("h").get<int>());
    return f;
}

bool loadForm(const std::filesystem::path& path, Form& form) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "layout open failed: " << path << std::endl;
        return false;
    }

    try {
        json root = json::parse(file);

        form.page = cv::Size(root.at("page").at("width").get<int>(),
                                root.at("page").at("height").get<int>());
        for (const json& j : root.at("fiducials")) {
            form.fiducials.push_back(toField(j));
        }
        for (const json& j : root.at("fields")) {
            form.fields.push_back(toField(j));
        }
        form.qr = toField(root.at("qr"));
    } catch (const json::exception& e) {
        std::cerr << "layout parse failed: " << e.what() << std::endl;
        return false;
    }
    return true;
}