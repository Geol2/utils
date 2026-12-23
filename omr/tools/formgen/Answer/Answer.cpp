#include "Answer.hpp"

#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::ordered_json;

bool saveAnswer(const std::filesystem::path& path,
                const std::string& imageName,
                const std::vector<Box>& fields,
                const std::set<std::string>& checked) {
    json root;
    root["image"] = imageName;

    root["answers"] = json::object();
    for (const Box& b : fields) {
        root["answers"][b.id] = checked.count(b.id) > 0 ? 1 : 0;
    }

    std::ofstream file(path);
    file << root.dump(2) << std::endl;
    return file.good();
}