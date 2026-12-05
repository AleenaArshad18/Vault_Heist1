#include "LevelRepository.h"
#include <fstream>
#include <cstdlib>

static std::string stringField(const std::string& json, const std::string& key)
{
    const std::string token = "\"" + key + "\"";
    size_t position = json.find(token);
    if (position == std::string::npos) return "";

    size_t colon = json.find(':', position + token.length());
    if (colon == std::string::npos) return "";

    size_t first = json.find('"', colon + 1);
    if (first == std::string::npos) return "";

    size_t last = json.find('"', first + 1);
    if (last == std::string::npos) return "";

    return json.substr(first + 1, last - first - 1);
}

static int intField(const std::string& json, const std::string& key, int fallback)
{
    const std::string token = "\"" + key + "\"";
    size_t position = json.find(token);
    if (position == std::string::npos) return fallback;

    size_t colon = json.find(':', position + token.length());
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
    size_t position = json.find(token);
    if (position == std::string::npos) return 0;

    size_t first = json.find('[', position + token.length());
    if (first == std::string::npos) return 0;

    size_t last = json.find(']', first + 1);
    if (last == std::string::npos) return 0;

    int count = 0;
    size_t i = first + 1;

    while (i < last)
    {
        // Skip spaces, tabs and newlines.
        while (i < last &&
            (json[i] == ' ' || json[i] == '\t' ||
                json[i] == '\r' || json[i] == '\n'))
        {
            i++;
        }

        if (i >= last) break;

        if (count >= capacity) return 0;

        // Read one integer.
        const char* start = json.c_str() + i;
        char* end = nullptr;

        long value = std::strtol(start, &end, 10);

        if (end == start) return 0;

        // Move i to the character after the integer.
        i = static_cast<size_t>(end - json.c_str());

        // Skip spaces after the integer.
        while (i < last &&
            (json[i] == ' ' || json[i] == '\t' ||
                json[i] == '\r' || json[i] == '\n'))
        {
            i++;
        }

        // The next character must be a comma or the end of the array.
        if (i < last && json[i] != ',') return 0;

        output[count++] = static_cast<int>(value);

        if (i < last) i++;
    }

    return count;
}

bool LevelRepository::load(int act, int level, LevelDefinition& definition) const
{
    if (act < 1 || act > 4 || level < 1 || level > 5)
        return false;

    const std::string path = "levels/act" + std::to_string(act) +
        "_level" + std::to_string(level) + ".json";

    std::ifstream input(path);

    if (!input) return false;

    std::string json;
    char character;

    while (input.get(character))
    {
        json += character;
    }

    LevelDefinition loaded;

    loaded.act = intField(json, "act", -1);
    loaded.level = intField(json, "level", -1);

    loaded.seed = static_cast<unsigned int>(
        intField(json, "seed", 0));

    loaded.title = stringField(json, "title");
    loaded.description = stringField(json, "description");

    loaded.initialCount = arrayField(
        json, "initialValues", loaded.initialValues, 32);

    loaded.secondaryCount = arrayField(
        json, "secondaryValues", loaded.secondaryValues, 32);

    if (loaded.act != act || loaded.level != level ||
        loaded.seed == 0 || loaded.title.empty() ||
        loaded.description.empty() || loaded.initialCount == 0)
    {
        return false;
    }

    definition = loaded;

    return true;
}
