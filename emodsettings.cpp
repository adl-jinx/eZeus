#include "emodsettings.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <locale>
#include <map>
#include <sstream>

eModSettings& eModSettings::active() {
    static eModSettings settings;
    return settings;
}

std::string eModSetting::format(double number) {
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::setprecision(15) << number;
    return out.str();
}

bool eModSetting::parse(const std::string& text, double& number) const {
    if(text.empty() || text.find_first_not_of(integer ? "0123456789" : "0123456789.") != std::string::npos)
        return false;
    std::istringstream input(text);
    input.imbue(std::locale::classic());
    return (input >> number) && input.eof() && std::isfinite(number) &&
           number >= low && number <= high;
}

bool eModSettings::save(const std::vector<std::string>& draft) const {
    if(draft.size() != fields.size()) return false;
    std::map<std::string, std::string> edits;
    for(size_t i = 0; i < fields.size(); ++i) {
        const auto& field = fields[i];
        if(draft[i] == eModSetting::format(field.current())) continue;
        double value;
        if(!field.parse(draft[i], value)) return false;
        edits[field.key] = eModSetting::format(value);
    }
    if(edits.empty()) return true;

    // Preserve comments, unknown keys and partial adventure overrides.
    std::ifstream input(path);
    if(!input) return false;
    std::string line, contents;
    std::map<std::string, bool> found;
    while(std::getline(input, line)) {
        const auto key = line.substr(0, line.find_first_of(" \t"));
        const auto edit = edits.find(key);
        if(edit != edits.end()) {
            const auto start = line.find('"');
            if(start == std::string::npos) return false;
            const auto end = line.find('"', start + 1);
            if(end == std::string::npos) return false;
            line.replace(start + 1, end - start - 1, edit->second);
            found[key] = true;
        }
        contents += line + "\n";
    }
    if(!input.eof()) return false;
    input.close();
    for(const auto& edit : edits)
        if(!found[edit.first]) contents += edit.first + " \"" + edit.second + "\"\n";

    const auto temp = path + ".tmp";
    std::ofstream output(temp);
    if(!output) return false;
    output << contents;
    output.close();
    std::error_code error;
    if(output) std::filesystem::rename(temp, path, error);
    if(output && !error) return true;
    std::filesystem::remove(temp, error);
    return false;
}
