#include "LevelRepository.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cstddef>

static std::string stringField(const std::string& json, const std::string& key)
{
    const std::string token = "\"" + key + "\"";
    std::size_t position = json.find(token);
    if (position == std::string::npos) return "";
    std::size_t colon = json.find(':', position + token.length());
    if (colon == std::string::npos) return "";
    std::size_t first = json.find('"', colon + 1);
    if (first == std::string::npos) return "";
    std::size_t last = json.find('"', first + 1);
    if (last == std::string::npos) return "";
    return json.substr(first + 1, last - first - 1);
}

static int intField(const std::string& json, const std::string& key, int fallback)
{
    const std::string token = "\"" + key + "\"";
    std::size_t position = json.find(token);
    if (position == std::string::npos) return fallback;
    std::size_t colon = json.find(':', position + token.length());
    if (colon == std::string::npos) return fallback;
    const char* start = json.c_str() + colon + 1;
    char* end = nullptr;
    long value = std::strtol(start, &end, 10);
    return end == start ? fallback : static_cast<int>(value);
}

static int arrayField(const std::string& json, const std::string& key,
    int output[], int capacity)
{
    const std::string token = "\"" + key + "\"";
    std::size_t position = json.find(token);
    if (position == std::string::npos) return 0;
    std::size_t first = json.find('[', position + token.length());
    if (first == std::string::npos) return 0;
    std::size_t last = json.find(']', first + 1);
    if (last == std::string::npos) return 0;

    std::stringstream values(json.substr(first + 1, last - first - 1));
    std::string item;
    int count = 0;
    while (std::getline(values, item, ','))
    {
        if (count >= capacity) return 0;
        char* end = nullptr;
        long value = std::strtol(item.c_str(), &end, 10);
        if (end == item.c_str()) return 0;
        while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') ++end;
        if (*end != '\0') return 0;
        output[count++] = static_cast<int>(value);
    }
    return count;
}

bool LevelRepository::load(int act, int level, LevelDefinition& definition) const
{
    if (act < 1 || act > 4 || level < 1 || level > 5) return false;

    const std::string path = "levels/act" + std::to_string(act) +
        "_level" + std::to_string(level) + ".json";
    std::ifstream input(path);
    if (!input) return false;

    std::stringstream buffer;
    buffer << input.rdbuf();
    const std::string json = buffer.str();

    LevelDefinition loaded;
    loaded.act = intField(json, "act", -1);
    loaded.level = intField(json, "level", -1);
    loaded.seed = static_cast<unsigned int>(intField(json, "seed", 0));
    loaded.title = stringField(json, "title");
    loaded.description = stringField(json, "description");
    loaded.initialCount = arrayField(json, "initialValues", loaded.initialValues, 32);
    loaded.secondaryCount = arrayField(json, "secondaryValues", loaded.secondaryValues, 32);

    if (loaded.act != act || loaded.level != level || loaded.seed == 0 ||
        loaded.title.empty() || loaded.description.empty() || loaded.initialCount == 0)
        return false;

    definition = loaded;
    return true;
}
