#pragma once

#include <string>
#include <vector>

struct eModSetting {
    std::string key;
    int* integer;
    double* decimal;
    double standard, low, high;

    double current() const { return integer ? *integer : *decimal; }
    bool parse(const std::string& text, double& number) const;
    static std::string format(double number);
};

struct eModSettings {
    std::string path;
    std::vector<eModSetting> fields;

    // Populated by the same declarations that load numbers.txt.
    static eModSettings& active();
    bool save(const std::vector<std::string>& draft) const;
};
