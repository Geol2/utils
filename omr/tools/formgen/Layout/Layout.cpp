#include "Layout.hpp"

#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::ordered_json; // 넣은 순서대로 저장

// Box 하나 → JSON 객체 하나
static json toJson(const Box& b) {
    return {
        {"id", b.id},
        {"type", b.type},
        {"x", b.rect.x},
        {"y", b.rect.y},
        {"w", b.rect.width},
        {"h", b.rect.height},
    };
}

bool saveLayout(const std::filesystem::path& path,
                const std::vector<Box>& fiducials,
                const std::vector<Box>& fields,
                const Box& qr) {
    json root;
    root["page"] = {{"width", width}, {"height", height}};

    root["fiducials"] = json::array();
    for (const Box& b : fiducials) {
        root["fiducials"].push_back(toJson(b));
    }

    // fields도 위와 같은 방법으로 넣기
    root["fields"] = json::array();
    for (const Box& b : fields) {
        root["fields"].push_back(toJson(b));
    }
    root["qr"] = toJson(qr);

    std::ofstream file(path);
    file << root.dump(2) << std::endl; // 2칸 들여쓰기
    return file.good();
}